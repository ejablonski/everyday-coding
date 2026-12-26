# Stage-2 Consolidated Revision Brief — `m14` (`learning_materials/14.heaps_and_priority_queues.tex`)

- **Deliverable:** E4.2 (`m14`)
- **Baseline:** 36 pages, 10 numbered core sections (non-canonical), 4 TikZ figures, 6 C++23 listings, 14 exercises (8 inline + 6 Practice Sheet)
- **Stage 3A Scheduling:** `C++ Work Needed: YES` (`cpp-engineer`) | `Diagram Work Needed: YES` (`diagram-artist`)
- **Pre-Rewrite Python Audit:** 35/35 suites PASSED (see `.agents/scratch/m14/pre_python_audit.md`)

---

## 1. Clean-Slate Rewrite Scope (Rule 5 — Scrap Weak Prose Freely)

Per The Human's 10 `[CLEAN-SLATE REWRITE]` flags and The Visual & Skill Editor's `[BLOCKER]` #1 (10 numbered sections instead of canonical 9), **preserve the canonical LaTeX visual shell, `canonical_preamble.tex` styling, verified figures (rebuilt/upgraded in Stage 3A), and immutable historical Version History rows — and scrap & rewrite all weak legacy prose from a clean whiteboard** into the exact canonical **Front Matter + Sections 1–9 + 3 Back-Matter Sections** layout:

- **Front Matter:** Restore canonical `top=12pt, bottom=12pt` banner, crisp 4–5-line body-font curiosity-hook `overviewbox`, canonical `{\setlength{\parskip}{1pt}\small\tableofcontents}` (remove `\vspace{-6pt}`/`\addvspace` hacks), and breakable `prereqbox` (add `popcount` teaser, refine leaf-depth wording for non-perfect complete trees, add Strict Weak Ordering preview).
- **Section 1 — Foundations: Priority Queues and the Binary Heap** *(Clean-Slate)*:
  - `1.1` *The Emergency-Room Board: Completeness and Heap Order* (design progression from unsorted clipboard -> sorted board -> tournament-bracket heap; `$h = \lfloor \log_2 N \rfloor$` derivation via level-capacity sum `$2^h \le N < 2^{h+1}$`; transitivity proving `$H[0]$` is global extremum; "each of its existing children" + `std::multiset`).
  - `1.2` *Pointer-Free Flat Array Layout & CPU Cache-Line Intuition* (curiosity hook, level-doubling geometry, keep solid `$1$`-based-to-`$0$`-based derivation + odd `$N = 7$` check for `$\lfloor N/2 \rfloor - 1$`, upgraded `fig:m14_heap_array_layout`, and brief CPU cache-line / `$d$`-ary heap intuition aside bridging to Ex. 14).
- **Section 2 — Core Heap Mechanics: Sift, Linear-Time Heapify, and Heapsort** *(Clean-Slate)*:
  - `2.1` *Push (`sift_up`) and Pop (`sift_down`)* (let naive child-promotion break completeness first to earn "teleport last leaf to root", scoped `sift_down` loop invariant valid for both `pop()` and Floyd heapify, upgraded `fig:m14_sift_up_down`).
  - `2.2` *Floyd's Bottom-Up Heapify: Why Building a Heap Is `$O(N)$`* (paradox hook, tiny 7-node trace right here, leaf-stripping proof of `$n_h \le \lceil N/2^{h+1} \rceil$`, explicit `$S_M$` finite partial sum `$2S_M - S_M = 2 - (M+2)/2^M < 2$` with `$N \ge 1$`, 3-line proof of `$\sum h(v) = N - \operatorname{popcount}(N) = v_2(N!)$` linking `\modlink{m03}{Module~03}`, `$\le 2(N - \operatorname{popcount}(N))$` comparisons, keep strong `$N = 15$` table).
  - `2.3` *In-Place Heapsort ("Shrinking the Fence")* (NEW subsection: 5-element trace explaining max-heap $\to$ ascending vs. min-heap $\to$ descending, `$\Theta(N \log N)$` justification, and 3-element instability counterexample `[(2,a), (2,b), (1,c)]`).
- **Section 3 — Core Heap Patterns & Problem Modeling** *(Clean-Slate)*:
  - `3.1` *Top-$K$ Elements (The Inverted-Heap Trick & Offline Trade-Offs)* (solver's inner monologue watching max-heap evict the champion, VIP-room model, plain-English `std::ranges::nth_element` gloss, Auxiliary Space table consistency, 64-bit `$x^2 + y^2$` overflow warning).
  - `3.2` *$K$-Way Merge & Disguised 2D Frontiers* (physical desk-stacks hook, new `fig:m14_k_way_merge`, `$O(K + N \log K)$` general complexity vs. `$O(N \log K)$` when `$K \le N$`, full breakdown of Row-Sorted Matrix `$\min(M, K)$` seeding, `$K$` Pairs with Smallest Sums canonical-parent rule + `int64_t` overflow safety, and Smallest Range's `cur_max` + stop-when-any-list-empties invariant).
  - `3.3` *Two-Heap Running Median & Generalized `$|L| = K$` Partitions* (motivate two-stage sifter from messy branching, precondition `$n \ge 1$`, 2-case proof of order + size invariants, keep `fig:m14_two_heap_median` with inline `\ref`, fix 32-bit `b - a` midpoint overflow Watch-Out `[B5]`, add Generalized `$|L| = K$` + `sum_lo` callout for Sliding Window Sum of `$K$` Smallest / Running `$p$`-th Percentile).
  - `3.4` *Lazy Deletion, Periodic Compaction, ID-Stamped Updates & Indexed Heaps* (separate single-heap cancellation ledger from Dual Lazy-Deletion `slide(in, out)` 5-step `formulabox` `[B3]`, prove `in <= lower_.top()` invariance, single-transfer `rebalance()`, and shared `delayed` map safety; monotonic tombstone pileup + amortized `$2K$` Floyd compaction to `$O(N \log K)`/`$O(K)$`; upgraded `fig:m14_lazy_deletion` with inline `\ref`; dedicated **ID-/Version-Stamped Lazy Deletion** `version[id]`/`canceled[id]` fulfilling `00A`'s `"cancel jobs"` `[B4]` contrasted with **Indexed Binary Heap** `pos[id]` handle array for strict `$O(\log N)` `decrease-key`).
  - `3.5` *Event-Driven Simulation, Two-Queue Cooldown/Unlock & Regret Greedy* (NEW subsection with new `fig:m14_two_queue_sim`: Threshold-Unlock Two-Heap [locked min-heap $\to$ ready max-heap], Cooldown FIFO Queue + Max-Heap [task cooldowns / reorganize string], Earliest-Finish Resource Pool [meeting rooms], and Regret Greedy ["bank past choices in a max-heap and undo/claim when a constraint breaks" — Minimum Refueling Stops / Max Courses Before Deadlines], pointing to `\modlink{m10}{Module~10}` for greedy exchange proofs).
  - `3.6` *Choosing the Right Extremum Structure* (folded from old Sec. 4.3 with warm narrative contrast against `\modlink{m11}{Module~11}` Monotonic Deque and `\modlink{m15}{Module~15}` Balanced BST + aligned `$O(N \log N)` vs. `$O(N \log K)$` bounds).
- **Section 4 — Worked Examples** *(Clean-Slate — 6 disguised cold problems, zero raw-array filler)*:
  - Ex. 4.1: *Smallest Range Covering `$K$` Sorted Sensor Streams* (disguised `$K$`-way merge + `cur_max` + stop on exhaustion).
  - Ex. 4.2: *$K$ Pairs with Smallest Sums via Canonical-Parent Frontier* (avoiding duplicate 2D pushes & `int64_t` sum safety).
  - Ex. 4.3: *Live Priority Job Queue with Cancellation & Re-Prioritization* (ID-/version-stamped lazy deletion on duplicate priorities).
  - Ex. 4.4: *Minimum Refueling Stops (Regret Greedy)* (or paired with Capital-Gated Project Unlock — full blank-page inner monologue + step table).
  - Ex. 4.5: *Running Median Under Boundary Ties & Signed Extremes* (replacing filler Ex. 5.4 with duplicates `[5, 5, 5, 1, 9, 5]` + `$\pm 2\times 10^9$` safe-midpoint check).
  - Ex. 4.6: *Sliding Window Median with Cascading Tombstone Prune* (clean `booktabs` trace table matching Ex. 4.5).
- **Section 5 — C++23 Implementations** *(Folded old Sec. 4.1–4.2 + upgraded Sec. 6)*:
  - `5.1` *C++23 `std::priority_queue` Comparators, Strict Weak Ordering & Modern Idioms* (origin story from `sort_heap`, all 4 Strict Weak Ordering axioms + `NaN`/componentwise traps, clean table Row 3, capturing-lambda comparators, zero-copy move/`std::from_range` `$O(N)$` build).
  - `5.2` *Free-Function `std::ranges` Heap Algorithms & Projections* (contrasting `std::greater<>` type vs. `std::ranges::greater{}` object, ascending Heapsort + projections).
  - `5.3` *Standalone Verified C++23 Listings* (embed Stage 3A `sec5_code.tex` verbatim with warm conceptual bridges before every listing, tracing `i = n/2; i-- > 0;` on `$N = 8$` and `$N \le 1$`).
- **Section 6 — Problem Pattern Recognition** (3-step checklist + disguised symptom table covering all new patterns).
- **Section 7 — Summary and Complexity Reference** (expanded table with justified/expected bounds + compact "When to Reach for a Heap vs. Alternatives" `calloutbox`).
- **Section 8 — Glossary** (complete Core Concepts + Mathematical Symbols; resolve `$U$` vs. `$D$` collision; full 4-axiom Strict Weak Ordering gloss).
- **Section 9 — Further Reading** (`\url{https://...}` + tailored curiosity annotations).
- **Back Matter:** Practice Sheet (6 cold drills balanced 3+3 across 2 airy pages, zero spoiled prompts) + Solutions (`\label{sol:exN}` + `\trapnote`) + Version History (append one concise `2026-12-26` print-native row; keep all 4 historical rows intact).

---

## 2. Numbered Issue Registry (Deduplicated Across All 5 Reviewers)

### Blockers (`[B1]`–`[B8]`)
- **`[B1]` Canonical 9-Section Layout** (`Visual B1`): Eliminate standalone Section 4 (`C++23 Priority Queues and Comparators`); fold 4.1–4.2 into Section 5 and 4.3 into Section 3.6 so Worked Examples = Sec. 4, C++23 = Sec. 5, Pattern Recognition = Sec. 6, Summary = Sec. 7, Glossary = Sec. 8, Further Reading = Sec. 9.
- **`[B2]` Clean-Slate Rewrite of Mechanical Box-Cadence & Filler Worked Examples** (`Human B1, B2` + `Naive M6`): Break the 7-subsection flashcard template in Secs. 1–3; replace raw-array Worked Examples with 6 disguised cold problems featuring solver inner monologues.
- **`[B3]` `DualLazyMedian::slide` Prose-to-Code Parity & Correctness Proof** (`Naive B1` + `Human M8` + `Scholar E1`): Explicitly state and prove the 5-step value-routed `slide(in, out)` recipe (`in <= lower_.top()` invariance, `out` heap classification, shared `delayed` map safety across heaps, single-transfer `rebalance()`).
- **`[B4]` Fulfill `00A` `"cancel jobs"` Promise via Versioned/ID-Stamped Lazy Deletion** (`Programmer B1` + `Human E4` + `Scholar E2`): Teach ID-/version-stamped lazy deletion (`version[id]` / `canceled[id]` + push-new-version stale-entry skipping) with standalone `UpdatableMinHeap` C++23 listing and compare with Indexed Binary Heap (`pos[id]`).
- **`[B5]` 32-Bit Signed `b - a` Midpoint Overflow Hazard** (`Scholar B1`): Fix midpoint overflow Watch-Out: require casting to `double` or `std::int64_t` *before* subtracting/adding (never suggest uncast 32-bit `a + (b - a) / 2.0` on opposite-sign extremes `$\pm 2\times 10^9$`).
- **`[B6]` False `$d = \max(2, E/V)$` Claim for Lazy-`push` Dijkstra** (`Scholar B2`): Fix Ex. 14(2) solution to separate indexed `decrease-key` Dijkstra (`$O(E)$` sift-ups, `$O(V)$` pops $\implies d = \max(2, \lfloor E/V \rfloor)$) from lazy-`push` Dijkstra (`$O(E)$` pops too, where `$d = 4$` matches binary's `$d/\log_2 d = 2$` while halving height and improving cache locality).
- **`[B7]` Figure 2 Panel A `swap 1` Border Collision** (`Visual B2`): Fix TikZ layout in `fig:m14_sift_up_down` so `swap 1` sits cleanly inside Panel A's left border.
- **`[B8]` Module-Prefixed Non-`sol:` Labels** (`Visual B3`): Prefix all existing and new labels with `m14_` (`fig:m14_*`, `sec:m14_*`, `tab:m14_*`).

### Majors (`[M1]`–`[M17]`)
- **`[M1]` Sec. 1 Rewrite, `$h = \lfloor \log_2 N \rfloor$` & Odd-`$N$` Algebra, Cache-Line/`$d$`-ary Aside** (`Human M1, M2, E6` + `Naive M8` + `Scholar E4, Min1, Min2`).
- **`[M2]` Sec. 2.1 Rewrite & Scoped `sift_down` Loop Invariant** (`Human M3` + `Naive M7` + `Scholar M1`): Scope invariant to subtree rooted at initial call index `$s$` (valid for both `pop()` and Floyd heapify).
- **`[M3]` Sec. 2.2 Rewrite & Complete Floyd Proofs** (`Human M4, Min4` + `Naive M1, M2, M3` + `Scholar M3, E3`): Add `$N \ge 1$`, 2-line leaf-stripping proof of `$n_h \le \lceil N/2^{h+1} \rceil$`, explicit finite `$S_M$` shift-and-subtract `$2S_M - S_M = 2 - (M+2)/2^M < 2$`, and 3-line proof of `$\sum h(v) = N - \operatorname{popcount}(N) = v_2(N!)$` referencing `\modlink{m03}{Module~03}`.
- **`[M4]` Sec. 2.3 In-Place Heapsort, `$\Theta(N \log N)$` Justification & Instability Counterexample** (`Human E1` + `Naive M4` + `Scholar M8` + `Programmer M6`): 5-element trace + `[(2,a),(2,b),(1,c)]` instability counterexample.
- **`[M5]` Sec. 3.1 Top-$K$ Rewrite, Auxiliary Space Table Parity, `nth_element` Gloss & 64-Bit `$x^2 + y^2$` Overflow** (`Human M5` + `Naive E1` + `Scholar M6, Min4` + `Programmer M3`).
- **`[M6]` Sec. 3.2 `$K$`-Way Merge Rewrite, `$O(K + N \log K)$` Complexity, Disguised 2D Frontiers & `fig:m14_k_way_merge`** (`Human M6` + `Programmer M4` + `Scholar M5` + `Naive E4` + `Visual E1`).
- **`[M7]` Sec. 3.3 Two-Heap Median Rewrite, `$n \ge 1$`, 2-Case Invariant Proof & Generalized `$|L| = K$` Callout** (`Human M7` + `Naive M5` + `Scholar M4` + `Programmer E2`).
- **`[M8]` Sec. 3.4 Lazy Deletion Rewrite, `$2K$` Periodic Compaction & Indexed Heap Contrast** (`Human M8, E5` + `Naive M9, Min2` + `Programmer E3` + `Scholar E1, E2, Min3`).
- **`[M9]` Sec. 3.5 Event-Driven Simulation, Two-Queue Cooldown/Unlock & Regret Greedy + `fig:m14_two_queue_sim`** (`Human E2, E3` + `Programmer E1`).
- **`[M10]` Sec. 3.6 Extremum Structure Selection Narrative & Consistent Lazy-Window Bounds** (`Human M10` + `Scholar Min3`).
- **`[M11]` Sec. 5.1–5.2 C++23 Comparators, All 4 Strict Weak Ordering Axioms, Capturing Lambdas, Zero-Copy `$O(N)$` Build, `std::greater<>` vs. `std::ranges::greater{}`, Clean Table Row 3** (`Human M9` + `Scholar M2` + `Programmer M6, M7` + `Naive E2` + `Visual M5`).
- **`[M12]` Sec. 5.3 C++23 Code Safety, Parity & Bridges** (`Programmer M1, M2, Min1, Min2` + `Human M11` + `Naive M9, E3`).
- **`[M13]` Exercise & Practice Sheet Overhaul** (`Programmer M5, M8, Min3` + `Human M12` + `Scholar M7, Min5` + `Naive Min3, Min5` + `Visual E3`): Replace spoiled Ex. 3(2); upgrade Ex. 5 (`$K$` smallest-sum pairs), Ex. 8(2) (Map + `std::set`), Ex. 10 (multi-field tie-breaker / subtraction overflow + `<=`), Ex. 11 (unguided Mod. 14 twist: Smallest Range or ID cancel/update), Ex. 13(3) (disguised cooldown/priority update instead of duplicate deque), Ex. 14 (exact `$h = \lfloor \log_d((d-1)N) \rfloor$` with `$d \ge 2, N \ge 1$` + fixed Dijkstra analysis); balance Practice Sheet 3+3 across 2 pages.
- **`[M14]` Front Matter, Preamble Parity (`canonical_preamble.tex`) & Layout Guards (`\Needspace`, Anti-Box-Stacking)** (`Visual M1, M4, M7, M9, Min1, Min5` + `Human Min1, Min2, Min3`).
- **`[M15]` `\modlink` Wiring & `\idxterm` Expansion (`15–17` Entries)** (`Visual M2, M3` + `Programmer Min4`).
- **`[M16]` Figure 1 (`i=0` Clearance), Figure 4 (`$1 \to 0$`), and Inline Figure Cross-References** (`Visual M8, Min2, Min4`).
- **`[M17]` Glossary Completeness, `$U$` $\to$ `$D$` Symbol Disambiguation, Summary Callout & Further Reading `\url{...}`** (`Visual M6, E2, Min3` + `Naive Min1, Min4` + `Human Min5`).

---

## 3. Stage 3A — C++23 Worklist (`cpp-engineer`) — `C++ Work Needed: YES`

Author clean, standalone, `#include`-complete C++23 `lstlisting` blocks in `.agents/scratch/m14/stage3/sec5_code.tex` (and compile + run live ASan/UBSan + randomized stress tests in `/tmp/m14_cpp_test`, then delete `/tmp/m14_cpp_test`), targeting zero warnings under `g++ -std=c++23 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion` and max line width $\le 85$ chars so zero lines wrap awkwardly in PDF:

1. **Listing 1 — `MinHeap<T>` with `$O(N)$` Floyd Heapify (`[M12]`):**
   - Fix `pop()` self-move-assignment bug when `data_.size() == 1` (`if (data_.size() > 1) { data_.front() = std::move(data_.back()); data_.pop_back(); sift_down(0); } else { data_.pop_back(); }`).
   - Keep reverse unsigned-safe loop `for (std::size_t i = data_.size() / 2; i-- > 0;)` and `[[nodiscard]] std::optional<T>` for `top()`/`pop()`.
   - Unit test with a custom move-only / self-move-detecting type `T`, `$N = 0, 1, 2, 15, 1000$`, and randomized stress vs. `std::priority_queue`.
2. **Listing 2 — `top_k_frequent` (Inverted Size-`$K$` Min-Heap, `[M5, M12]`):**
   - Use `std::unordered_map<int, std::size_t>` and `std::pair<std::size_t, int>` (no 32-bit frequency overflow); rename distinct count `$U \to D$` in caption (`$O(N + D \log K)$` expected time, `$O(D)$` space).
   - Edge tests: `k == 0`, empty input, `k > D`, all equal, ties.
3. **Listing 3 — `$K$`-Way Merge (`k_way_merge`) + Canonical-Parent `$K$` Smallest-Sum Pairs (`k_smallest_pairs`) (`[M6, M12]`):**
   - In `k_way_merge`, collect initial heads into a reserved `std::vector<StreamNode>` and move-construct `frontier(MinByValue{}, std::move(init))` in `$O(K)$` Floyd time (`$O(K + N \log K)$` total).
   - In `k_smallest_pairs(std::span<const int> a, std::span<const int> b, std::size_t k)`, compute sums in `std::int64_t` (avoiding 32-bit overflow!), seed only `(0, 0)` (or use canonical-parent rule: push `(r+1, 0)` only when `c == 0`, always push `(r, c+1)` — zero duplicate pushes, zero visited set!).
   - Fuzz both against brute-force oracles including empty lists, `k == 0`, `k > |a|*|b|`, and `INT32_MIN`/`INT32_MAX` extremes.
4. **Listing 4 — `RunningMedian` (Balanced Two-Heap, `[B5, M7]`):**
   - 3-step `add(std::int64_t x)` + `[[nodiscard]] std::optional<double> median() const noexcept` casting to `double` *before* `a + (b - a) / 2.0`.
   - Test empty, `$n = 1$`, duplicates `[5, 5, 5, 1, 9, 5]`, and `$\pm 2\times 10^9$` / `INT64_MIN`+`INT64_MAX` extremes.
5. **Listing 5 — `DualLazyMedian` & `sliding_window_median` (Value-Count Lazy Deletion + Periodic `$2K$` Compaction, `[B3, M8, M12]`):**
   - Replace UB-prone `median(bool odd_k)` with `[[nodiscard]] std::optional<double> median() const noexcept` using `live_lo_`/`live_hi_`.
   - Widen `delayed_` map values from `int` to `std::size_t`; remove the redundant post-`rebalance()` `prune()` calls in `slide()`.
   - Add clean periodic tombstone compaction (`compact_if_needed()` triggering when `lower_.size() + upper_.size() > 2 * (live_lo_ + live_hi_) + 64`, extracting live elements, clearing `delayed_`, and rebuilding in `$O(K)$` via Floyd heapify so space stays `$O(K)$` and time `$O(N \log K)$`!).
   - Fuzz `>= 20,000` random cases (including monotonic streams that trigger compaction, heavy duplicates, `$K = 1$`, even/odd `$K$`, `$K = N$`, negative extremes).
6. **Listing 6 — `UpdatableMinHeap` (ID-/Version-Stamped Lazy Deletion & Priority Update, `[B4, M8]`):**
   - Supports `upsert(int id, std::int64_t priority)` (insert or update priority in `$O(\log N)$`), `cancel(int id)` (`$O(1)$`), `top()` / `pop()` returning `std::optional<std::pair<std::int64_t, int>>` (priority, id), and `live_size()`.
   - Uses `version_[id]` + `active_[id]` (or `std::unordered_map<int, std::pair<std::uint64_t, bool>>`) so duplicate priorities across distinct job IDs and repeated priority increases/decreases/cancellations are 100% exact.
   - Fuzz `>= 20,000` random `upsert`/`cancel`/`pop` sequences with duplicate priorities against an `std::map` oracle.
7. **Listing 7 — Event-Driven Heap Simulation: Regret Greedy (`min_refuel_stops`) & Cooldown Scheduler (`min_intervals_with_cooldown`) (`[M9]`):**
   - `min_refuel_stops(std::int64_t target, std::int64_t start_fuel, std::span<const Station> stations)` returning `std::optional<std::size_t>` (max-heap of passed fuel stations, undoing/claiming largest past station whenever fuel runs dry).
   - `min_intervals_with_cooldown(std::span<const int> tasks, std::size_t cooldown)` using max-heap of remaining frequencies + FIFO `std::queue<std::pair<std::size_t, std::size_t>>` `(ready_tick, rem_count)`.
   - Fuzz both against reference/greedy/DP oracles including edge cases (`cooldown == 0`, `start_fuel >= target`, unreachable target, empty tasks).
8. **Listing 8 — C++23 `std::ranges` Free-Function Heaps, Ascending Heapsort, Projections & Capturing-Lambda Comparators (`[M11]`):**
   - Demonstrate (a) ascending in-place Heapsort via `std::ranges::make_heap` + `std::ranges::sort_heap` (default max-heap), (b) C++23 projection `&Job::cost` with `std::ranges::greater{}` for min-heap push/pop, (c) zero-copy `$O(N)$` `std::priority_queue` move-construction `pq(std::less<>{}, std::move(v))`, and (d) capturing-lambda comparator ordering node IDs by external `dist` vector (`decltype(cmp)`).

---

## 4. Stage 3A — Diagram Worklist (`diagram-artist`) — `Diagram Work Needed: YES`

Author and 150-DPI visually verify **5 TikZ figures** (3 upgraded existing + 2 brand-new) in `.agents/scratch/m14/stage3/diagrams.tex` (and write `.agents/scratch/m14/stage3/diagram_report.md`, compiling/rendering in `/tmp/m14_diag` and deleting `/tmp/m14_diag` after):
- *Note:* Existing `fig:two_heap_median` passed Visual Editor's PNG inspection with 0 collisions and will be retained verbatim by `prose-writer` with its label updated to `fig:m14_two_heap_median` and an inline prose reference added (giving **6 total figures** in the finished chapter).

1. **`fig:m14_heap_array_layout` (Upgrade of Fig. 1 — `[B8, M16]`):**
   - Fix `i=0` index label crowding the `Logical Complete Min-Heap Tree` title banner (raise banner to `y = 6.32` or move `i=0` to `left=2pt of n0` matching `i=1, i=3, i=7`). Keep exact array `[3, 7, 5, 12, 9, 8, 15, 14]`, arcs `2(1)+1=3` / `2(1)+2=4`, and internal/leaf braces cleanly separated.
2. **`fig:m14_sift_up_down` (Upgrade of Fig. 2 — `[B7, B8]`):**
   - Fix Panel A `swap 1` label clipping across the left outer frame (`x = 0.0`): shift Panel A's tree nodes right by $\approx 0.45\text{ cm}$ (adjust panel split/widths within `0..15.6cm`) and tighten arrow bend (`bend left=18`) so `swap 1`, `swap 2`, and `stop: 4 >= 3` all sit comfortably inside Panel A with clear margins. Keep Panel B spotless.
3. **`fig:m14_k_way_merge` (NEW — `[M6]`):**
   - Page-wide TikZ diagram for Section 3.2 showing $K = 3$ sorted stream arrays ($L_0 = [1, 7, 10]$, $L_1 = [2, 5, 11]$, $L_2 = [3, 6, 8]$) on the left with highlighted active frontier heads (`7`, `2`, `3` right after popping `1` from $L_0$), arrows feeding the 3-node frontier Min-Heap in the center (`(2, L1, 0)` at root, children `(3, L2, 0)` and `(7, L0, 1)`), and the growing merged output strip `[1, ...]` on the right. Canonical palette only (`primaryblue`, `accentteal`, `codegreen`, `codebg`, `codeframe`).
4. **`fig:m14_lazy_deletion` (Upgrade of Fig. 4 — `[B8, M16]`):**
   - Replace raw ASCII `1 -> 0 (pop)` with clean math `$1 \to 0$ (pop)` in the `delayed` Count Ledger; keep all spacing, buried tombstone callouts, and three rules crisp.
5. **`fig:m14_two_queue_sim` (NEW — `[M9]`):**
   - Page-wide 2-panel (or unified pipeline) TikZ diagram for Section 3.5 illustrating the **Two-Queue Priority Simulation** architecture:
     - *Panel A (Cooldown Scheduler):* Ready Max-Heap (highest remaining count at root) $\to$ CPU Execution Slot (`tick t`) $\to$ Cooldown FIFO Queue (`(ready_tick = t + d + 1, rem - 1)`) $\to$ re-entry arrow back into Ready Max-Heap once `tick >= ready_tick`.
     - *Panel B (Threshold-Unlock / Regret Pool):* Locked items sorted by arrival/threshold (left) $\to$ unlock gate (`resource >= threshold`) $\to$ Active Max-Heap of unlocked rewards (right), showing the clean monotonic sweep + dynamic max extraction.

---

## 5. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

1. **Sync Preamble Verbatim** with `.agents/skills/learning-materials/references/canonical_preamble.tex` (`[M14]`): load `hyperref` last, add `\providecommand{\modlink}[2]{#2}` and `\whybeat`, sync `\subsectionbreak` (`11\baselineskip`), `notationbox` (`\Needspace*{7\baselineskip}`), `\titlespacing*`, and `\lstset` C++23 keywords (`consteval`, `nullopt`, `ssize`, `numeric_limits`).
2. **Apply Clean-Slate Rewrite across Front Matter + Sections 1–9 + Back Matter** (`[B1]`–`[B8]`, `[M1]`–`[M17]`):
   - Airy 4–5 rendered PDF line (~60–80 word) paragraphs; warm human whiteboard voice; zero box-stacking fatigue (always weave 2–3 sentences of narrative bridge between framed cards); zero interactivity wording; strictly platform-agnostic.
   - Embed all `8` standalone C++23 listings from `.agents/scratch/m14/stage3/sec5_code.tex` and all `5` figures from `.agents/scratch/m14/stage3/diagrams.tex` **verbatim** (plus retain existing `fig:m14_two_heap_median` with renamed label and inline prose `\ref`).
   - Verify 100% Prose-to-Code Parity between Sections 2–4 and Section 5 (especially `DualLazyMedian::slide`, `UpdatableMinHeap`, `k_smallest_pairs`, `min_refuel_stops`, `min_intervals_with_cooldown`, and ascending `std::ranges::sort_heap`).
   - Rename distinct-value count `$U \to D$` everywhere so `$U$` strictly means the upper-half min-heap.
   - Add `\modlink{m03}{Module~03}`, `\modlink{m04}{Module~04}`, `\modlink{m07}{Module~07}`, `\modlink{m10}{Module~10}`, `\modlink{m11}{Module~11}`, `\modlink{m12}{Module~12}`, `\modlink{m15}{Module~15}` on every cross-module citation.
   - Expand `\idxterm{...}` to **15–17 Title Case, singular, max 2-level, `makeindex`-safe entries** (clean `Floyd's Heapify@Floyd's Heapify ($O(N)$)` $\to$ `\idxterm{Floyd's Heapify}`; cover `Priority Queue`, `Binary Heap`, `Binary Heap!Sift-Up and Sift-Down`, `Complete Binary Tree`, `Heapsort`, `Top-K Pattern`, `K-Way Merge`, `Two-Heap Running Median`, `Lazy Deletion Heap`, `Lazy Deletion Heap!Versioned Cancellation`, `Indexed Binary Heap`, `Regret Greedy`, `Event-Driven Heap Simulation`, `Strict Weak Ordering`, `d-ary Heap`).
   - Refresh the **14-drill suite** (8 inline + 6 Practice Sheet balanced 3+3 across 2 pages, covering all 6 modes: `Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`; zero spoiled prompts; every solution with `\label{sol:exN}` + 1-line `\trapnote{...}`).
   - Append **one** concise print-native `2026-12-26` row to **Version History** (leave all 4 historical rows untouched).
   - Emit exact `00.problem_solving_guide.tex` Sync Queue rows in `.agents/scratch/m14/stage3/writer_handoff.md` (covering Versioned Cancellation/Decrease-Key, Cooldown/Unlock/Regret Heap Simulation, 2D `$K$`-Way Frontiers, and Generalized `$|L| = K$` Two-Heap Partition).
