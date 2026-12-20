# Pre-Rewrite Python Math Audit — Module 08 (`08.binary_search.tex`)

- **Date:** 2026-12-20
- **Source Verified:** `learning_materials/08.binary_search.tex` (baseline 28 pages) against Scholar's 7-suite `[VERIFY-IN-PYTHON]` checklist.
- **Result:** **48 / 48 automated checks passed** (confirming both valid baseline calculations and every pre-existing mathematical/code defect flagged in Stage 1). Temporary Python script deleted immediately after execution.

## Suite-by-Suite Summary

| Suite | Scope Verified | Status | Pre-Existing Bugs Confirmed |
|---|---|---|---|
| **S1** | $2^{10}=1{,}024$; exact worst-case `lower_bound_index` recurrence $T(N)$ vs.\ $\lceil\log_2(N+1)\rceil$ & $\lfloor\log_2 N\rfloor+1$ for $N \in \{0,1,2,3,4,8,100,10^3,10^6,10^7,10^9,10^{18}\}$ | PASS (14/14) | Confirmed L334 inconsistency: $N=8$ takes **4** worst-case BS probes ($\lceil\log_2 9\rceil=4$), not 3 (3 is pure halvings to 1, whereas $N=100$ counted 7 steps to 0). Also confirmed $\lfloor\log_2 N\rfloor+1$ requires $N \ge 1$. |
| **S2** | 32-bit two's-complement wrap ($1.5\times 10^9 + 1.8\times 10^9 \to -994{,}967{,}296 \implies /2 = -497{,}483{,}648$); negative truncation (`[-5,-4]`, `[-5,0]`); ceiling midpoint `std::midpoint(R, L) == R - (R-L)//2 == ceil((L+R)/2)` over $[-20,20]$ | PASS (5/5) | Confirmed negative `(L+R)/2` rounds toward zero (`(-5 + -4)/2 = -4 == R`), hanging under `R = mid`, and confirmed `std::midpoint(R, L)` equals exact $\lceil(L+R)/2\rceil$ with zero overflow. |
| **S3** | Fig 1 classic trace ($T=23 \to 5$ in 3 probes); Fig 2 `lb/ub(4)` on `[1,2,4,4,4,6,7]`; Ex 2 on `[2,4,4,4,7]`; $2\times 3$ and Ex 10 $3\times 4$ matrix flattening ($T=16 \to (1,2)$ in 3 steps) | PASS (5/5) | All baseline traces arithmetically accurate. |
| **S4** | Shipping `[1,2,3,4,5], D=3` ($\to 6$); Ex 4 `[3,2,2,4,1,4], D=3` ($P(6)=\text{T}, P(5)=\text{F}, C^*=6$); Sec 3.1 Rate `[3,6,7,11], H=8` ($\to 4$); integer ceiling identities; Ex 11 `float(10**17+1)==10**17` ($\text{ULP}=16$) & int32 overflow | PASS (5/5) | Confirmed Ex 4's strictly tighter lower bound $\lceil 16/3 \rceil = 6 > \max w = 4$ (disproving Sol 4's claim that $L = \max w$ is "tightest"). |
| **S5** | Rotated `[4,5,6,7,0,1,2] T=0` ($\to 4$); Ex 5 `[6,7,1,2,3,4,5] T=2,7`; Ex 13 `[1,0,1,1,1] T=0` failure; Peak `[1,2,1,3,5,6,4]` ($\to 5$); flat plateau `[2,2,2,2,3]`; Ex 6 rotated min ($\to 4$) | PASS (6/6) | Confirmed flat plateau `[2,2,2,2,3]` returns index `0` (not a strict peak), and unique rotated search fails on `[1,0,1,1,1]`. |
| **S6** | Powers of 2 ($2^{-80}, 2^{80}, 2^{-100}, 10^9/2^{100}, 2^{-52}$); 6-row $\sqrt{2}$ table; Ex 7 `math.ulp(sqrt(1e9)) == 2^-38 == 3.638e-12 > 1e-12`; Scholar counterexamples | PASS (4/4) | Confirmed L752 / L1089 precision bugs: `ulp(1e9) = 2^-23 ≈ 1.19e-7` (so real width $7.89\times 10^{-22}$ is bounded by `double` ULP), and `1e12 / 2^80 ≈ 8.27e-13 >> 2^-52` (80 iterations insufficient for wide brackets). |
| **S7** | Ex 4.1–4.5 traces; `mid <= N // mid <=> mid*mid <= N`; negative-input counterexample on `split_array_min_max`; Ex 12 `ub(x) == lb(x+1)` | PASS (9/9) | Confirmed `split_array_min_max({-5, 10, -8}, 1)` produces `left = 10 > right = -3`, skipping loop and returning wrong answer `10`. |
