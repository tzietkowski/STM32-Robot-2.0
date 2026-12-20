"""Supervised forward PID test on the secured 6 V bench."""
import csv
from pathlib import Path
import re
import time
from statistics import mean
import serial
from serial.tools import list_ports
from motor_terminal import MAX_RPM, MIN_RPM, transact

ROOT = Path(__file__).resolve().parents[1] / "build" / "measurements"
LEVELS = [MIN_RPM, 60, 80, 100, 125, 150, 175, 200, 225, MAX_RPM, MIN_RPM]


def cmd(port, text):
    reply = transact(port, text)
    if reply == "ERR STOPPED":
        raise RuntimeError("Controller disarmed")
    return reply


def pair(port, text):
    reply = cmd(port, text)
    match = re.search(r"LEFT=(-?\d+) RIGHT=(-?\d+)$", reply)
    if not match:
        raise RuntimeError(reply)
    return tuple(map(int, match.groups()))


def run(port, path, levels):
    with path.open("x", newline="") as f:
        out = csv.writer(f)
        out.writerow(["step", "target", "seconds", "elapsed", "left", "right", "countL", "countR"])
        try:
            cmd(port, "STOP")
            first = pair(port, "ENC")
            time.sleep(.5)
            if pair(port, "ENC") != first:
                raise RuntimeError("Moving at rest")
            start = time.monotonic()
            for step, target in enumerate(levels):
                before = time.monotonic()
                cmd(port, f"{'SET' if step else 'RPM'} {target} {target}")
                samples = []
                for i in range(1, 61):
                    time.sleep(max(0, before + i*.05 - time.monotonic()))
                    if i % 10 == 0:
                        cmd(port, "KEEP")
                    speeds = pair(port, "STATUS")
                    counts = pair(port, "ENC")
                    now = time.monotonic()
                    out.writerow([step,target,now-start,now-before,*speeds,*counts])
                    if now-before > i*.05+.1 or min(speeds)<0 or max(speeds)>300:
                        raise RuntimeError("Timing or speed outside test limits")
                    if i > 5 and min(speeds) == 0:
                        raise RuntimeError("No motion")
                    samples.append(speeds)
                f.flush()
                print(target, [round(mean(v),2) for v in zip(*samples[-20:])],flush=True)
        finally:
            cmd(port, "STOP")
            time.sleep(1.6)
            a = pair(port, "ENC")
            time.sleep(.4)
            print("STOP", a, pair(port, "ENC"), flush=True)


if __name__ == "__main__":
    import argparse
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--run", choices=["low","full"],required=True)
    args = parser.parse_args()
    if not any(p.device=="COM5" and "STLink" in p.description for p in list_ports.comports()):
        raise RuntimeError("COM5 is not ST-LINK")
    ROOT.mkdir(exist_ok=True, parents=True)
    with serial.Serial("COM5",115200,timeout=.15,write_timeout=.1) as port:
        path = ROOT / f"pid_step_{time.time_ns()}.csv"
        print(path,flush=True)
        run(port,path,LEVELS if args.run=="full" else [MIN_RPM])
