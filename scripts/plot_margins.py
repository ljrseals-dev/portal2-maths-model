#!/usr/bin/env python3
"""Render reachability margin histograms to results/figures/."""
import json, os, sys
from collections import defaultdict

def main(path):
    try:
        import matplotlib.pyplot as plt
    except ImportError:
        print("matplotlib not installed; skipping plots.", file=sys.stderr); return
    by = defaultdict(list)
    with open(path) as f:
        for line in f:
            e = json.loads(line)
            if e["probe"] == "reachability":
                by[e["subsystem"]].append(e["fields"]["margin"])
    out = "results/figures"; os.makedirs(out, exist_ok=True)
    for sub, ms in by.items():
        fig, ax = plt.subplots(figsize=(6, 4))
        ax.hist(ms, bins=20, edgecolor="black")
        ax.axvline(0, color="red", linestyle="--", label="gate threshold")
        ax.set_title(f"Reachability margin - {sub}"); ax.legend()
        fig.tight_layout(); fig.savefig(os.path.join(out, f"margin_{sub}.png"), dpi=150)
        plt.close(fig); print(f"wrote {out}/margin_{sub}.png")

if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else "portal2_maths.jsonl")
