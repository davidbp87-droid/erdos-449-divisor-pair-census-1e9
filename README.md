# Erdős #449 — exact census of nearby divisor pairs r(n)/τ(n), n ≤ 10^9

**Author:** David Balsa <davidbp87@gmail.com>
**Consent to publish:** yes.
**AI disclosure:** This package was produced by Muse (Meta) Spark 1.3.
David Balsa authorized the work and its publication under his name but did
not personally check the mathematics. There has been no human peer review.

## Bottom line

Finite partial result only. This is **not** a complete solution of Erdős
problem #449, not an emerald/diamond, and not eligible for any prize
(no prize for #449 was located). The qualitative question in #449 is
already answered in the negative in the literature; this package extends
our exact finite census of the quantity it asks about from 10^8
(2026-12-29, batch am2) to 10^9. No larger census was located in the
sources checked (negative search ≠ priority).

## Problem and prior work

Erdős #449: let r(n) count the pairs d1, d2 with d1|n, d2|n and
d1 < d2 < 2·d1, and τ(n) count the divisors of n. Is it true that for
every ε>0, r(n) < ε·τ(n) for almost all n? The catalogue records this
as false: for any constant K>0, r(n) > K·τ(n) on a positive-density set
of n (Kevin Ford's observation from the negative solution of #448, via
Cauchy–Schwarz with τ⁺(n) = #{k : n has a divisor in [2^k, 2^(k+1))};
Hall–Tenenbaum, *Divisors*, §4.6). With r counting unordered pairs
d1<d2<2d1 as here, the correct form of the quoted inequality is
2r(n)+τ(n) ≥ τ(n)²/τ⁺(n); the census checks it for every n ≤ 10^9
(0 failures).

## Result (exact, finite)

For every 1 ≤ n ≤ 1,000,000,000, exact aggregates in
`data/checkpoints.jsonl` (every 10^7) and `data/results.json`:

- Σ r(n) = 39,980,301,003 (mean 39.9803);
  Σ τ(n) = 20,877,697,634 (mean 20.8777);
  Σ τ⁺(n) = 13,014,003,977 (mean 13.0140).
- r(n)=0 for 486,317,085 values (48.6317%); r(n)>0 for 513,682,915.
- #{n ≤ 10^9 : r(n) > K·τ(n)} for K=0..20:
  513682915, 124829127, 50067841, 26779258, 15867745, 9988766, 6588894,
  5017156, 3346141, 2506051, 1948437, 1521021, 1174875, 875558, 689005,
  562738, 479473, 397272, 300170, 236440, 198593.
  Densities at 10^9: r>τ 12.4829%, r>2τ 5.0068%, r>5τ 0.9989%,
  r>10τ 0.1948%, r>20τ 0.01986% — all increasing with the cutoff
  (r>τ: 11.1500% at 10^7, 11.9706% at 10^8, 12.4829% at 10^9),
  consistent with the known positive-density disproof; no density
  limit is claimed here.
- First n with r(n) > K·τ(n), K=0..20 (unchanged from 10^8):
  6, 60, 360, 1260, 2520, 5040, 10080, 25200, 50400, 55440,
  110880, 110880, 166320, 277200, 332640, 554400, 720720, 720720,
  1441440, 1441440, 1441440.
- Max r(n) and max ratio r(n)/τ(n) on the range both at
  n = 735,134,400 = 2^6·3^3·5^2·7·11·13·17:
  r = 102,305, τ = 1,344, ratio ≈ 76.1198.
  (At 10^8: max at 73,513,440, r=35,748, τ=768, ratio 46.546875;
  the 10^8 checkpoint row reproduces the am2 census exactly.)

## Method and verification

- `census.c` (fresh code for this package): segmented factorisation in
  blocks of 10^7, checkpoint JSON line per block, divisor generation
  from the factorisation, insertion sort, two-pointer count of pairs
  d1<d2<2d1. Full run to 10^9 under `nice -n 10`: ~483 s wall on the
  shared machine.
- `verify2.c` (second implementation): smallest-prime-factor sieve,
  divisor generation, O(τ²) pair count straight from the definition.
  It reproduces every aggregate exactly at N=10^7
  (`data/verify2-1e7.json` vs first checkpoint row).
- `verify.py`: brute-force definition to n=2000, checkpoint
  consistency/monotonicity over all 100 rows, and 3 negative controls
  (mutated rows are rejected).
- `run.sh`: clean-copy checks (rebuilds both programs, reruns to 10^7,
  compares with the shipped checkpoint, runs `verify.py`, checks
  `SHA256SUMS`). Full reproduction:
  `./census 1000000000 10000000 > data/checkpoints.jsonl`
  after `gcc -O3 -o census census.c`.

## Novelty check (2026-12-29, before computing and before publishing)

Checked: Erdős Problem a Day board/submissions for #449 (listed
DISPROVED; no #449 census submission located); web/GitHub for
erdos-449 censuses (only our own am2 10^8 census located); OEIS by
initial terms r(1..) = 0,0,0,0,0,1,0,0,0,0,0,3,… (no matching sequence
located, hence no b-file/Links to read); Zenodo/DataCite and
teorth/erdosproblems for #449 (no census located); Dec-2026 claims
(none located for #449); headline-number searches before publishing
(no duplicate census located). This is a negative search result, not
a priority claim.
