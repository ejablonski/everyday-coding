# Stage 4 Full Post-Rewrite Python Verification Audit — `m11` (`11.monotonic_stacks_and_queues.tex`)

- **Date:** 2026-12-25
- **Automated Gate:** `verify_learning_materials.py --strict-dir --cpp --pdf` — **`0` errors, `0` warnings**, **`cpp_checked=13`**, **`0` interactivity hits** (outside Further Reading Brilliant.org).
- **Python Math Audit Result:** **36 / 36 suites PASSED** (including `1,000` randomized differential stress checks across the 4 newly added core algorithms against brute-force / DP / prefix-suffix / tree-invariant oracles).

| # | Chapter Section / Item | Verified Values / Proof Check | Status |
|---|---|---|---|
| 1 | Sec. 1 / Ex. 1 (`[160, 190, 175]`) | R-to-L popped `[175]`, stack `[190, 160]` | PASS |
| 2 | Sec. 2.1 (`[5, 2, 5, 7]`) | NGE idx `[3, 2, 3, -1]`, PGE idx `[-1, 0, -1, -1]` | PASS |
| 3 | Sec. 2.1 / Ex. 2 (`[6, 2, 5, 4]`) | NGE `[-1,2,-1,-1]`, PGE `[-1,0,0,2]`, NSE `[1,-1,3,-1]`, PSE `[-1,-1,1,1]` | PASS |
| 4 | Sec. 2.2 Daily Spans (`[5, 2, 5, 7]`) | `[3, 1, 1, 0]` | PASS |
| 5 | Sec. 2.2 Online Stock Spans | `[100,80,60,70,60,75,85] -> [1,1,1,2,1,4,6]` | PASS |
| 6 | Ex. 3 Stress Tests | `[2,5,3,7,1] -> [1,2,1,0,0]` (`[3,4]`); `[5,5,5,5]` & `[9,7,5,3] -> [0,0,0,0]` (`[0,1,2,3]`) | PASS |
| 7 | Sec. 2.3 (`[2, 1, 2, 1]`) | both-strict `12`, both-non-strict `8`, asym `[1, 4, 1, 4]` (sum `10`) | PASS |
| 8 | Ex. 4 (`[1, 3, 1]` Debug) | buggy both `<` `(7, 9)`, both `<=` `(5, 7)`, fixed `PLE=[-1,0,-1], NLE=[2,2,3]`, sum `8` | PASS |
| 9 | Sec. 2.4 / Fig. 1 Histograms | `[2,1,5,6,2,3] -> 10`, `[1,4,4,1] -> 8`, `[4,5,4] -> 12` | PASS |
| 10 | Ex. 5 (`[3, 1, 4, 2]` & `[2, 4, 6]`) | `4` and `8` (vs. `0` without flush) | PASS |
| 11 | Sec. 2.5 (`[5, 4, 2, 1, 3], K=3`) | `[5, 4, 3]` (front expiry + back pruning) | PASS |
| 12 | Sec. 2.5 / Fig. 3 (`[1,3,-1,-3,5,3,6,7]`) | `[3, 3, 5, 5, 6, 7]` | PASS |
| 13 | Ex. 6 (`[4, 1, 3, 5, 2], K=3`) | max `[4, 5, 5]` (states `[[0],[0,1],[0,2],[3],[3,4]]`), min `[1, 1, 2]` | PASS |
| 14 | Sec. 3.1 / Fig. 2 (`[7, 4, 2, 6]`) | NGE idx `[-1, 3, 3, -1]` (`NGE[2]=6, NGE[1]=6`) | PASS |
| 15 | Sec. 3.2 / Ex. 7 (`[10,9,8,7,6,100]`) | `6` pushes + `5` pops $= 11 = 2N - 1$ | PASS |
| 16 | Sec. 3.3 / Ex. 8 Lexicographical | `"14390",1 -> "1390"`, `"cbacdcbc" -> "acdb"`, `"10200",1 -> "200"`, `"12345",2 -> "123"`, `"100",1 -> "0"` | PASS |
| 17 | Sec. 3.4 Circular (`[3, 1, 2]`) | `[0, 1, 1]` | PASS |
| 18 | Ex. 10 Circular (`[2, 3, 1]`) | guarded `[1, 0, 1]` vs. buggy `[4, 0, 1]` | PASS |
| 19 | Sec. 3.5 / Ex. 12 Visible Right | `[8,5,5,10] -> [2,1,1,0]`, `[5,5,10] -> [1,1,0]`, `[10,6,8,5,11,9] -> [3,1,2,1,1,0]` | PASS |
| 20 | Sec. 3.6 / Fig. 4 Trapping Water | `[4,2,0,3,2,5] -> 9` (layers `2, 2, 1, 4`) | PASS |
| 21 | Sec. 3.7 2D Binary Matrix | `[[1,0,1,1],[1,1,1,1],[0,1,1,1]] ->` rolling `[1,0,1,1],[2,1,2,2],[0,2,3,3]`, max `6` | PASS |
| 22 | Sec. 3.8 Dual-Deque (`[10,1,2,4,7,2], L=5`) | length `4` (`[2, 4, 7, 2]`) | PASS |
| 23 | Ex. 14 Dual-Deque (`[8, 2, 4, 7], L=4`) | length `2` | PASS |
| 24 | Sec. 3.9 / Fig. 5 Prefix Deque | `[2,-1,3,-2,4], S=4 -> P=[0,2,1,4,2,6]`, shortest `1` (`[4]`) | PASS |
| 25 | Sec. 3.10 Monotonic Queue DP | `[2,5,1,4,2], K=2 -> dp=[2,7,3,7,5]`, ans `5` | PASS |
| 26 | Sec. 3.11 / Fig. 6 Min-Cartesian Tree | `[3,1,5,2,4] ->` root `1`, right spine `[1,3,4]`, `L[1]=0, R[1]=3, L[3]=2, R[3]=4` | PASS |
| 27 | Ex. 4.1 Plateau Histogram | `[2, 1, 5, 5, 2, 3] -> 10` | PASS |
| 28 | Ex. 4.2 Dual-Evict Window | `[6, 3, 2, 5, 1, 4], K=3 -> [6, 5, 5, 5]` | PASS |
| 29 | Ex. 4.3 Trapping Rain Water | `[3, 0, 1, 3, 0, 2] -> 7` (layers `1, 4, 2`) | PASS |
| 30 | Ex. 4.4 Signed Prefix Deque | `[1, 3, -2, 4, 2], S=6 -> P=[0,1,4,2,6,8]`, shortest `2` (`[4, 2]`) | PASS |
| 31 | Ex. 4.5 Sliding-Window DP | `[1,-3,4,2,-5,1], K=2 -> dp=[1,-2,2,0,-5,-4]`, ans `-4` | PASS |
| 32 | Ex. 4.6 Guarded Lexicographical | `remove_k("1432219", 3) == "1219"`, `smallest_distinct("cdadabcc") == "adbc"` | PASS |
| 33 | Ex. 4.7 Signed Subarray Mins | `[4,-2,3,-2] -> PLE=[-1,-1,1,-1], NLE=[1,3,3,4]`, sum `-9 == 999,999,998 (mod 10^9+7)` | PASS |
| 34 | Ex. 11 Subarray Ranges (`[1, 3, 2]`) | $\sum\min = 10, \sum\max = 15$, diff `5` | PASS |
| 35 | Ex. 13 Window Corner Cases | `[7,7,7]` (max size `1`), `[5,2,8]`, `[8]` | PASS |
| 36 | Differential Fuzz (`250 x 4`) | `shortest_ge_sum`, `min_jump_dp`, `trap_water`, `min_cartesian` vs. exact oracles | PASS |
