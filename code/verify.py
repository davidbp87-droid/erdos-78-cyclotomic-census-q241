#!/usr/bin/env python3
"""Verify census.csv with the independent verify2 binary; negative controls."""
import csv, subprocess, sys, os
here = os.path.dirname(os.path.abspath(__file__))
root = os.path.dirname(here)
rows = list(csv.DictReader(open(os.path.join(root, "data", "census.csv"))))
assert len(rows) == 366, len(rows)
seen = set()
for r in rows:
    key = (r["q"], r["d"], r["mask"])
    assert key not in seen; seen.add(key)
    out = subprocess.run([os.path.join(here, "verify2"), r["q"], r["d"], r["mask"]],
                         capture_output=True, text=True, timeout=300)
    om, al = out.stdout.split()
    assert int(om) == int(r["omega"]) and int(al) == int(r["alpha"]), (r, out.stdout)
print("census 366/366 omega/alpha match independent implementation")
# negative controls: known Paley values and a corrupted row must be caught
def check(q, d, mask):
    out = subprocess.run([os.path.join(here, "verify2"), str(q), str(d), str(mask)],
                         capture_output=True, text=True)
    return tuple(map(int, out.stdout.split()))
assert check(101, 4, 5) == (5, 5)      # Paley 101
assert check(197, 4, 5) == (8, 8)      # Paley 197
assert check(73, 6, 7) == (6, 6)       # own earlier q=73 graph
assert check(101, 4, 5) != (6, 5)      # corrupted omega would fail
print("negative controls PASS")
print("ALL CHECKS PASS")
