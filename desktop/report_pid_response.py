"""Offline speed response report from a bench_pid_response CSV."""
import csv
from itertools import groupby
from pathlib import Path
import sys


def report(path):
    with path.open() as f:
        rows = list(csv.DictReader(f))
    out = ['<meta charset="utf-8"><title>Speed response</title><body style="font:16px system-ui;max-width:1080px;margin:auto;color:#18324b"><h1>Speed response · STM32</h1><p>Black dashed: command · <b style="color:#007584">Left</b> · <b style="color:#c64e16">Right</b> · 2340 counts/rev assumed. Samples from UART, approximately 20 Hz.</p>']
    def plot(data, label, lo, hi):
        start = float(data[0]["seconds"]) - float(data[0]["elapsed"])
        duration = float(data[-1]["seconds"]) - start
        out.append(f'<h2>{label}</h2><svg viewBox="0 0 1080 325">')
        def y(v):
            return 280-250*(v-lo)/(hi-lo)
        for i in range(6):
            v = lo + i*(hi-lo)/5
            out.append(f'<path d="M75 {y(v)}h960" stroke="#ddd"/><text x="0" y="{y(v)+4}">{v:g} rpm</text><text x="{75+i*192-10}" y="309">{duration*i/5:.1f}s</text>')
        for col,color in [("left","#007584"),("right","#c64e16"),("target","#182436")]:
            pts = []
            prior = None
            for r in data:
                x = 75+960*(float(r["seconds"])-start)/duration
                v = float(r[col])
                if col=="target" and v != prior:
                    edge=x-960*float(r["elapsed"])/duration
                    if prior is not None:
                        pts.append(f"{edge},{y(prior)}")
                    pts.append(f"{edge},{y(v)}")
                pts.append(f"{x:.2f},{y(v):.2f}")
                prior=v
            dash = 'stroke-dasharray="6 4"' if col=="target" else ""
            out.append(f'<polyline points="{" ".join(pts)}" fill="none" stroke="{color}" stroke-width="2" {dash}/>')
        out.append('</svg>')
    plot(rows,"Full sweep",0,300)
    plot(rows[:60],"Startup at 48 RPM",0,70)
    plot(rows[-120:],"Return from maximum speed",0,300)
    out.append('<h2>Final second by step</h2><p>Rates from position differences over the last 20 sample intervals. Times are first entry into ±3 RPM maintained to the end of the step for at least 0.3 s. A dash means not observed.</p><table style="width:100%;text-align:right"><tr><th>Target</th><th>Left RPM</th><th>Right RPM</th><th>Left s</th><th>Right s</th></tr>')
    with path.with_suffix(".summary.csv").open("w",newline="") as f:
        w=csv.writer(f)
        w.writerow(["target","left_rpm","right_rpm","left_time_s","right_time_s"])
        for _,group in groupby(rows,lambda r:r["step"]):
            s=list(group)
            target=int(s[0]["target"])
            dt=float(s[-1]["seconds"])-float(s[-21]["seconds"])
            values=[target]+[round((int(s[-1][k])-int(s[-21][k]))/(dt*39),2) for k in ("countL","countR")]
            for k in ("left","right"):
                index=max((i for i,r in enumerate(s) if abs(int(r[k])-target)>3),default=-1)+1
                values.append(round(float(s[index]["elapsed"]),2) if index<=len(s)-7 else "-")
            w.writerow(values)
            print(values)
            out.append("<tr>"+"".join(f"<td>{x}</td>" for x in values)+"</tr>")
    path.with_suffix(".html").write_text("".join(out)+"</table>",encoding="utf-8")


if __name__=="__main__":
    report(Path(sys.argv[1]))
