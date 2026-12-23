#!/usr/bin/env python3
"""Plot the certified critical charges of the shell and the ball (reads ../results/cert_O2.txt)."""
import os
import re
from pathlib import Path

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

HERE = Path(__file__).resolve().parent
text = (HERE.parent / "results" / "cert_O2.txt").read_text()
pat = re.compile(r"R_rms = ([0-9.]+) fm, (shell|ball),.*?Z_crit in \[([0-9.]+),", re.S)
data = {"shell": {}, "ball": {}}
for radius, shape, value in pat.findall(text):
    data[shape][float(radius)] = float(value)
radii = sorted(data["shell"])
assert len(radii) == 10 and sorted(data["ball"]) == radii

fig, (top, bottom) = plt.subplots(2, 1, figsize=(6.0, 5.0), sharex=True,
                                  gridspec_kw={"height_ratios": [2, 1]})
top.plot(radii, [data["shell"][r] for r in radii], "o-", color="black", label="shell")
top.plot(radii, [data["ball"][r] for r in radii], "s--", color="tab:blue", label="ball")
top.set_ylabel(r"$Z_{\rm crit}$")
top.legend(frameon=False)
bottom.plot(radii, [data["shell"][r] - data["ball"][r] for r in radii], "o-", color="black")
bottom.set_ylabel("shell minus ball")
bottom.set_xlabel("root-mean-square radius (fm)")
bottom.set_ylim(bottom=0)
fig.tight_layout()
fig.savefig(HERE / "shell_ball.png", dpi=220, metadata={"Software": None})
