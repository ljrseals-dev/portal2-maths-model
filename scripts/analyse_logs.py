#!/usr/bin/env python3
import json, sys
from collections import Counter, defaultdict
def load(p):
    ev=[]
    with open(p) as f:
        for n,l in enumerate(f,1):
            l=l.strip()
            if not l: continue
            try: ev.append(json.loads(l))
            except json.JSONDecodeError as e: print(f"bad line {n}: {e}",file=sys.stderr)
    return ev
def report(ev):
    if not ev: print("no events"); return
    print("=== probe call frequency ===")
    for p,c in Counter(e["probe"] for e in ev).most_common(): print(f"  {p:16s} {c:6d}")
    print("\n=== gate outcomes ===")
    gate=defaultdict(lambda:[0,0])
    for e in ev:
        f=e["fields"]
        if "safe" in f: gate[(e["subsystem"],e["probe"])][0 if f["safe"] else 1]+=1
    for (s,p),(ok,bad) in sorted(gate.items()):
        print(f"  {s:16s} {p:14s} safe={ok:3d} unsafe={bad:3d} reject={100*bad/(ok+bad):.1f}%")
    print("\n=== reachability margins ===")
    by=defaultdict(list)
    for e in ev:
        if e["probe"]=="reachability": by[e["subsystem"]].append(e["fields"]["margin"])
    for s,ms in by.items():
        ms.sort();n=len(ms)
        print(f"  {s} n={n} min={ms[0]:.2f} p50={ms[n//2]:.2f} max={ms[-1]:.2f}")
    bg=[e for e in ev if e["probe"]=="brute_genius"]
    if bg:
        print(f"\n=== brute_genius === events={len(bg)} best={max(e['fields']['fitness'] for e in bg):.3f}")
if __name__=="__main__":
    report(load(sys.argv[1] if len(sys.argv)>1 else "portal2_maths.jsonl"))
