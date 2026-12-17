# Stage 4 Independent Python Math Audit — Module 06 (`m06`)

**Date:** 2026-12-17  
**Result:** **32 / 32 checks PASS** (0 failures; temporary Python script executed in external scratch dir and deleted immediately).

| Suite | Scope Verified | Result | Key Verified Values |
|---|---|---|---|
| S1 | Fib plain calls $2f(n+1)-1$ ($n=0\dots 5, 40$), memo calls $2n-1$ ($n=5, 40$), $f(92)$ 64-bit bound | PASS | `15`, `331,160,281`; `9`, `79`; $f(92)=7{,}540{,}113{,}804{,}746{,}346{,}429$ |
| S2 | Sec 1.2: 4-cycle $A-B-C-D-A$ longest simple paths | PASS | $A\to B = 3$, $B\to C = 3$, $A\to C = 2$ |
| S3 | Sec 1.3: Max Product Subarray `[-2, 3, -4]` | PASS | Full `24` vs. naive `3` |
| S4 | Sec 2.1: 4-state min-cost stairs `[0, 10, 15, 20]` | PASS | `dp = [0, 10, 15, 30]` |
| S5 | Sec 2.2, Fig. 1, Ex 4.1: House Robber | PASS | `[2,1,1,2] -> 4` (alt `3`); Fig. 1 `-> 19`; Ex 4.1 `[5,1,2,10,6,2] -> 17` |
| S6 | Sec 2.3, Fig. 2, Ex 2, Ex 11: Coin Change | PASS | `{1,3,4}, 6 -> 2`; Ex 2 `{1,5,6}, 10 -> 2` (`[5,5]`); Fig. 2 `comb=2, perm=3`; Ex 11 `comb=3, perm=5` |
| S7 | Sec 2.4 & Ex 4.3: Patience Sorting LIS + reconstruction | PASS | `[3,1,4,2,5] -> tails=[1,2,5]` (len 3); `[3,4,1] -> tails=[1,4]`, seq `[3,4]`; Ex 4.3 `[2,3,7,18]` (len 4) |
| S8 | Sec 2.5, Ex 4.2, Ex 10: Grid + Obstacles + Rolling 1D | PASS | Fig. 3 `7`; Ex 4.2 obstacle grid `10`; Ex 10 `[15,16,19]` |
| S9 | Sec 2.6 & 2.7: Kadane & State-Machine Stock Cooldown | PASS | Kadane `5`; Stock `[1,2,3,0,2] -> 3` |
| S10 | Sec 2.8 & Ex 4: LCS & Edit Distance | PASS | LCS `3` & `3`; `"kitten"->"sitting" = 3`; Ex 4 `"cat"->"cute" = 2` |
| S11 | Sec 2.9 & Ex 5: 0/1, Unbounded, Greedy Knapsack | PASS | Greedy `30` vs opt `44`; Unbounded `[0,0,5,8,10,13,16]`; Ex 5 bwd `11` vs fwd `12` |
| S12 | Sec 2.10: Prefix-Partition minimax `[2, 5, 1, 4], k=2` | PASS | Optimal max-block sum `7` (`[2,5] | [1,4]`) |
| S13 | Sec 2.11 & Ex 4.9: Matrix Chain, $\binom{N+1}{3}$, Weighted Interval Scheduling | PASS | `4,500` vs `27,000` ($6\times$); $\binom{N+1}{3}$ verified $N=1\dots 19$; Ex 4.9 `dp = [0, 5, 6, 10, 12]` |
| S14 | Sec 2.13, Ex 4.10, Ex 14: Bitmask TSP, $3^{15}$, 64-bit RAM | PASS | Closed `45`, open from `0` `30`, unconstrained `25`; $3^{15} = 14{,}348{,}907$; RAM `6.71 GB` |
| S15 | Sec 2.14: 4-node Tree MIS | PASS | `dp[0] = (13, 18) => 18` |
| S16 | Ex 1 Frog Jump & Ex 12 Circular House Robber | PASS | Frog `[0, 20, 30, 30]`; Circular `3` & `4` |
