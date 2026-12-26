# Stage 4 Round-1 Consolidated Revision List — `m14` (`14.heaps_and_priority_queues.tex`)

- **Round-1 Verdicts:** `post-human`: `REVISE` (3 items) | `post-scholar`: `REVISE` (4 items) | `post-tech-visual`: `REVISE` (3 items)
- **Verified Untouched (0 Defects — Do NOT Alter):**
  - All **8 standalone C++23 listings** in Section 5.3 (`sec5_code.tex` verified 0 UB/overflow/logic defects).
  - All **6 TikZ figures** (`fig:m14_*` verified 0 collisions/clips/errors).
  - Preamble, canonical 9-section + 3 back-matter layout, 16 `\idxterm` entries, 25 `\modlink` links, `m14_` labels, zero interactivity wording, and the 4 historical Version History rows.

## Required Surgical Fixes (`[R1-1]`–`[R1-9]`)

1. **`[R1-1]` `[BLOCKER]` (`post-human` + `post-scholar`, `[B3]`/`NEW-REGRESSION`, L1156 & L1166–1177 — `DualLazyMedian::slide` Step 3 & Shared-Map Proof):**
   - Explicitly state in Step 3 of the `formulabox` that **`prune(lower_)` MUST run before `prune(upper_)`** (matching Listing 5).
   - Rewrite Bullet 2 below the `formulabox` to replace the false claim that pruning $U$ first is safe. Prove shared-`delayed` safety rigorously in two crisp points:
     1. Any buried tombstone in $L$ is strictly $< \max(\text{live } L)$ and any buried tombstone in $U$ is strictly $> \min(\text{live } U)$, so $\text{tombstones}(L) < \max(\text{live } L) \le \min(\text{live } U) < \text{tombstones}(U)$ (zero cross-heap overlap, including during $2K$ compaction).
     2. On a boundary tie where `out == lower_.top() == upper_.top()`, Step 2 decrements `live_lo`, and running `prune(lower_)` **first** immediately pops `out` from $L$ and decrements `delayed[out]` before `prune(upper_)` ever inspects $U$—keeping `live_lo` and `live_hi` 100% synchronized with both heaps!
2. **`[R1-2]` `[MAJOR]` (`post-scholar`, `[B3]`/`NEW-REGRESSION`, L1176 — Reachable `diff` Set in `rebalance()` Proof):**
   - Update `from $\{0, 1\}$ into $\{-1, 0, 1, 2, 3\}$` to `from $\{0, 1\}$ into $\{-2, -1, 0, 1, 2, 3\}$` so sentence 1 agrees with the $\text{diff} = -2$ calculation in sentence 2.
3. **`[R1-3]` `[MAJOR]` (`post-scholar`, `[M3]`/`NEW-REGRESSION`, L716–720 — `$2S_M - S_M$` Alignment Table):**
   - Fix the `\begin{array}` column specification by removing the trailing `@{\;+\;}` (use `r@{\;=\;}c@{\;+\;}c@{\;+\;}c@{\;+\;}c@{\;+\;}c@{\;}l`) so Row 1 has no dangling `+` and Row 2 has no double `+ +` before $\tfrac{M}{2^M}$.
   - Make Row 2 algebraically consistent (either write `S_M` on the LHS with a subtraction indicator `(subtract)` / minus bar, or negate the RHS terms so Row 2 does not literally assert $-S_M = +S_M$).
   - Span all 6 RHS columns on Row 3 (`\multicolumn{6}{l}{...}`) and note $M \ge 1$ ($S_0 = 0 < 2$ when $N = 1$).
4. **`[R1-4]` `[MAJOR]` (`post-scholar`, `[M4]`/`NEW-REGRESSION`, L764 — Heapsort Lower-Bound Justification):**
   - Replace the inaccurate claim that on distinct keys the first $N/2$ extractions *all* pull a tiny leaf and *each* force $\Omega(\log N)$ steps.
   - Justify the worst-case $\Omega(N \log N)$ lower bound cleanly via the comparison-sorting bound $\log_2(N!) = \Theta(N \log N)$ (citing `\modlink{m04}{Module~04}`), and note that on distinct keys Heapsort stays $\Theta(N \log N)$ in aggregate even in the best case / on already-sorted inputs (Schaffer \& Sedgewick), dropping to $O(N)$ only on degenerate inputs like all-equal keys.
5. **`[R1-5]` `[MAJOR]` (`post-human`, `THIN-OR-DRY`/`[M9]`, L1213–1311 — Deepen Section 3.5 Event-Driven Simulation):**
   - Add a 1–2 sentence failed naive hook for Meeting Rooms / Cooldown Scheduler (why sorting meetings by end time breaks room reuse, and why ticking 1-by-1 times out when $d = 10^9$).
   - Add a crisp `\examplebeat` tick-by-tick Cooldown Scheduler trace (e.g., tasks `[A, A, A, B]` with $d = 2$, showing `tick`, `ready`, `cooling`, `ready_tick = tick + d` after `++tick`, idle fast-forward to `tick = 3` and `tick = 6`, final total `7` ticks — matching Listing 7 verbatim!).
   - Add a concise `watchoutbox` before Figure 6 covering: (a) sorting intervals by start vs. end time, (b) using `while` (not `if`) at the unlock gate so multiple newly eligible items all enter the heap, and (c) fast-forwarding idle ticks when `ready` is empty so $d = 10^9$ still runs in $O(N \log D)$.
6. **`[R1-6]` `[MAJOR]` (`post-human`, `[M13]`, L2415–2422 & L2502–2504 — Replace Duplicate Ex. 13(3)):**
   - Replace Practice Sheet Exercise 13(3) (which duplicated Ex. 11's `UpdatableMinHeap` prompt) with a disguised Section 3.5 triage problem (e.g., $N = 10^5$ telemetry jobs with $D$ distinct task types requiring a uniform cooldown $d = 10^9$ ticks between identical runs $\to$ Ready Max-Heap + Cooldown FIFO Queue with idle fast-forward in $O(N \log D)$ expected time, or closed-form max-frequency formula in $O(N)$). Update Solution 13(3) and its `\trapnote` cleanly.
7. **`[R1-7]` `[MAJOR]` (`post-tech-visual`, `NEW-REGRESSION`, L1360–1375 & L1386 — Page 24 Table Wrap & Orphan Lead-In):**
   - In Example 4.1's trace table, widen column 3 (`Range (W)`) from `p{1.75cm}` to `p{2.25cm}` so all 9 rows fit cleanly on one line.
   - Guard Example 4.2's `Step-by-step trace:` lead-in with `\Needspace*{5\baselineskip}` so it stays attached to its enumerated steps.
8. **`[R1-8]` `[MAJOR]` (`post-tech-visual`, `NEW-REGRESSION`, L1520 — Page 27 Right-Margin Bleed):**
   - Eliminate the `overfull \hbox` on Section 5.1's zero-copy $O(N)$ `std::priority_queue` bullet by placing the constructor snippet on its own indented display quote (matching `MinByCost` above it) so zero words overhang the right margin.
9. **`[R1-9]` `[MAJOR]` (`post-tech-visual`, `[M14]`, L1060–1075, L644–654, L729–739, L833–843, L966–973, L1199–1210 — Eliminate Box-Stacking Fatigue + Ex. 4 Notation Polish):**
   - Weave 1–2 brief, warm narrative bridge sentences between the stacked cards in Section 3.3 (`calloutbox` $\to$ `watchoutbox` $\to$ `tryitbox`) and between `watchoutbox` and inline `tryitbox` across Sections 2.1, 2.2, 3.1, 3.2, and 3.4 so no two framed boxes sit glued back-to-back without breathing room.
   - *(Minor bonus polish)* In Solution 4(1) (L2448), tighten `Since $d \ge 0$, $\sqrt{d}$ is strictly increasing` to `Since $u \mapsto \sqrt{u}$ is strictly increasing for $u \ge 0$`.
