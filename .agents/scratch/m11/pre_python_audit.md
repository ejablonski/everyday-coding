# Pre-Rewrite Python Verification Audit — `m11` (`11.monotonic_stacks_and_queues.tex`)

- **Date:** 2026-12-25
- **Scope:** All 22 existing items from Scholar's `[VERIFY-IN-PYTHON]` checklist + 2 new-example prototypes (`[5, 4, 2, 1, 3], K=3` and plateau histograms `[2, 1, 5, 5, 2, 3]` / `[1, 4, 4, 1]`).
- **Result:** **24 / 24 checks PASSED** (including exact confirmation of Scholar's `[BLOCKER]` bug on Exercise 12 with duplicate heights).

| # | Item Verified | Result | Key Verified Values / Notes |
|---|---|---|---|
| 1 | Ex 1: R-to-L NGE stack on `[160, 190, 175]` | PASS | `popped=[175]`, stack `[190, 160]` |
| 2 | Sec 2.1: Four queries on `[3, 1, 4, 2]` | PASS | NGE `[4,4,-1,-1]`, PGE `[-1,3,-1,4]`, NSE `[1,-1,2,-1]`, PSE `[-1,-1,1,1]` |
| 3 | Ex 2: Four queries on `[6, 2, 5, 4]` | PASS | NGE `[-1,5,-1,-1]`, PGE `[-1,6,6,5]`, NSE `[2,-1,4,-1]`, PSE `[-1,-1,2,2]` |
| 4 | Sec 2.2: NGE spans on `[5, 2, 5, 7]` | PASS | `[3, 1, 1, 0]` |
| 5 | Ex 3: Daily temps stress tests | PASS | `[1,2,1,0,0]` (`[3,4]`), `[0,0,0,0]` (`[0,1,2,3]`), `[0,0,0,0]` (`[0,1,2,3]`) |
| 6 | Sec 2.3: Partition counts on `[2, 1, 2, 1]` | PASS | both-strict `12`, both-non-strict `8`, asymmetric `[1, 4, 1, 4]` (sum `10`) |
| 7 | Ex 4: Partition & min-sum on `[1, 3, 1]` | PASS | both-strict `(7, 9)`, both-non-strict `(5, 7)`, asym `PLE=[-1,0,-1], NLE=[2,2,3]`, sum `8` |
| 8 | Histogram `[2,1,5,6,2,3]`, `[4,5,4]` + 500 fuzz | PASS | `10`, `12`, 500/500 random duplicate histograms match brute force |
| 9 | Ex 5: `[3, 1, 4, 2]` & `[2, 4, 6]` | PASS | `[(-1,1,1,3), (-1,4,4,4), (1,3,1,4), (1,4,2,4)]`, max `4`; `[2,4,6] -> 8` |
| 10 | Sec 2.5: `[4,2,5,1,3]`, `[9,1,1,1]`, scan ops | PASS | `[5,5,5]`, `[9,1,1]` vs. buggy `[9,9,9]`; `(10^5-5e4+1)*5e4 = 2,500,050,000` |
| 11 | Ex 6: `[4, 1, 3, 5, 2], K=3` max & min | PASS | max `[4,5,5]`, states `[[0],[0,1],[0,2],[3],[3,4]]`, min `[1,1,2]` |
| 12 | Push/Pop budget + $N \le 6$ exhaustive | PASS | `[9,6,4,2,10] -> (5,4)`, `[10..100] -> (6,5)`, all $N \le 6$ perms $\le 2N-1$ |
| 13 | Worked Ex 1: NGE `[4, 5, 2, 25, 10, 8]` | PASS | `[5, 25, 25, -1, -1, -1]` |
| 14 | Worked Ex 2: Daily Temps | PASS | `[1, 1, 4, 2, 1, 1, 0, 0]` |
| 15 | Worked Ex 4 & Fig 3: Sliding Window Max | PASS | `[3, 3, 5, 5, 6, 7]` |
| 16 | Worked Ex 5 & Listing 6 + 300 fuzz | PASS | `PLE=[-1,-1,1,-1], NLE=[1,3,3,4]`, sum `13`; 300/300 signed fuzz pass mod $10^9+7$ |
| 17 | Worked Ex 6, Ex 8 + 150 brute fuzz | PASS | `"1219"`, `"200"`, `"123"`, `"0"`; 150/150 match exact $\binom{|S|}{K}$ brute force |
| 18 | Ex 10: Circular `[2, 3, 1]` | PASS | guarded `[1, 0, 1]`, buggy unguarded `[4, 0, 1]` |
| 19 | Ex 11: Subarray ranges `[1, 3, 2]` + 200 fuzz | PASS | $\sum\min = 10, \sum\max = 15$, diff `5`; 200/200 modular negation identity pass |
| 20 | Ex 12: Visible people + duplicate bug + 400 fuzz | PASS | `[10,6,8,5,11,9] -> [3,1,2,1,1,0]`; **BUG CONFIRMED:** strict `<` gives `[3,1,1,0]` vs. true `[2,1,1,0]` on `[8,5,5,10]`; duplicate-safe fix passes 400/400 brute fuzz |
| 21 | Ex 13: Sliding window corner cases | PASS | `[7,7,7]` (max deque size `1`), `[5,2,8]`, `[8]` |
| 22 | Ex 14: Dual-deque `[8, 2, 4, 7], L=4` + 300 fuzz | PASS | `2`; 300/300 random signed + $L=0$ fuzz pass |
| 23 | Prototype A: Sec 2.5 `[5, 4, 2, 1, 3], K=3` | PASS | `[5, 4, 3]` (triggers both front-expiry at $i=3$ and back-pruning at $i=4$) |
| 24 | Prototype B: Plateau histograms | PASS | `[2, 1, 5, 5, 2, 3] -> 10`, `[1, 4, 4, 1] -> 8` |
