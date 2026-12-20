"""Independent forward step tests. Use only with a secured, current-limited 6 V bench."""
import argparse
import csv
import time
from pathlib import Path

import serial
from serial.tools import list_ports

if __package__:
    from .measure_pwm import request
    from .tune_pi import identify
else:
    from measure_pwm import request
    from tune_pi import identify

LEVELS = tuple(range(60, 101, 5))
ROOT = Path(__file__).resolve().parents[1] / "build" / "measurements"


def capture(port, wheel, duty, writer):
    index = int(wheel == "RIGHT")
    request(port, "STOP")
    base = request(port, "ENC")
    time.sleep(.4)
    if base != request(port, "ENC"):
        raise RuntimeError("Encoder movement at rest")
    counts = [0]
    print(wheel, duty, flush=True)
    try:
        start = time.monotonic()
        request(port, f"{wheel} {duty}")
        last_change = 0.
        for i in range(1, 151):
            if i == 51:
                request(port, "STOP")
            time.sleep(max(0, start + i*.02 - time.monotonic()))
            current = request(port, "ENC")
            elapsed = time.monotonic() - start
            n = current[index] - base[index]
            counts.append(n)
            writer.writerow([wheel, duty, 1, elapsed, n, "on" if i <= 50 else "off"])
            if elapsed > i*.02+.04 or abs(current[1-index]-base[1-index]) > 3 or n < -2:
                raise RuntimeError("Timing, channel or direction check failed")
            if 8 <= i <= 50 and n-counts[i-6] < 3:
                raise RuntimeError("No motion or motor stopped")
            if i == 50 or n != counts[-2]:
                last_change = elapsed
            if i >= 80 and elapsed - last_change >= .2:
                break
        else:
            raise RuntimeError("Wheel still moving")
    finally:
        request(port, "STOP")


def summarize(raw):
    previous = {}
    with raw.with_suffix(".summary.csv").open("w", newline="") as output:
        writer = csv.writer(output)
        writer.writerow("wheel pwm rate_cps rpm_at_2340 tau_ms rms_counts local_gain_cps_per_pp".split())
        for wheel, duty, rate, tau, error, _ in identify([raw]):
            slope = ""
            if wheel in previous:
                old_duty, old_rate = previous[wheel]
                slope = (rate-old_rate)/(duty-old_duty)
            previous[wheel] = duty, rate
            writer.writerow([wheel, duty, rate, rate/39, tau*1000, error, slope])
            print(wheel, duty, round(rate, 1), round(rate/39, 2), round(tau*1000), slope)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", required=True)
    parser.add_argument("--max-pwm", type=int, choices=LEVELS, default=60)
    parser.add_argument("--secured-6v-bench", action="store_true")
    args = parser.parse_args()
    if not args.secured_6v_bench:
        parser.error("Confirm bench conditions first")
    if not any(p.device == args.port and "STLink" in p.description for p in list_ports.comports()):
        parser.error("ST-LINK COM port not found")
    ROOT.mkdir(parents=True, exist_ok=True)
    raw = ROOT / f"sweep_{time.time_ns()}.csv"
    print(raw)
    with serial.Serial(args.port, 115200, timeout=.1, write_timeout=.1) as port:
        try:
            with raw.open("x", newline="") as f:
                writer = csv.writer(f)
                writer.writerow("wheel duty trial seconds counts phase".split())
                for duty in LEVELS:
                    if duty > args.max_pwm:
                        break
                    for wheel in ("LEFT", "RIGHT"):
                        capture(port, wheel, duty, writer)
                        f.flush()
                        time.sleep(.6)
        finally:
            request(port, "STOP")
    summarize(raw)


if __name__ == "__main__":
    main()
