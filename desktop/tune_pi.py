"""Local forward PI tuning from unloaded captures. No hardware access."""
from pathlib import Path
import csv
import math
from itertools import groupby, product
from statistics import mean
if __package__:
    from .analyze_drive import fit
else:
    from analyze_drive import fit

ROOT = Path(__file__).resolve().parents[1] / "build" / "measurements"
DT = .02
BIAS = 59.5


def identify(paths):
    for path in paths:
        with path.open() as f:
            for (wheel, duty, trial), group in groupby(csv.DictReader(f),
                    lambda r: (r["wheel"], int(r["duty"]), r["trial"])):
                points = [(float(r["seconds"]), int(r["counts"])) for r in group if r["phase"] == "on"]
                if len(points) != 50 or points[-1][1] <= 0:
                    print("Excluded incomplete start:", wheel, duty, len(points))
                    continue
                rmse, tau, asymptote = fit(points)
                dt = points[-1][0] - points[-16][0]
                rate = (points[-1][1] - points[-16][1]) / dt
                yield wheel, duty, rate, tau, rmse, asymptote


def pi(error, integral, kp, ki, ticks):
    proposed = integral + ki * DT * error
    u = BIAS + kp * error + proposed
    if not ((u > 60 and error > 0) or (u < 59 and error < 0)):
        integral = proposed
    u = min(60., max(59., BIAS + kp * error + integral))
    return round(u * ticks) / ticks, integral


def simulate(plant, gains, ticks=42, validation=False):
    gain, tau, bias_rate, delay = plant
    # Start in motion at the bias point. Delay is in additional sample periods.
    alpha = math.exp(-DT / tau)
    speed = measured = bias_rate
    position = integral = 0.
    history = [BIAS] * delay
    trace = []
    for k in range(250):
        target = 1700 if k < 50 else 1790 if k < 150 else 1700
        if validation:
            target = 1770 if k < 75 else 1680 if k < 175 else 1740
        duty, integral = pi(target-measured, integral, *gains, ticks)
        history.append(duty)
        load = -35 if 100 <= k < 200 else 0
        if validation:
            load = -45 if 30 <= k < 125 else 0
        limit = bias_rate + gain * (history.pop(0)-BIAS) + load
        next_speed = limit + (speed-limit)*alpha
        prev = round(position)
        position += limit*DT + (speed-limit)*tau*(1-alpha)
        measured = (round(position)-prev)/DT
        speed = next_speed
        trace.append(((k+1)*DT, target, speed, measured, duty))
    return trace


def score(trace):
    errors = [abs(row[1]-row[2]) for row in trace]
    travel = sum(abs(a[4]-b[4]) for a,b in zip(trace,trace[1:]))
    return mean(errors) + .25*travel + .25*mean(errors[-25:])


def tune(rows):
    low, high = [[r for r in rows if r[1] == d] for d in (59,60)]
    v0, v1 = [mean(r[2] for r in group) for group in (low,high)]
    gain = v1-v0
    if gain <= 0:
        raise ValueError("Non-positive local slope")
    tau = mean(r[3] for r in rows)
    nominal = (gain, tau, (v0+v1)/2, 0)
    cases = [(gain*g, tau*t, nominal[2], delay)
             for g,t,delay in product((.75,1,1.25),(.75,1.25),(0,2))]
    def objective(pair):
        costs = [score(simulate(case,pair)) for case in cases]
        return mean(costs) + .5*max(costs)
    candidates = [(p/gain, i/gain) for p,i in product(
        (.1,.2,.3,.4,.5,.6,.7,.8,.9,1,1.2,1.5), (1,2,3,4,5,6,7,8,9,10,12))]
    return nominal, min(candidates, key=objective)


def main():
    rows = list(identify(sorted(ROOT.glob("ident_*.csv"))))
    html = ['<meta charset="utf-8"><title>PI validation</title><body style="font:16px system-ui;max-width:950px;margin:auto"><h1>PI validation · simulated wheels in motion</h1><p>Black: reference | Orange: integer PWM | Teal: timer resolution. 20 ms samples, 59–60% duty, 20 ms extra delay. Simulated disturbance −45 counts/s from 0.6 to 2.5 s.</p>']
    with (ROOT/"pi_simulation.csv").open("w", newline="") as f, (ROOT/"pi_gains.csv").open("w", newline="") as g:
        out, gains = csv.writer(f), csv.writer(g)
        gains.writerow("wheel local_gain tau_s bias_counts_s kp ki_per_s".split())
        out.writerow("wheel ticks_per_percent seconds target_cps simulated_cps measured_cps pwm".split())
        for side in ("LEFT","RIGHT"):
            plant, pair = tune([r for r in rows if r[0] == side])
            print(side, plant, pair)
            gains.writerow([side,*plant[:3],*pair])
            html.append(f'<h2>{side} · counts/s</h2><svg viewBox="0 0 940 275">')
            for y in range(1600,1850,50):
                html.append(f'<text x="0" y="{1825-y+5}">{y}</text><path d="M50 {1825-y}h850" stroke="#ddd"/>')
            for t in range(6):
                html.append(f'<text x="{50+t*170}" y="260">{t}s</text>')
            for ticks in (1,42):
                trace = simulate((*plant[:3],1),pair,ticks,validation=True)
                for col,color in ([(1,"#222"),(2,"#d45720")] if ticks==1 else [(2,"#007c76")]):
                    points = " ".join(f"{50+r[0]*170:.2f},{1825-r[col]:.2f}" for r in trace)
                    html.append(f'<polyline points="{points}" stroke="{color}" stroke-width="2" fill="none"/>')
                print(ticks, "MAE cps", mean(abs(r[1]-r[2]) for r in trace))
                out.writerows([side,ticks,*r] for r in trace)
            html.append('</svg>')
    (ROOT/"pi_validation.html").write_text("".join(html),encoding="utf-8")


if __name__ == "__main__":
    main()
