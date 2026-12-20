"""Offline PI estimates from a single forward sweep. No serial access."""
import argparse
import csv
from pathlib import Path
from statistics import mean

if __package__:
    from .tune_pi import identify
else:
    from tune_pi import identify


def schedule(rows):
    for wheel in ("LEFT", "RIGHT"):
        points = {}
        for side, pwm, rate, tau, error, _ in rows:
            if side == wheel:
                points.setdefault(pwm, []).append((rate, tau))
        for lo in range(60, 100, 5):
            hi = lo + 5
            values = [wheel, lo, hi]
            if lo not in points or hi not in points:
                yield values + ["missing"] + [""] * 5
                continue
            low, high = points[lo], points[hi]
            gain = (mean(x[0] for x in high) - mean(x[0] for x in low)) / 5
            tau = mean(x[1] for x in low + high)
            if gain <= 0 or not .001 < tau < 1.5:
                yield values + ["check_fit", gain, tau, "", "", ""]
                continue
            # First-order local IMC heuristic. No delay or current model.
            response = max(2*tau, .2)
            ki = 1/(gain*response)
            yield values + ["candidate", gain, tau, response, tau*ki, ki]


def reverse_check(samples, quiet_ms=200, timeout_ms=2000):
    """Evaluate after STOP. Never issues a command or certifies mechanical rest."""
    start = last_change = previous = None
    for ms, left, right in samples:
        if start is None:
            start = last_change = ms
        elif ms <= previous[0] or ms-previous[0] > 50:
            return "invalid sampling", None
        if ms-start >= timeout_ms:
            return "timeout", None
        if previous and (left, right) != previous[1:]:
            last_change = ms
        if ms-last_change >= quiet_ms:
            return "quiet encoders", ms-start
        previous = ms, left, right
    return "insufficient data", None


def write_report(inputs, output):
    rows = list(identify(inputs))
    with output.open("w", newline="") as stream:
        writer = csv.writer(stream)
        writer.writerow("wheel low_pct high_pct status gain_cps_per_pp tau_s response_s kp ki".split())
        writer.writerows(schedule(rows))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("inputs", nargs="+", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    args = parser.parse_args()
    write_report(args.inputs, args.out)
