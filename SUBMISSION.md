Problem: 449
Claim: a verified partial result (finite census extension)
Name: David Balsa
Consent to publish: yes

Erdős #449, finite partial result: exact census of nearby divisor
pairs r(n) = #{(d1,d2): d1|n, d2|n, d1<d2<2d1} against τ(n) for all
n ≤ 10^9, extending our 10^8 census (batch am2, 2026-12-29) by 10x.
Σr = 39,980,301,003; #{r>Kτ} for K=0..20 in the repository;
max r and max r/τ at n=735,134,400 (r=102,305, τ=1,344, ratio≈76.12);
2r+τ ≥ τ²/τ⁺ checked for all n ≤ 10^9 (0 failures). The qualitative
question is already disproved in the literature; no complete solution,
emerald/diamond or prize is claimed. Verification: segmented
factorisation census with checkpoints every 10^7, independent SPF
second implementation agreeing at 10^7, brute force to 2000, negative
controls, clean-copy run.sh, SHA256SUMS. Novelty searches 2026-12-29
(EPAD, OEIS initial terms, Zenodo/DataCite, teorth, web/GitHub,
headline numbers) located no larger census; negative search is not a
priority claim.

Tools: Muse (Meta) Spark 1.3 produced the code, computation and text.
David Balsa authorized publication under his name but did not
personally check the mathematics. No human peer review.
