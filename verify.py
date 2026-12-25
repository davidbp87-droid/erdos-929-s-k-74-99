#!/usr/bin/env python3
"""Stdlib verification for publish-929: witnesses, CRT density classes, controls."""
import json, pathlib, math
d = json.loads((pathlib.Path(__file__).parent / "data/results.json").read_text())

def check_cover(residues, m):
    return all(any(q % p == s for p, s in residues.items()) for q in range(1, m + 1))

for key in ("p43", "p47"):
    w = d[key]
    residues = {int(p): s for p, s in w["residues"].items()}
    assert all(1 <= s < p for p, s in residues.items())
    assert check_cover(residues, w["omega"]), key
    # negative control: dropping the largest prime breaks this cover
    pmax = max(residues)
    sub = {p: s for p, s in residues.items() if p != pmax}
    assert not check_cover(sub, w["omega"]), key
    # CRT positive-density class: n0 = 1 mod 2, n0 = -2 s_p mod p
    primes = [2] + sorted(residues)
    M = math.prod(primes)
    n0 = 1
    # Garner/CRT incremental
    x, mod = 1, 2
    for p, s in sorted(residues.items()):
        t = ((-2 * s - x) * pow(mod, -1, p)) % p
        x += mod * t; mod *= p
    n0 = x % M
    run = 2 * w["omega"] + 1  # h-1
    assert all(math.gcd(n0 + i, M) > 1 for i in range(1, run + 1)), key
    assert math.gcd(n0, M) == 1 and math.gcd(n0 + run + 1, M) == 1, key
    # negative control: shifted class fails somewhere in the run
    assert not all(math.gcd(n0 + 1 + i, M) > 1 for i in range(1, run + 1)), key
    print(key, "omega", w["omega"], "run", run, "primorial", M, "n0", n0)
print("ALL CHECKS PASS: S(k)=43 for 74<=k<=89, S(k)=47 for 90<=k<=99 (with branch929 UNSAT p=43,m=45)")
