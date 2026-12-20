"""Measure one forward PWM pulse per wheel and level. Default: offline replay."""
import argparse
import csv
import math
import re
import time
from pathlib import Path

import serial

# Measured before the TIM5 polarity fix. Sample spacing is approximate.
REFERENCE = {
    "LEFT": [57, 169, 306, 458, 621, 792, 969, 1149],
    "RIGHT": [-50, -175, -329, -497, -672, -850, -1031, -1216],
}


def rpm(delta, seconds, cpr):
    return 60 * delta / (seconds * cpr)


def request(port, command):
    port.write((command + "\n").encode("ascii"))
    reply = port.read_until(b"\n", 64)
    if command == "ENC":
        match = re.fullmatch(rb"OK ENC LEFT=(-?\d+) RIGHT=(-?\d+)\r?\n", reply)
        if match:
            return tuple(map(int, match.groups()))
    elif reply == ("OK " + command + "\r\n").encode():
        return
    raise RuntimeError(f"Unexpected response to {command}: {reply!r}")


def pulse(port, side, duty):
    index = int(side == "RIGHT")
    request(port, "STOP")
    time.sleep(1)
    base = request(port, "ENC")
    time.sleep(0.3)
    if request(port, "ENC") != base:
        raise RuntimeError("Movement at rest")
    samples = []
    try:
        start = time.monotonic()
        request(port, f"{side} {duty}")
        for i in range(1, 9):
            time.sleep(max(0, start + i / 10 - time.monotonic()))
            counts = request(port, "ENC")
            elapsed = time.monotonic() - start
            delta = counts[index] - base[index]
            if elapsed > i / 10 + 0.06 or abs(counts[1-index] - base[1-index]) > 3:
                raise RuntimeError("Timing error or inactive wheel moved")
            if delta < 0 or (i >= 3 and delta <= samples[-1][1]):
                raise RuntimeError("Check B1, direction and wheel motion before retrying")
            samples.append((elapsed, delta))
    finally:
        request(port, "STOP")
    return samples


def measure(writer, cpr, levels, port=None):
    writer.writerow(["source", "wheel", "pwm_percent", "seconds", "forward_counts",
                     "interval_counts_per_s", "assumed_cpr", "estimated_rpm"])
    for duty in levels:
        for side, counts in REFERENCE.items():
            if port is None:
                samples = [(i / 10, abs(n)) for i, n in enumerate(counts, 1)]
            else:
                samples = pulse(port, side, duty)
            last_t = last_n = 0
            for t, n in samples:
                dt, dn = t - last_t, n - last_n
                writer.writerow(["replay" if port is None else "live", side, duty,
                                 t, n, dn / dt, cpr, rpm(dn, dt, cpr)])
                last_t, last_n = t, n
            t0, n0 = samples[-4]
            print(f"{side} {duty}%: {rpm(n-n0, t-t0, cpr):.2f} RPM (last 3 intervals)")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cpr", type=float, default=2340)
    parser.add_argument("--port")
    parser.add_argument("--pwm", type=int, nargs="+")
    parser.add_argument("--run-motors", action="store_true")
    args = parser.parse_args()
    if not math.isfinite(args.cpr) or args.cpr <= 0:
        parser.error("CPR must be positive and finite")
    if args.run_motors:
        if not args.port or not args.pwm or not all(1 <= n <= 100 for n in args.pwm):
            parser.error("Specify --port and --pwm levels in 1..100")
    elif args.port or args.pwm:
        parser.error("Live measurements require --run-motors")
    folder = Path(__file__).resolve().parents[1] / "build" / "measurements"
    folder.mkdir(parents=True, exist_ok=True)
    path = folder / ("pwm_live_" + str(time.time_ns()) + ".csv" if args.run_motors else "pwm_replay.csv")
    print(path)
    with path.open("w", newline="") as output:
        if args.run_motors:
            with serial.Serial(args.port, 115200, timeout=0.15, write_timeout=0.1) as port:
                measure(csv.writer(output), args.cpr, args.pwm, port)
        else:
            measure(csv.writer(output), args.cpr, [60])


if __name__ == "__main__":
    main()
