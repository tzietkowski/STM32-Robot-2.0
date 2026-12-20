"""Offline identification from the 50 Hz bench captures. No serial access."""
import csv
import math
import sys
from pathlib import Path
from statistics import mean

CPR = 2340
folder = Path("build/measurements")


def fit(samples):
    # Integrated step response: position = speed * (t - tau * (1-exp(-t/tau))).
    def candidate(tau):
        basis = [t + tau * math.expm1(-t / tau) for t, _ in samples]
        speed = sum(x*n for x, (_, n) in zip(basis, samples)) / sum(x*x for x in basis)
        error = mean((x*speed-n)**2 for x, (_, n) in zip(basis, samples))
        return math.sqrt(error), tau, speed
    return min(candidate(ms / 1000) for ms in range(1, 1501))


def analyze(files):
    chart = ['<meta charset="utf-8"><title>Wheel response</title><style>body{font:16px system-ui;max-width:920px;margin:auto;color:#16304a}svg{width:100%}</style>',
             '<h1>Wheel response · wheels raised</h1><p>Blue: left · Orange: right. Speed from 100 ms count differences. Provisional 2340 counts/rev. STOP at ~1 s.</p>']
    summary = []
    for path in files:
        with path.open() as f:
            rows = list(csv.DictReader(f))
        for start in range(0, len(rows), 80):
            run = rows[start:start+80]
            side, duty = run[0]["wheel"], run[0]["duty"]
            data = [(float(r["seconds"]), int(r["counts"])) for r in run]
            if len(run) != 80:
                chart.append(f"<p>Incomplete: {side} {duty}% · {data[-1][1]} counts at {data[-1][0]:.3f} s. Excluded from fit.</p>")
                continue
            if side == "LEFT":
                chart.append(f'<h3>{duty}% PWM · {path.stem} · trial {run[0]["trial"]}</h3><svg viewBox="0 0 900 215">')
                for rpm in range(0,61,15):
                    y = 185 - rpm*2.8
                    chart.append(f'<path d="M75 {y}h800" stroke="#ddd"/><text x="0" y="{y+5}">{rpm} rpm</text>')
                for i in range(5):
                    x = 75 + i*200
                    chart.append(f'<text x="{x-17}" y="208">{i*.4:.1f}s</text>')
                chart.append('<path d="M575 15V185" stroke="#555" stroke-dasharray="5 5"/>')
            points = []
            for i in range(5,80,5):
                t,n = data[i]
                t0,n0 = data[i-5]
                points.append(f"{75+250*(t+t0):.2f},{185-2.8*60*(n-n0)/CPR/(t-t0):.2f}")
            color = "#0061ae" if side == "LEFT" else "#db6000"
            chart.append(f'<polyline points="{" ".join(points)}" fill="none" stroke="{color}" stroke-width="3"/>')
            if side == "RIGHT":
                chart.append("</svg>")
            err,tau,v = fit(data[:50])
            t,n = data[49]
            rate = (n-data[34][1])/(t-data[34][0])
            coast = data[-1][1]-n
            settle = max((b[0]-t for a,b in zip(data[49:], data[50:])
                          if a[1] != b[1]), default=0.)
            summary.append([path.stem,side,duty,round(rate,1),round(rate*60/CPR,2),
                            round(tau*1000),round(v),round(err,1),coast,round(settle*1000)])
            print(*summary[-1][1:])
    (folder/"wheel_response.html").write_text("\n".join(chart), encoding="utf-8")
    with (folder/"wheel_summary.csv").open("w",newline="") as out:
        writer = csv.writer(out)
        writer.writerow("capture wheel pwm final_counts_s estimated_rpm fit_tau_ms fit_asymptote_counts_s fit_rmse_counts coast_counts last_change_ms".split())
        writer.writerows(summary)


if __name__ == "__main__":
    analyze([Path(p) for p in sys.argv[1:]] or sorted(folder.glob("ident_*.csv")))
