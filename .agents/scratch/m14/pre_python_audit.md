# Pre-Rewrite Python Math Audit — `m14` (`14.heaps_and_priority_queues.tex`)

- **Date:** 2026-12-26
- **Script:** Executed in external brain scratch directory and deleted immediately after completion.
- **Overall Result:** **35 / 35 suites PASSED** (all existing numerical traces/answers verified; all Scholar/Programmer overflow & mathematical counterexamples programmatically confirmed).

| Suite | Scope Verified | Status | Key Verified Numbers / Findings |
| :--- | :--- | :---: | :--- |
| **S1.1–S1.3** | Fig. 1 array layout, min-heap validity, 0-based parent/child inverse ($p \in [0, 999]$) | PASS | `H=[3,7,5,12,9,8,15,14]` valid; `left(1)=3`, `right(1)=4`, `parent(1)=0`, leaves `4..7`. |
| **S2.1–S2.2** | Fig. 2 `push(4)` & `pop()` traces | PASS | `push(4)` -> `[3,4,5,7,9,8,15,12]` (2 swaps, `7->3->1`); `pop()` -> `[5,7,8,12,9,14,15]` (2 swaps, `0->2->5`). |
| **S3.1–S3.5** | Floyd Heapify identities ($N \in [1, 1000]$) & top-down counterexample | PASS | $n_h \le \lceil N/2^{h+1}\rceil$, $\sum h(v) = N - \operatorname{popcount}(N) = v_2(N!)$, $S_M = 2 - (M+2)/2^M$ ($M=1..39$), worst `sift_up` $= 34$ ($N=15$) and $10$ ($N=7$); top-down `sift_down` on `[1,2,3,4,5,6,0]` leaves `[1,2,0,4,5,6,3]`. |
| **S4.1–S4.4** | Section 3 mini-examples & Figs. 3–4 | PASS | Top-3 `{7,8,9}`; RunningMedian `[5,2,10,4,7]` -> `[5,3.5,5,4.5,5]`; Sliding median `[4,1,3,5,2,6]` ($K=3$) -> `[3,3,3,5]`; Fig. 4 prune leaves root `4` and buried `5`. |
| **S5.1–S5.5** | All 5 legacy Worked Examples (Ex. 5.1–5.5) | PASS | Ex. 5.1 all 4 steps + `7` swaps; Ex. 5.2 `[5,2]`; Ex. 5.3 `[1,2,3,5,6,7,8,10,11]`; Ex. 5.4 `[12,8.0,8,10.0,8,9.0]`; Ex. 5.5 `[4,6,4,1]`. |
| **S6** | `DualLazyMedian` faithful translation vs. brute-force oracle | PASS | **6,007 / 6,007** directed + randomized cases (heavy duplicates, negatives, $K=1$, even/odd $K$, $K=N$, $\pm 10^9$ extremes); also asserted both tops are already clean immediately after `rebalance()` (confirming lines 1370–1371 redundant `prune()` calls can be removed). |
| **S7.1–S7.11** | All numerical Exercise Solutions (Ex. 1–7, 9, 11, 12, 14) | PASS | All existing numerical answers verified; Ex. 6 confirmed $n \le 2$ never fails and `[20,10,5]` outputs `20` vs. true `10`; Ex. 14 exact $d$-ary height $h = \lfloor \log_d((d-1)N) \rfloor$ verified across $d \in \{2,3,4,8\},\; N \in [1, 500]$. |
| **S8.1–S8.4** | Programmatic confirmation of Stage-1 `[BLOCKER]`/`[MAJOR]` counterexamples | PASS | **Scholar B1:** 32-bit `b - a` overflows (`2e9 - (-2e9) = 4e9 > INT32_MAX`). **Scholar B2:** $d/\log_2 d$ = `2.000` ($d=2$), `1.893` ($d=3$), `2.000` ($d=4$), `2.667` ($d=8$). **Programmer M3:** $(10^5)^2 + (10^5)^2 = 2\times 10^{10} > \text{INT32\_MAX}$. **Scholar M8:** Heapsort on `[(2,a),(2,b),(1,c)]` yields `[(1,c),(2,b),(2,a)]` (unstable). |
