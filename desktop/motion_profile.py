"""Offline wheel profiles. Never opens a serial port."""
import argparse
import csv
from itertools import groupby
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1] / "build" / "measurements"
COLORS = {"LEFT": "#00778a", "RIGHT": "#c24b20"}


def profile(rows, cpr):
    on = [(0., 0)]
    off = []
    for row in rows:
        point = float(row["seconds"]), int(row["counts"])
        (on if row["phase"] == "on" else off).append(point)
    if not off or len(on) < 16:
        return None
    stop, at_stop = on[-1]
    end = off[-1][1]
    coast = [(0., 0)] + [(t-stop, n-at_stop) for t, n in off]
    last = max((b[0] for a, b in zip(coast, coast[1:]) if b[1] != a[1]), default=0.)
    if coast[-1][0] - last < .2:
        return None

    def speed(a, b):
        return (b[1]-a[1]) / (b[0]-a[0]) * 60 / cpr

    def smooth(data):
        return [((a[0]+b[0])/2, speed(a, b)) for a, b in zip(data, data[5:])]

    final = speed(on[-16], on[-1])
    rise = smooth(on)
    t90 = next(t for i, (t, _) in enumerate(rise[:-2])
               if min(v for _, v in rise[i:i+3]) >= .9 * final)
    metrics = dict(rpm=final, t90_ms=t90*1000, coast_ms=last*1000,
                   coast_counts=end-at_stop, coast_deg=(end-at_stop)*360/cpr,
                   mean_decel_rpm_s=final/last if last else 0)
    return metrics, [(0, 0)] + rise, smooth(coast) + [(coast[-1][0], 0)], coast


def plot(title, unit, series, limit, low, high, reverse=False):
    x = lambda t: 70 + 780*t/limit
    y = lambda v: 28 + 222*(high-v)/(high-low)
    out = [f'<section><h2>{title}</h2><svg viewBox="0 0 890 295" role="img" aria-label="{title}">']
    for i in range(5):
        val = low+(high-low)*i/4
        out.append(f'<path d="M70 {y(val)}h780" stroke="#d7dfe4"/><text x="60" y="{y(val)+5}" text-anchor="end">{val:g}</text>')
    for i in range(6):
        t = i*limit/5
        out.append(f'<text x="{x(t)}" y="275" text-anchor="middle">{t:.2f}s</text>')
    out.append(f'<text x="12" y="15">{unit}</text>')
    if reverse:
        out.append('<rect x="538" y="28" width="312" height="222" fill="#f3eddf" opacity=".6"/>')
        for t,label in [(1,"STOP"),(1.5,"Simulated reverse")]:
            out.append(f'<path d="M{x(t)} 28v222" stroke="#586980" stroke-dasharray="4 4"/><text x="{x(t)+4}" y="20">{label}</text>')
    for side, points, simulated in series:
        coords = " ".join(f"{x(t):.2f},{y(v):.2f}" for t,v in points)
        dash = 'stroke-dasharray="7 5"' if simulated else ''
        out.append(f'<polyline points="{coords}" stroke="{COLORS[side]}" stroke-width="2.6" fill="none" {dash}><title>{side}</title></polyline>')
    return "".join(out) + "</svg></section>"


def build(folder, cpr):
    runs = []
    incomplete = []
    for file in sorted(folder.glob("ident_*.csv")):
        with file.open() as f:
            for (trial, side, duty), group in groupby(csv.DictReader(f),
                    lambda r: (r["trial"], r["wheel"], r["duty"])):
                rows = list(group)
                result = profile(rows, cpr)
                if result is None:
                    incomplete.append(f'{side} {duty}%: {rows[-1]["counts"]} counts at {float(rows[-1]["seconds"])*1000:.0f} ms')
                    continue
                metrics, rise, decay, coast = result
                runs.append((dict(capture=file.stem, trial=trial, wheel=side, pwm=duty,
                                  assumed_cpr=cpr, **metrics), rise, decay, coast))
    if not runs:
        raise ValueError("No complete ident_*.csv captures")
    with (folder/"motion_profile.csv").open("w", newline="") as f:
        writer = csv.DictWriter(f, fieldnames=runs[0][0])
        writer.writeheader()
        writer.writerows(r[0] for r in runs)
    html = ['''<!doctype html><meta charset="utf-8"><title>Drive dynamics</title>
<style>body{background:#edf2f4;color:#172e40;max-width:980px;margin:32px auto;font:16px/1.5 system-ui}section,header{background:white;border-radius:14px;padding:20px;margin:14px}h1,h2{margin:0}svg{width:100%;font-size:14px;fill:#425365}table{width:100%;text-align:right;font-variant-numeric:tabular-nums}td,th{padding:6px;border-bottom:1px solid #e1e7eb}summary{cursor:pointer;font-weight:bold}details{margin:16px}</style>
<header><h1>Wheel dynamics · unloaded</h1><p>LiPo 2S · individual forward steps · 50 Hz nominal · <b style="color:#00778a">Left</b> / <b style="color:#c24b20">Right</b></p>''',
            f'<p>Assumed {cpr} counts/rev. RPM from 5 sample intervals. Each curve is one trial. Time is measured on the host.</p>',
            '<p>Excluded incomplete captures: ' + ', '.join(incomplete) + '</p></header>']
    for duty in sorted({r[0]["pwm"] for r in runs}, reverse=True):
        data = [r for r in runs if r[0]["pwm"] == duty]
        html.append(f'<details open><summary>{duty}% PWM</summary><section><table><tr><th>Wheel</th><th>Final RPM</th><th>t90 ms</th><th>Coast ms</th><th>Counts</th><th>Angle °</th><th>Decel RPM/s</th></tr>')
        up, down, angle, reverse = [], [], [], []
        for m, rise, decay, coast in data:
            side = m["wheel"]
            print(side,duty,*(round(v,2) for v in list(m.values())[5:]))
            html.append(f'<tr><td>{side}</td>' + ''.join(f'<td>{v:.1f}</td>' for v in list(m.values())[5:]) + '</tr>')
            up.append((side,rise,False))
            down.append((side,decay,False))
            angle.append((side,[(t,n*360/cpr) for t,n in coast],False))
            reverse.append((side,rise+[(1+t,v) for t,v in decay if t<=.5],False))
            reverse.append((side,[(1.5+t,-v) for t,v in rise],True))
        html.append('</table><p>Final: last 300 ms. t90: first of three overlapping windows above 90% of final speed. Coast: last observed count change after STOP. Deceleration is an average magnitude estimate.</p></section>')
        scale = 2340/cpr
        html.append(plot("Start from rest","RPM",up,1,0,60*scale))
        html.append(plot("Coasting after STOP","RPM",down,.65,0,60*scale))
        html.append(plot("Additional rotation after STOP","degrees",angle,.65,0,48*scale))
        html.append(plot("Reversal scenario · dashed segment is unmeasured","RPM",reverse,2.5,-60*scale,60*scale,True))
        html.append('<section>Illustration only. Reverse travel mirrors the forward response after a 500 ms pause. Actual reverse response and loaded stopping time are unknown. No active braking or reverse commands were used.</section></details>')
    (folder/"motion_profile.html").write_text("".join(html),encoding="utf-8")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--cpr", type=int, default=2340)
    args = parser.parse_args()
    if args.cpr <= 0:
        parser.error("CPR must be positive")
    build(ROOT, args.cpr)
