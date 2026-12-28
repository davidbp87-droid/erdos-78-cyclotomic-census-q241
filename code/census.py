#!/usr/bin/env python3
"""Enumerate canonical half-degree cyclotomic unions, q prime <= 241,
d in {4,6,8,10,12} dividing q-1, and run code/mcs on each.
Canonical = first mask seen per orbit under cyclic class shift + complement;
mask must be symmetric (invariant under adding neg=((q-1)//2) mod d)
and have popcount d/2 (degree (q-1)/2)."""
import subprocess, os
here = os.path.dirname(os.path.abspath(__file__))

def primes(n):
    s = [True] * (n + 1); r = []
    for i in range(2, n + 1):
        if s[i]:
            r.append(i)
            for j in range(i * i, n + 1, i): s[j] = False
    return r

def canon(mask, d):
    forms = []
    for shift in range(d):
        m = sum(((mask >> ((i - shift) % d)) & 1) << i for i in range(d))
        forms.append(m); forms.append(m ^ ((1 << d) - 1))
    return min(forms)

combos = []
for q in primes(241):
    if q < 37: continue
    for d in (4, 6, 8, 10, 12):
        if (q - 1) % d: continue
        neg = ((q - 1) // 2) % d; seen = set()
        for mask in range(1 << d):
            if bin(mask).count("1") != d // 2: continue
            if any(((mask >> i) & 1) != ((mask >> ((i + neg) % d)) & 1) for i in range(d)): continue
            c = canon(mask, d)
            if c in seen: continue
            seen.add(c); combos.append((q, d, mask))
print(len(combos), "combos")
for q, d, mask in combos:
    r = subprocess.run(["nice", "-n", "10", os.path.join(here, "mcs"), str(q), str(d), str(mask)],
                       capture_output=True, text=True, timeout=300)
    print(r.stdout.strip(), flush=True)
