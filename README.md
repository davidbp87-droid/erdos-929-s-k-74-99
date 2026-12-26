# Erdős #929 — exact S(k) to k <= 99 (confirmation; see correction) (finite partial)

> **Correction / citation update (2026-12-26).** The Jacobsthal function in OEIS A048670 determines S(k) beyond k=99 by the same reduction (submission f3zvm5). Any wording below presenting the S(k) values/range as new ground beyond that reduction is withdrawn; cite A048670 accordingly. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Status: PARTIAL, finite computation only. Problem #929 remains open; no prize claim.**

S(k) is the least x such that a positive-density set of n has each of
n+1,...,n+k divisible by a prime <= x. Erdős #929 asks to estimate S(k), in
particular whether S(k) >= k^{1-o(1)}.

The Erdős Problem a Day working report (July 2026,
https://www.erdosproblemaday.com/report/929) reduced this exactly to the
primorial Jacobsthal function h(r) (S(k) = p_{min{r: h(r)-1 >= k}}), with
h(r) = 2*omega(r)+2 where omega(r) is the longest interval [1,m] coverable by
one nonzero residue class modulo each odd prime 3..p_r, and certified exact
S(k) for k <= 73 (p_r <= 41).

## Finite result (confirmation; see correction above)

Exhaustive canonical branching (branch on the prime covering the first
uncovered position; position 0 normalised uncovered — the report's own
enumeration scheme, reimplemented in C with bitmask masks):

- p_r = 43: cover of [1,44] found (witness residues in data/results.json);
  **no cover of [1,45]** — exhaustive UNSAT, 8,776,829,348 nodes, 169 s user
  time at `nice -n 19` on a shared VM (25 Dec 2026). Hence omega(14) = 44,
  h(14) = 90, and **S(k) = 43 for 74 <= k <= 89**.
- p_r = 47: cover of [1,49] found (1,142,249,466 nodes), giving a run of
  length 99, so S(k) <= 47 for k <= 99; combined with h(14) = 90 (S(k) > 43
  for k >= 90) and no prime between 43 and 47, **S(k) = 47 for 90 <= k <= 99**.

This extends the report's exact S(k) table from k <= 73 to **k <= 99**, with
explicit positive-density residue classes modulo 43# and 47# (constructed and
checked in verify.py: n0 = 1 mod 2, n0 = -2 s_p mod p; endpoints coprime to
the primorial).

**Honesty note:** h(14) = 90 is not a new value — it is in OEIS A048670
(b-file checked 25 Dec 2026, terms through n = 71) and classical tables
(Hagedorn; Ziller–Morack to p_r = 251; Weeks, Oct 2026, to r = 71). The
contribution is an independent exhaustive certification extending the
July 2026 report's verified range, in S(k) form, with witnesses. No
asymptotic progress is claimed.

## Verification

- Controls: p_r=31, m=29 UNSAT node count 5,736,589 — identical to the
  report's pure-Python enumerator; p_r=37/41 UNSAT reproduce omega = 32/36
  (h = 66/74) from the report.
- `verify.py` (stdlib only): checks both witness covers position by
  position; negative controls (dropping the largest prime breaks each cover;
  shifted CRT class fails); builds CRT density classes and checks every gcd
  in the run plus coprime endpoints.
- Second formulation attempted: SAT encoding (exactly-one residue per prime,
  CaDiCaL/Glucose/MapleCM via python-sat) did not finish the p_r=41 control
  within 90 s each under shared-CPU load, so it is not used as evidence; the
  UNSAT rests on the canonical-branching exhaustiveness argument stated in
  the report §3.2, whose node counts match at p_r=31 exactly.

Run: `gcc -O2 -o branch929 branch929.c && ./branch929 43 44 && ./branch929 43 45`
(second run ~3 min user time), `python3 verify.py`.

## Novelty check (25 December 2026)

- No submission on Erdős #929 found at erdosproblemaday.com (exact-phrase search).
- No December-2026 Zenodo deposit specific to #929 found (exact-phrase search).
- OEIS A048670 b-file read directly 25 Dec 2026 (h(14)=90 already present;
  see honesty note). Dated negative searches, not proof of absence.
