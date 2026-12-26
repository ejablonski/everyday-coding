# Stage 4 Post-Rewrite Python Math Audit — `m14` (`14.heaps_and_priority_queues.tex`)

- **Date:** 2026-12-26
- **Scope:** Full independent verification of every numerical claim, algebraic identity, diagram trace, Worked Example (4.1–4.6), Listing algorithm oracle, and Exercise Solution (Ex. 1–14) in the rewritten `learning_materials/14.heaps_and_priority_queues.tex`.
- **Result:** **32 / 32 suites PASSED** (temporary audit script executed in external brain scratch directory and deleted immediately afterward).

| Suite | Scope Verified | Status | Key Verified Numbers / Identities |
| :--- | :--- | :---: | :--- |
| **P1.1–P1.3** | Front Matter & Sec. 1 (`h = floor(log2 N)`, odd/even leaf boundary, Fig. 1) | PASS | `N=1,7,8,15,10^6 -> 0,2,3,3,19`; `N=8` leaves `4..7`, `N=7` leaves `3..6`; Fig. 1 `[3,7,5,12,9,8,15,14]` valid. |
| **P2.1–P2.5** | Sec. 2 (Fig. 2 push/pop, 7-node Floyd trace, `N=1..500` identities, Heapsort trace & instability) | PASS | `push(4)` 2 swaps, `pop()` 2 swaps; 7-node Floyd 4 swaps -> `[3,7,5,9,12,14,18]`; `$n_h \le \lceil N/2^{h+1}\rceil$`, `$S_3 = 11/8$`, `$\sum h(v) = v_2(N!) = N - \operatorname{popcount}(N)$` verified `$N \in [1, 500]$`; Heapsort `[4,1,7,3,5]` all 6 states; instability `[(2,a),(2,b),(1,c)] -> [(1,c),(2,b),(2,a)]`. |
| **P3.1–P3.4** | Sec. 3 mini-examples & Figs. 3–5 | PASS | Top-3 `{7,8,9}`; Fig. 3 frontier `{(2,L1,0),(3,L2,0),(7,L0,1)}`; Fig. 4 RunningMedian `[5,3.5,5,4.5,5]`; Fig. 5 prune `2` leaves root `4` and buried `5`. |
| **P4.1** | Ex. 4.1 Smallest Range covering 3 sensor streams | PASS | All 9 steps verified; optimal range `[20, 24]` (width 4). |
| **P4.2** | Ex. 4.2 `$K = 5$` Smallest-Sum Pairs (`A=[1,7,11], B=[2,4,6]`) | PASS | `[(1,2),(1,4),(1,6),(7,2),(7,4)]` with zero duplicate pushes. |
| **P4.3** | Ex. 4.3 `UpdatableMinHeap` live cancel & escalation | PASS | Pops `(1, 10)` then `(5, 20)`, `live = 0`. |
| **P4.4** | Ex. 4.4 Minimum Refueling Stops (`target=100, start=10`) | PASS | Optimal `2` stops (miles `10` and `60`). |
| **P4.5** | Ex. 4.5 Running Median duplicates `[5,5,5,1,9,5]` & `$\pm 2\times 10^9$` extremes | PASS | All 6 medians `5.0`, `L=[5,5,1]`, `U=[5,5,9]`; safe `double` midpoints `0.0` and `2e9`. |
| **P4.6** | Ex. 4.6 Sliding Window Median (`[2,6,4,8,1,0]`, `$K=3$`) | PASS | `[4.0, 6.0, 4.0, 1.0]` with cascading prune of `4` and `2`. |
| **P4.7** | Listing 7 Cooldown Scheduler vs. closed-form oracle | PASS | `500/500` random cases (including `$d = 1000$`) match exact formula. |
| **P5.1–P5.12** | All numerical Exercise Solutions (Ex. 1–7, 9–12, 14) | PASS | Ex. 3(2) `[2,3,4,5,6,7,1] -> [2,3,1,5,6,7,4]`; Ex. 5 canonical-parent 4 pops `[(1,2),(3,2),(1,6),(3,6)]`; Ex. 10 `(-2e9)-(2e9) < INT32_MIN`; Ex. 11 `(3,1)` then `None`; Ex. 14 exact `$h = \lfloor \log_d((d-1)N) \rfloor$` verified `$d \in \{2,3,4,8\}, N \in [1,500]$` + `$d=4, N=5 \to 1$`, `$N=6 \to 2$` + `$4/\log_2 4 = 2/\log_2 2 = 2$`. |
| **P6** | `DualLazyMedian` + `$2K$` periodic compaction fuzz | PASS | `2,502/2,502` cases (including 250-element strictly monotonic compaction triggers & heavy duplicates) match brute-force oracle identically. |
