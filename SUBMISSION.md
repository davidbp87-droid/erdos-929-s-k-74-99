# Submission — Erdős Problem #929 (PARTIAL, finite)

> **Correction / citation update (2026-12-26).** The Jacobsthal function in OEIS A048670 determines S(k) beyond k=99 by the same reduction (submission f3zvm5). Any wording below presenting the S(k) values/range as new ground beyond that reduction is withdrawn; cite A048670 accordingly. This correction supersedes any contrary novelty, priority, sharpness or wording claim anywhere below in this package. Signed: David Balsa <davidbp87@gmail.com>. Consent to publish: yes. AI disclosure: prepared with Muse Spark 1.3; David Balsa did not personally check this work. No peer review. Finite partial result only — not a complete solution and not prize-eligible.


**Claim.** Exact S(k) extended from k <= 73 (July 2026 working report) to
k <= 99: S(k) = 43 for 74 <= k <= 89 and S(k) = 47 for 90 <= k <= 99, where
S(k) is the least x with a positive-density set of n such that each of
n+1,...,n+k is divisible by a prime <= x. Via the report's reduction to the
primorial Jacobsthal function: exhaustive canonical branching proves no cover
of [1,45] by nonzero residues mod odd primes <= 43 (8.78e9 nodes), so
h(14) = 90; explicit covers at p_r = 43 (m = 44) and p_r = 47 (m = 49) give
the witnesses and positive-density CRT classes. h(14) = 90 agrees with OEIS
A048670 and classical tables — the value is not new; the independent
exhaustive certification in S(k) form is the contribution. Problem #929
remains open; finite partial, not a solution, not prize-eligible.

**Verification.** Node-count control at p_r=31 matches the report exactly
(5,736,589); p_r=37/41 controls reproduce the report; verify.py checks
witnesses, CRT classes, gcds and negative controls (stdlib only).

**Novelty checked 25 December 2026:** no erdosproblemaday submission on
#929 and no December-2026 Zenodo deposit specific to #929 found by
exact-phrase search; OEIS A048670 b-file read directly. Dated negative
searches, not proof of absence.

Signed: David Balsa <davidbp87@gmail.com>
Consent to publish: yes.
AI disclosure: produced with Muse Spark 1.3 (Meta). David Balsa did not
personally check the mathematics. No peer review has taken place.
Classification: PARTIAL / finite computation; no prize claim.

- **Repository:** https://github.com/davidbp87-droid/erdos-929-s-k-74-99
