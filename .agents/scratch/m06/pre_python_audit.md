# Pre-Rewrite Python Math Audit — Module 06 (`m06`)

**Date:** 2026-12-17  
**Script Status:** 37 / 37 checks **PASS** (temporary script executed in external scratch dir and deleted immediately afterward).

| Suite | Scope Verified | Result | Key Notes / Pre-Existing Discrepancies Caught |
|---|---|---|---|
| S1 | Fib plain calls $2f(n+1)-1$ ($n=0\dots 5, 40$), memo calls $2n-1$ ($n=5,40$), speedup $>4\times 10^6$, 64-bit overflow ($f(92) \le 2^{63}-1 < f(93)$) | PASS | `2n - 1` fails at `n = 0` (`sim_memo(0) = 1`, not `-1`); add `n >= 1` precondition and note tight $\Theta(\varphi^n)$ bound. |
| S2 | Climbing Stairs $n=1\dots 4 \to [1,2,3,5]$ | PASS | Exact match. |
| S3 | House Robber Fig. 1 (`[2,7,9,3,1,8] -> 19`) & Ex 4.1 (`[2,7,9,3,1] -> 12`) | PASS | Arithmetic exact; Ex 4.1 duplicates Fig. 1 prefix (replace in Stage 3B). |
| S4 | Coin Change Fig. 2 comb `[1,1,2,2]` vs perm `[1,1,2,3]`; min coins `{1,3,4}` $A=0\dots 4 \to [0,1,2,1,1]$ | PASS | Arithmetic exact; loop body & formula missing in Sec 2–4 & Fig. 2. |
| S5 | LIS `[3,1,4,2] -> 2` & Ex 4.3 `[10,9,2,5,3,7,101,18] -> 4` | PASS | Exact match. |
| S6 | Grid $\binom{38}{19} = 35{,}345{,}263{,}800$, $\binom{40}{20} = 137{,}846{,}528{,}820$; Fig. 3 (`7`) & Ex 4.2 (`6`) | PASS | Arithmetic exact; Ex 4.2 duplicates Fig. 3 top 2 rows (replace in Stage 3B). |
| S7 | Kadane's `[-2,1,-3,4,-1,2] -> 5` | PASS | Exact match. |
| S8 | LCS `"ABCDE"` vs `"ACE"` (`3`) & `"ABCB"` vs `"BDCB"` (`3`) | PASS | Exact match. |
| S9 | Edit Distance `"kitten"` $\to$ `"sitting"` (`3`) | PASS | Exact match. |
| S10 | 1-item Knapsack fwd/bwd; 3-item Ex 4.6 (`8`); Equal Partition `[1,5,11,5]` (`True`); 40 MB vs 40 KB | PASS | Exact match. |
| S11 | Palindromes of `"aba"` (`4`); Matrix Chain `[10,30,5,60]` (`4500`); $\sum_{\ell=2}^N (N-\ell+1)(\ell-1) = \binom{N+1}{3}$ ($N=1\dots 24$) | PASS | Exact match; $\binom{N+1}{3}$ identity verified for all $N=1\dots 24$. |
| S12 | $18! \approx 6.40\times 10^{15}$, $18\cdot 2^{18} = 4{,}718{,}592$; 3-node graph (`30`/`25`/`45`); Coin Change parent recon (`[3,3]`) | PASS | **Blocker confirmed:** Existing doc conflates open Hamiltonian path from `0` (`30`) with closed TSP tour (`45`) and unconstrained open path (`25`). |
| S13 | Exercises 1, 3, 4, 5, 10, 11, 12, 14 | PASS | All numerical answers exact; Ex 14 reachable transition count confirmed as $(N-1)+(N-1)(N-2)2^{N-3}$ ($\approx \frac{1}{8}N^2 2^N$, not $\frac{1}{2}$). |
