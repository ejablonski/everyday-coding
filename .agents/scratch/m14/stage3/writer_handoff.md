# Stage 3B Writer Handoff — `m14` (`learning_materials/14.heaps_and_priority_queues.tex`)

- **Author:** `prose-writer` (Stage 3B clean-context rewrite)
- **Target File:** `learning_materials/14.heaps_and_priority_queues.tex`
- **Build & Automated Checks:**
  - `verify_learning_materials.py --strict-dir --cpp`: **PASS** (`cpp_checked=8`, 0 errors, 0 warnings)
  - 3-pass `pdflatex` check in `/tmp/m14_pdf_check`: **0 errors, 0 LaTeX warnings, 0 unresolved `??` references, 54 pages** (Practice Sheet balanced 3+3 across pp. 49–50).
  - Verbatim Stage 3A integration: all **8** C++23 listings from `.agents/scratch/m14/stage3/sec5_code.tex` and all **5** TikZ figures from `.agents/scratch/m14/stage3/diagrams.tex` embedded verbatim, plus existing `fig:two_heap_median` retained verbatim as `fig:m14_two_heap_median` with inline prose `\ref`.
  - Clean Directory Policy: verified 0 stray auxiliary files in `learning_materials/`.

---

## 1. Revision Brief Checklist Mapping (`[B1]`–`[B8]`, `[M1]`–`[M17]`)

### Blockers (`[B1]`–`[B8]`)
- **`[B1]` Canonical 9-Section Layout:** Restored exact mandatory topic monograph skeleton: Front Matter + Sections 1–9 + 3 Unnumbered Back-Matter Sections (Practice Sheet, Solutions, Version History). Folded old Sec. 4.1–4.2 into Sec. 5.1–5.2 and old Sec. 4.3 into Sec. 3.6.
- **`[B2]` Clean-Slate Rewrite & Disguised Worked Examples:** Scrapped mechanical 7-subsection flashcard cadence across Secs. 1–3; rewrote in engaging human-at-a-whiteboard prose with honest naive-approach failures, curiosity hooks, and narrative bridges between boxes. Replaced raw-array filler Worked Examples with 6 disguised cold-start problems in Sec. 4.
- **`[B3]` `DualLazyMedian::slide` Parity & Proof:** Added explicit 5-step `formulabox` in Sec. 3.4 proving why `in <= lower_.top()` leaves `lower_.top()` invariant, why a shared `delayed` map is safe on boundary duplicates, and why single-transfer `rebalance()` always restores logical balance.
- **`[B4]` Fulfill `00A` `"cancel jobs"` Promise:** Added dedicated Part 4 of Sec. 3.4 teaching ID-/version-stamped lazy deletion (`UpdatableMinHeap` in Listing 6, traced cold in Ex. 4.3 & Ex. 11) and contrasting it with an Indexed Binary Heap (`pos[id]`).
- **`[B5]` 32-Bit Signed `b - a` Midpoint Overflow Fix:** Updated Sec. 3.3 Watch-Out box, Front Matter `prereqbox`, and Ex. 4.5 to warn that uncast 32-bit `b - a` overflows on opposite-sign extremes $\pm 2 \times 10^9$ and require widening to `double` (or `std::int64_t`) *before* adding or subtracting.
- **`[B6]` Fixed $d$-ary Dijkstra Analysis (Ex. 14):** Separated indexed `decrease-key` Dijkstra ($O(E)$ sift-ups, $O(V)$ pops $\implies d \approx \max(2, \lfloor E/V \rfloor)$) from lazy-`push` Dijkstra ($O(E)$ pops too, where $d = 4$ matches binary's $d/\log_2 d = 2$ `sift_down` comparisons while halving height and improving 64-byte cache-line locality).
- **`[B7]` Fig. 2 Panel A Border Collision:** Embedded Stage 3A upgraded `fig:m14_sift_up_down` verbatim.
- **`[B8]` Module-Prefixed Non-`sol:` Labels:** Every non-`sol:` label is strictly prefixed with `m14_`.

### Majors (`[M1]`–`[M17]`)
- **`[M1]`** Sec. 1 rewritten from ER triage whiteboard progression; derived exact $h = \lfloor \log_2 N \rfloor$ via $2^h \le N < 2^{h+1}$, transitivity root-extremum proof, odd $N = 7$ leaf boundary check, and CPU cache-line / $d$-ary heap intuition aside bridging to Ex. 14.
- **`[M2]`** Sec. 2.1 motivates teleporting the last leaf to the root by watching naive child-promotion shatter completeness; scoped `sift_down` loop invariant to subtree rooted at start index $s$ (valid for both `pop()` and Floyd heapify).
- **`[M3]`** Sec. 2.2 opens with the $O(N)$ paradox, traces 7-node `[18, 9, 14, 7, 12, 3, 5]` right inline, proves $n_h \le \lceil N / 2^{h+1} \rceil$ by 2-line leaf-stripping, derives exact finite shift-and-subtract $S_M = 2 - (M+2)/2^M < 2$ ($N \ge 1$), proves $\sum h(v) = \sum_{k \ge 1} \lfloor N/2^k \rfloor = v_2(N!) = N - \operatorname{popcount}(N)$ linking `\modlink{m03}{Module~03}`, and bounds comparisons by $2(N - \operatorname{popcount}(N)) < 2N$.
- **`[M4]`** Added Sec. 2.3 **In-Place Heapsort ("Shrinking the Fence")** with 5-element trace on `[4, 1, 7, 3, 5]`, $\Theta(N \log N)$ distinct-key justification (noting all-equal $O(N)$ case), and 3-element instability counterexample `[(2, a), (2, b), (1, c)]`.
- **`[M5]`** Rewrote Sec. 3.1 with Top-$K$ inner monologue (watching max-heap evict the champion), VIP-bouncer model, plain-English `std::ranges::nth_element` gloss, consistent `Aux. Space` table column, and 64-bit $x^2 + y^2$ overflow warning.
- **`[M6]`** Rewrote Sec. 3.2 with desk-stacks hook, embedded new `fig:m14_k_way_merge` with inline `\ref`, stated exact $O(K + N \log K)$ general complexity, and unpacked Row-Sorted Matrix ($\min(M, K)$ seeding), $K$ Smallest-Sum Pairs (canonical-parent rule + 64-bit sum safety), and Smallest Range (`cur_max` + stop-when-any-list-empties).
- **`[M7]`** Rewrote Sec. 3.3 motivating the 3-step sifter with 2-case order/size invariant proof ($n \ge 1$), retained `fig:m14_two_heap_median` with inline `\ref`, fixed midpoint overflow Watch-Out, and added Generalized $|L| = K$ + `sum_lo` callout.
- **`[M8]`** Rewrote Sec. 3.4 separating single-heap ledger (`fig:m14_lazy_deletion` with inline `\ref`), Dual Lazy-Deletion 5-step proof, monotonic tombstone pileup + amortized $2K$ Floyd compaction ($O(N \log K)$ time, $O(K)$ space), and ID-/Version-Stamped vs. Indexed Binary Heap contrast.
- **`[M9]`** Added Sec. 3.5 **Event-Driven Simulation, Two-Queue Cooldown/Unlock & Regret Greedy** with new `fig:m14_two_queue_sim` (inline `\ref`), covering Earliest-Finish Resource Pool, Cooldown FIFO + Ready Max-Heap, Threshold-Unlock Two-Queue, and Regret Greedy (linking `\modlink{m10}{Module~10}`).
- **`[M10]`** Added Sec. 3.6 **Choosing the Right Extremum Structure** contrasting `\modlink{m11}{Module~11}` and `\modlink{m15}{Module~15}` with aligned $O(N \log K)$ compacted vs. $O(N \log N)$ uncompacted lazy-heap bounds.
- **`[M11]`** Rewrote Sec. 5.1–5.2 with comparator polarity origin story (`sort_heap`), all 4 Strict Weak Ordering axioms + `NaN`/componentwise partial-order traps, clean Row 3 comparator table (`struct MinByCost` below table), zero-copy move/`std::from_range` $O(N)$ build, capturing lambdas, and `std::greater<>` type vs. `std::ranges::greater{}` object distinction.
- **`[M12]`** Embedded all 8 verified Stage 3A C++23 listings in Sec. 5.3 with warm conceptual bridges before every listing (including tracing `i = n/2; i-- > 0;` on $N = 8$ and $N \le 1$, self-move-safe `pop()`, `DualLazyMedian` branching & compaction, and `UpdatableMinHeap`).
- **`[M13]`** Refreshed the 14-drill suite (8 inline + 6 Practice Sheet balanced 3+3 across 2 pages, all 6 modes covered, every solution with `\label{sol:exN}` + `\trapnote`): unspoiled Ex. 3(2); upgraded Ex. 5 (canonical-parent $K$ smallest-sum pairs), Ex. 8(2) (`unordered_map` + `set`), Ex. 10 (3 bugs: polarity + signed subtraction overflow + `<=`), Ex. 11 (unguided live job cancellation/update under duplicate priorities), Ex. 13(3) (live job queue triage), Ex. 14 (exact $h = \lfloor \log_d((d-1)N) \rfloor$ for $d \ge 2, N \ge 1$ + separated indexed vs. lazy-push Dijkstra).
- **`[M14]`** Synced preamble verbatim with `canonical_preamble.tex` (`hyperref` last, `\providecommand{\modlink}[2]{#2}`, `\whybeat`, `\subsectionbreak` = `\Needspace*{11\baselineskip}`, `notationbox` = `\Needspace*{7\baselineskip}`, canonical `\lstset` C++23 keywords, canonical airy Front Matter).
- **`[M15]`** Wired `\modlink{mXX}{...}` on all cross-module links (`m03, m04, m06, m07, m08, m10, m11, m12, m15`); expanded `\idxterm` to 16 clean Title Case entries.
- **`[M16]`** Upgraded Figures 1, 2, and 4 via Stage 3A `diagrams.tex`; verified every single figure (`fig:m14_*`) has an inline prose `Figure~\ref{...}`.
- **`[M17]`** Disambiguated `$U$` (upper-half min-heap) vs. `$D$` (distinct keys) throughout prose, code captions, Section 7, and Section 8; completed Glossary; added "When to Reach for a Heap vs. Alternatives" callout in Sec. 7; upgraded Sec. 9 Further Reading with `\url{https://...}` and tailored blurbs; preserved all 4 historical Version History rows untouched and appended one concise `2026-12-26` print-native row.

---

## 2. Newly Added Calculations, Traces & Exercises for Stage-4 Python Auditing

1. **Sec. 1.1:** Exact height $h = \lfloor \log_2 N \rfloor$ check on $N \in \{1, 7, 8, 10^6\}$.
2. **Sec. 1.2:** Odd $N = 7$ vs. even $N = 8$ internal-node boundary $\lfloor N/2 \rfloor - 1$.
3. **Sec. 2.2:**
   - 7-node Floyd min-heapify trace on `[18, 9, 14, 7, 12, 3, 5]` $\to$ `[3, 7, 5, 9, 12, 14, 18]` (4 swaps).
   - Finite shift-and-subtract $S_M = \sum_{h=1}^M h/2^h = 2 - (M+2)/2^M$ verified at $M = 3$ ($11/8$).
   - Exact height sum $\sum h(v) = \sum_{k \ge 1} \lfloor N / 2^k \rfloor = v_2(N!) = N - \operatorname{popcount}(N)$ checked on $N \in \{1, 3, 7, 8, 15\}$.
4. **Sec. 2.3:**
   - 5-element ascending Heapsort trace on `[4, 1, 7, 3, 5]` (max-heap `[7, 5, 4, 3, 1]` $\to$ `[5, 3, 4, 1 | 7]` $\to$ `[4, 3, 1 | 5, 7]` $\to$ `[3, 1 | 4, 5, 7]` $\to$ `[1 | 3, 4, 5, 7]`).
   - 3-element instability counterexample `[(2, a), (2, b), (1, c)]` $\to$ `[(1, c), (2, b), (2, a)]`.
5. **Sec. 4 Worked Examples:**
   - **Ex. 4.1:** Smallest Range across $L_0 = [4, 10, 15, 24]$, $L_1 = [0, 9, 12, 20]$, $L_2 = [5, 18, 22, 30]$ $\to$ `[20, 24]` (9 steps).
   - **Ex. 4.2:** $K = 5$ Smallest-Sum Pairs on $A = [1, 7, 11]$, $B = [2, 4, 6]$ via canonical-parent rule $\to$ `[(1,2), (1,4), (1,6), (7,2), (7,4)]`.
   - **Ex. 4.3:** `UpdatableMinHeap` trace on `upsert(10,5), upsert(20,5), upsert(30,2), upsert(10,1), cancel(30), pop(), pop()` $\to$ `(1, 10)` then `(5, 20)`.
   - **Ex. 4.4:** `min_refuel_stops(100, 10, [(10,60), (20,30), (30,30), (60,40)])` $\to$ `2` stops.
   - **Ex. 4.5:** `RunningMedian` trace on `[5, 5, 5, 1, 9, 5]` (all medians `5.0`) + safe `double` midpoint on $[-2\times 10^9, 2\times 10^9]$ (`0.0`) and $[2\times 10^9, 2\times 10^9]$ (`2e9`).
   - **Ex. 4.6:** `DualLazyMedian` trace on `[2, 6, 4, 8, 1, 0]`, $K = 3$ $\to$ `[4.0, 6.0, 4.0, 1.0]`.
6. **New/Updated Exercises:**
   - **Ex. 3(2):** Top-down `sift_down` on `[2, 3, 4, 5, 6, 7, 1]` $\to$ `[2, 3, 1, 5, 6, 7, 4]` (broken root `H[0]=2 > H[2]=1`).
   - **Ex. 5:** Canonical-parent 4-pop trace on $A = [1, 3, 8]$, $B = [2, 6, 11]$ $\to$ `(1,2)=3, (3,2)=5, (1,6)=7, (3,6)=9`.
   - **Ex. 10:** Signed 32-bit subtraction overflow counterexample `(-2000000000) - 2000000000 < INT32_MIN`.
   - **Ex. 11:** `UpdatableMinHeap` trace on `upsert(1,10), upsert(2,10), upsert(1,3), cancel(2), pop(), pop()` $\to$ `(3, 1)` then `std::nullopt`.
   - **Ex. 14:** Exact $d$-ary height $h = \lfloor \log_d((d - 1)N) \rfloor$ verified on $d = 4, N = 5 \implies 1$ and $d = 4, N = 6 \implies 2$; $d/\log_2 d$ comparison at $d = 2$ and $d = 4$.

---

## 3. Inventory of `\idxterm` Entries (16) & `m14_` Labels (17 Non-`sol:`)

- **`\idxterm` entries (16 — Title Case, singular, max 2-level, `makeindex`-safe):**
  1. `Priority Queue`
  2. `Binary Heap`
  3. `Complete Binary Tree`
  4. `d-ary Heap`
  5. `Binary Heap!Sift-Up and Sift-Down`
  6. `Floyd's Heapify`
  7. `Heapsort`
  8. `Top-K Pattern`
  9. `K-Way Merge`
  10. `Two-Heap Running Median`
  11. `Lazy Deletion Heap`
  12. `Lazy Deletion Heap!Versioned Cancellation`
  13. `Indexed Binary Heap`
  14. `Event-Driven Heap Simulation`
  15. `Regret Greedy`
  16. `Strict Weak Ordering`
- **Module-prefixed labels (17 non-`sol:` + 14 `sol:ex1..sol:ex14`):**
  - Figures (6): `fig:m14_heap_array_layout`, `fig:m14_sift_up_down`, `fig:m14_k_way_merge`, `fig:m14_two_heap_median`, `fig:m14_lazy_deletion`, `fig:m14_two_queue_sim`
  - Sections (11): `sec:m14_foundations`, `sec:m14_mechanics`, `sec:m14_floyd`, `sec:m14_heapsort`, `sec:m14_patterns`, `sec:m14_lazy`, `sec:m14_simulation`, `sec:m14_examples`, `sec:m14_cpp`, `sec:m14_recognition`, `sec:m14_summary`

---

## 4. Exact Rows to Append to Pending `00.problem_solving_guide` Sync Queue (Phase E5.2)

*(Not edited directly here; hand off to orchestrator for `.agents/plans/learning_materials_editorial_review.md` queue.)*

- **`m14` — Versioned Cancellation & Dynamic Priority Update (`UpdatableMinHeap` / Indexed Heap):** Add signal row for *"cancel job by ID / update job priority dynamically (duplicate priorities allowed)"* $\to$ ID-/Version-Stamped Lazy-Deletion Heap (`UpdatableMinHeap`, $O(\log M)$ update / $O(1)$ cancel) or Indexed Binary Heap (`pos[id]`, $O(\log N)$ strict $O(N)$ RAM), `\modlink{m14}{Module~14}`.
- **`m14` — Event-Driven Two-Queue Cooldown/Unlock & Regret Greedy:** Add signal rows for *"task scheduler with uniform cooldown $d$ / capital-gated project unlocks"* $\to$ Ready Max-Heap + Cooldown FIFO Queue / Threshold-Unlock Sweep, and *"minimum refuel stops / max courses before deadlines (undo worst past choice on deficit)"* $\to$ Regret Greedy Max-Heap ($O(N \log N)$), `\modlink{m14}{Module~14}` (cross-linked with `\modlink{m10}{Module~10}`).
- **`m14` — Disguised 2D $K$-Way Frontiers (Canonical-Parent & Smallest Range):** Expand existing $K$-way merge signal row to explicitly include *"K pairs with smallest sums from two sorted arrays (canonical-parent frontier)"* and *"smallest range covering K sorted lists ($K$-way min-heap + `cur_max`)"*, `\modlink{m14}{Module~14}`.
- **`m14` — Generalized Two-Heap $|L| = K$ Partition & Periodic $2K$ Compaction:** Expand running/sliding median signal row to include *"running $p$-th percentile / sliding-window sum of $K$ smallest elements"* (Two-Heap $|L| = K$ with `sum_lo`) and update compacted Dual Lazy-Deletion Sliding Window Median complexity to $O(N \log K)$ time / $O(K)$ space, `\modlink{m14}{Module~14}`.
