# Revision Brief — Module 06: Dynamic Programming (`m06`, Deliverable E2.5)

**Target File:** `learning_materials/06.dynamic_programming.tex` (Baseline: 44 pages)  
**Stage 3A Specialists Required:**
- **C++ Work Needed:** `YES` (`cpp-engineer`)
- **Diagram Work Needed:** `YES` (`diagram-artist`)

---

## 1. Clean-Slate Rewrite Scope (Charter Rule 5)

Preserve the canonical visual shell (`canonical_preamble.tex`, color palette, `tcolorbox` hierarchy, top-level Front Matter + Sections 1–9 + 3 Back-Matter Sections, good existing figures `fig:m06_dp_1d_tape` / `fig:m06_dp_2d_grid` / `fig:m06_dp_edit_distance`, and immutable historical Version History rows). **Scrap and write fresh from a clean whiteboard** all of the following dry/weak legacy sections:

1. **Section 1 (1.1–1.3 Foundations):** Replace dry Fib arithmetic & front-loaded definition/vocabulary dump with Bellman's 1950s naming story, the "$1+1+1+1+1$, add $+1$" memory hook, a small Fib call tree, a concrete 4-node longest-simple-path counterexample where Optimal Substructure breaks, Strong-Induction-on-DAG correctness & $O(|V| + |E|)$ complexity formula, organic derivation of the 5 DP ingredients, and a **"Fixing a Broken State" (State Augmentation)** mini-arc (Max Product Subarray).
2. **Section 2.1 (Top-Down vs. Bottom-Up):** Expand from 15 lines into a full subsection tracing both on a tiny DAG, resolving the reachable-vs-all-states contradiction, and providing a concrete 3-step top-down-to-bottom-up conversion recipe.
3. **Section 2.2 (5-Step Recipe & House Robber):** Narrate the blank-page inner monologue (greedy & alternating failing on `[2, 1, 1, 2]`) to earn the recurrence before optimizing to rolling variables.
4. **Section 2.3 (Franken-Subsection Split):** Split completely into two full dedicated subsections: **(a) Coin Change** (greedy failing on `{1, 3, 4}` for `6`, explicit counting `formulabox`, loop-order combinations vs. permutations, and why `min` is loop-order invariant) and **(b) Longest Increasing Subsequence (LIS)** ("best in `0..i`" fails $\to$ "ending at `i`" $\to$ $O(N^2)$ $\to$ **$O(N \log N)$ Patience Sorting (`tails`) + reconstruction + 2D dominance sort**).
5. **Section 2.9 (Space Optimization / Rolling Arrays):** Rewrite from 13 lines into a visual whiteboard guide teaching the universal dependency-arrow test (supported by new `fig:m06_rolling_stencil` diagram) + explicit shorter-axis explanation for $O(\min(M, N))$.
6. **Section 2.11 (Grab-Bag Split):** Split into dedicated **Solution Reconstruction** (table walk-back vs. `parent` pointers with trace), **DP vs. Greedy Showdown** (real counterexample comparison), and a crisp **Counting Modulo $M$** consumer recap (`\modlink{m02}{Module~02}`).
7. **Section 3 (Key Algorithmic Patterns):** Expand from half a page into a substantive modeling guide ("Ends At" vs. "Prefix Best", State Augmentation, Push vs. Pull DP, Constraint-to-DAG translation).
8. **Section 4 (Worked Examples):** Replace duplicated inputs (Ex 4.1, 4.2, and Ex 4.9 Part B which spoiled Exercise 2) with fresh, high-value scenarios; split glued Part A/B examples; open every example with a short "blank-page thinking" monologue.

---

## 2. Numbered Issue & Expansion Registry

### Blockers (`[B1]`–`[B5]`)
- **[B1] Break Formulaic Cadence & Box Fatigue:** Eliminate mechanical `\painbeat -> \ahabeat -> \examplebeat -> formulabox` repetition across Sections 1–2; vary openings with stories, greedy-failure puzzles, and conversational whiteboard pauses.
- **[B2] Fulfill All Untaught Phantom Patterns & `00A` Promises:** Teach, trace, and code every promised pattern:
  - **[B2a]** $O(N \log N)$ Patience-Sorting LIS (`tails` + `std::lower_bound`, `std::upper_bound` note for non-decreasing, `tails_idx`/`parent` reconstruction, 2D dominance sort trick).
  - **[B2b]** State-Machine DP (stock trading with cooldown/fee & 3-color house painting; 3-state diagram + $O(1)$-space code).
  - **[B2c]** Prefix-Partition DP (`dp[i][k]`: splitting a sequence into $k$ contiguous blocks; "where did the last block begin?").
  - **[B2d]** $O(3^N)$ Submask Enumeration DP (`for (sub = mask; sub > 0; sub = (sub - 1) & mask)` + 3-state-per-bit proof).
  - **[B2e]** $O(N \log N)$ Weighted Interval Scheduling DP (sort by finish time $f_i$ + `std::upper_bound` predecessor, contrasted against $O(N^3)$ contiguous-merge Interval DP).
  - **[B2f]** Post-Order Tree DP (`dp[u][0/1]` max-weight independent set on a tree, cross-referencing `\modlink{m15}{Module~15}` and `\modlink{m07}{Module~07}` for tree DFS—respecting Home vs. Consumer boundary).
  - **[B2g]** Grid Paths with Obstacles (`dp[i][j] = 0` / `INF` recurrence in Section 2.4).
- **[B3] Coin Change Counting Formula & Loop Body:** Add explicit `formulabox` (`dp[a] += dp[a - c]`, `dp[0] = 1`) in Section 2 and include the one-line loop body in both panels of Figure 2 (`fig:m06_dp_coin_loop_order`).
- **[B4] Distinguish Open Hamiltonian Path vs. Closed TSP Tour:** Align Section 2.10, Worked Example, Section 5 (`shortest_tsp_tour`), and Exercise 14 so closed TSP (`+ dist[last][0]`, cost `45` on the 3-node example) is cleanly distinguished from open Hamiltonian path from `0` (`30`) and unconstrained open path (`25`).
- **[B5] Eliminate Signed 32-bit `int` Overflow UB Across Section 5:** Standardize all cost/value/sum DP accumulators and return types on `std::int64_t` with `INF = std::numeric_limits<std::int64_t>::max() / 4`, explicit `static_cast<std::int64_t>` before `matrix_chain` multiplications, `dist[last][nxt] >= INF` guard, and `n > 20` guard in Bitmask DP.

### Majors (`[M1]`–`[M14]`)
- **[M1] Math Preconditions & Base Cases in Formula Boxes:** Explicitly state $A[i] \ge 0$ + base cases `dp[0]`, `dp[1]` ($i \ge 2$) for House Robber; $c \in \mathbb{Z}_{>0}$ (distinct for counting) + $\min \emptyset = +\infty$ for Coin Change; row-0/col-0 base cases + $M, N \ge 1$ for 2D Grid; `dp[0] = A[0]`, $i \ge 1, n \ge 1$ for Kadane's; $w_i \in \mathbb{Z}_{\ge 0}, W \in \mathbb{Z}_{\ge 0}$ for 0/1 Knapsack and $x_i \in \mathbb{Z}_{\ge 0}$ for Subset-Sum; $n \ge 1$ for `2n - 1` Fib memo calls + $\Theta(\varphi^n)$ bound; $n = 0 \implies 0$ in Circular House Robber.
- **[M2] Top-Down vs. Bottom-Up Complexity Precision:** Clarify both compute each *evaluated* state once ($O(|V| + |E|)$ worst case), while memoization visits only reachable states from the goal.
- **[M3] Grid DP Warmth, Rolling 1D Trace & Obstacles:** Hook with toll-road/delivery puzzle, add obstacle recurrence, add 2-row step-by-step rolling 1D trace + $O(\min(M, N))$ shorter-axis explanation, and explicitly reference `Figure~\ref{fig:m06_dp_2d_grid}`.
- **[M4] Contiguous Subarrays Warmth:** Anchor Kadane's with "dropping negative baggage at the curb vs. extending a winning streak" and connect to State Augmentation (Max Product Subarray).
- **[M5] Separate LCS & Edit Distance:** Add real-world hooks (`git diff`, DNA alignment, spell-checkers), separate arcs for LCS and Edit Distance, and explicitly flag the 1-indexed DP `dp[i][j]` vs. 0-indexed string `S1[i - 1]` shift.
- **[M6] Knapsack Upgrades:** Hook with greedy value/weight ratio failing (`W=10`, `(6,30), (5,22), (5,22)`); give Subset-Sum / Equal Partition a real mini-arc; add standalone Unbounded Knapsack trace; add **Exact-Capacity (`-INF` init)** and **Bounded Knapsack (binary splitting)**; guard `w >= w_i` in Figure 5.
- **[M7] Interval DP Upgrades:** Hook with 3-matrix cost explosion; teach **"Two Flavors of Interval DP"** (split-at-`k` $O(N^3)$ with derived $\sum_{\ell=2}^N (N-\ell+1)(\ell-1) = \binom{N+1}{3}$ vs. outer-endpoint peeling $O(N^2)$ for Palindromes including `len == 2`); add diagonal-wave diagram `fig:m06_interval_diag`.
- **[M8] Bitmask DP & Pull vs. Push:** Add "row of $N$ light switches on a wall" mental model; explicitly name and contrast **Pull DP vs. Push DP** (replace `...` placeholder); keep `\modlink{m12}{Module~12}` boundary.
- **[M9] Section 5 C++23 Fixes & Parity:** Rename section to `C++23 Implementations`; fix `knapsack_01` to accept `wt == 0` (`wt < 0`); fix `min_path_memo` `-1` sentinel bug using `std::optional<std::int64_t>` (or explicit `grid >= 0` + warning); add `MOD = 1'000'000'007` in `count_coin_ways`; return `std::optional<std::vector<int>>` in `get_min_coins`; simplify `shortest_tsp_tour` (remove redundant `popcount`, show closed TSP); note rectangular grid precondition; gloss C++23 deducing-`this` (`this auto& self`); add 1-sentence "watch this line" mentor notes.
- **[M10] Section 6 & 7 Triage, Table & Precision Upgrades:** Add a 2-problem "Cold-Start Whiteboard Triage" walkthrough before the table; convert 19+ row Keyword table to `xltabular` with `\endhead` + `\Needspace*{8\baselineskip}`; fix `j blocks` vs `dp[i][k]` mismatch; replace "BS" with "Binary Search"; tighten pseudo-polynomial ("numeric value, exponential in bit length $\log_2 W$") and $O(1)$ rolling space ("constant $k = O(1)$") wording.
- **[M11] Exercise & Practice Sheet Upgrades:** Replace Ex 2 (`{1,3,4}, 6` duplicate) with a fresh instance (`{1,5,6}, 10`); upgrade Ex 4 from `"cat"->"cut"` to `"cat"->"cute"` to test insert/delete; add disguised cold-start Triage drills; fix Ex 13 Part 1 (ask about omitting `target < 0` unsigned underflow); fix Ex 14 reachable-transition factor ($4\times$–$8\times$, not halved).
- **[M12] Label Prefixing, `\modlink` & `\idxterm` Hygiene:** Prefix all figure labels with `fig:m06_*` (and update all `\ref`); add `\providecommand{\modlink}[2]{#2}` and convert all plain `Module XX` mentions to `\modlink{mXX}{Module~XX}`; expand `\idxterm` anchors from 8 to 15–18 Title Case singular `makeindex`-safe entries.
- **[M13] Complete Glossary, Preamble Sync & Version History:** Add missing Glossary terms (`Interval DP`, `Kadane's Algorithm`, `Subset-Sum`, `Hamiltonian Path`, `State-Machine DP`, `Matrix Chain Multiplication`, `Prefix-Partition DP`, `Tree DP`) and symbols ($\emptyset$, $\binom{n}{k}$, $[L, R]$, $w_i, v_i$, $S_1[0 \dots i-1]$); sync preamble with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` in `notationbox`, `\whybeat`, `hyperref` after `tikz`); guard `example` starts with `\Needspace*{9\baselineskip}`; remove verbatim duplicate `2026-11-29` Version History row and append one clean `2026-12-17` row.
- **[M14] Front Matter Polish:** Warm up `overviewbox` and tighten `prereqbox` with `\modlink` macros; gloss "canonical sorted multisets" (unordered bags / integer partitions vs. ordered compositions) and $\binom{M+N-2}{M-1}$.

---

## 3. Stage 3A — C++23 Worklist (`cpp-engineer`)

Write all standalone, `#include`-complete, `g++ -std=c++23 -Wall -Wextra -Werror` unit-tested listings to `.agents/scratch/m06/stage3/sec5_code.tex` and test results to `.agents/scratch/m06/stage3/cpp_test_report.md`:

1. **`fib_tabulated`** (`std::int64_t`, handles `n <= 1`, documents `n <= 92` 64-bit bound).
2. **`house_robber`** (`std::int64_t`, $O(1)$ space, `A[i] >= 0` precondition, handles empty & 1-element inputs).
3. **`min_path_sum_2d` & `min_path_sum_1d`** (`std::int64_t`, rectangular grid precondition noted, handles empty grid; 1D rolling row).
4. **`min_path_memo`** (C++23 deducing-`this` `this auto& self`, uses `std::optional<std::int64_t>` memo table so negative weights never trigger `-1` sentinel TLE!).
5. **`max_subarray_sum` (Kadane's)** (`std::int64_t`, handles all-negative arrays cleanly).
6. **`max_profit_cooldown` (State-Machine DP — NEW, `[B2b]`)** (`std::int64_t`, 3 states `hold`, `sold`, `rest` in $O(1)$ space).
7. **`lcs_length` & `edit_distance`** (`std::size_t` / `int`, 1-indexed DP vs. 0-indexed string access).
8. **`lis_length_quadratic` & `lis_patience` + `lis_reconstruct` (NEW, `[B2a]`)** ($O(N \log N)$ `tails` + `std::lower_bound`, plus `tails_idx`/`parent` sequence reconstruction).
9. **`knapsack_01` & `can_reach_sum` (Subset-Sum)** (`std::int64_t` for `knapsack_01`, `wt < 0` guard so `wt == 0` works cleanly; `std::vector<std::uint8_t>` for `can_reach_sum`, handling `target < 0` and `target == 0`).
10. **`matrix_chain` (Interval DP)** (`std::int64_t`, `INF = max() / 4`, explicit `static_cast<std::int64_t>` before multiplication).
11. **`weighted_interval_scheduling` (NEW, `[B2e]`)** (`std::int64_t`, `std::ranges::sort` by finish time + `std::upper_bound` predecessor in $O(N \log N)$).
12. **`shortest_tsp_tour` (Bitmask DP, `[B4]`, `[B5]`)** (`std::int64_t`, `INF = max() / 4`, guards `n == 0`, `n == 1`, `n > 20`, skips `dist[last][nxt] >= INF`, drops redundant `popcount`, closes the TSP cycle with `+ dist[last][0]` and includes a comment noting the 1-line change for an open Hamiltonian path).
13. **`min_partition_sessions` or `submask_dp` (Submask Enumeration $O(3^N)$ — NEW, `[B2d]`)** (clean standalone demonstration of `for (std::size_t sub = mask; sub > 0; sub = (sub - 1) & mask)` on $N \le 15$).
14. **`tree_max_independent_set` (Post-Order Tree DP — NEW, `[B2f]`)** (`std::int64_t`, adjacency list + iterative or deducing-`this` DFS computing `dp[u][0/1]`).
15. **`count_coin_ways` (Modular Counting, `[M9]`)** (`std::int64_t` with `constexpr std::int64_t MOD = 1'000'000'007` reduction, `c <= 0` guard).
16. **`get_min_coins` (Parent Reconstruction, `[M9]`)** (returns `std::optional<std::vector<int>>`: empty vector for `amount == 0`, `std::nullopt` when unreachable).

---

## 4. Stage 3A — Diagram Worklist (`diagram-artist`)

Write all visually verified `figure` environments (using ONLY `canonical_preamble.tex` libraries `arrows.meta,positioning,decorations.pathreplacing`) to `.agents/scratch/m06/stage3/diagrams.tex` and inspection results to `.agents/scratch/m06/stage3/diagram_report.md`:

1. **Fix Existing Figure 2 (`fig:m06_dp_coin_loop_order`):** Add the explicit one-line loop body (`dp[a] += dp[a - c];`) inside both panels AND add `\raggedright` (or tighten phrasing) so `Order matters!` does not awkwardly hyphenate as `Or-der matters!`.
2. **Fix Existing Figure 4 (`fig:m06_dp_lcs_matrix`) & Figure 5 (`fig:m06_dp_knapsack_reverse`):** Reduce `text width` by `0.25cm` in right panels for breathing room, fix `Skip i: dp[i-1][w]` label padding in Fig. 5, and add the `w >= w_i` guard in Fig. 5's recurrence.
3. **NEW Figure (`fig:m06_state_machine`) — State-Machine DP (Stock with Cooldown):** Clean 3-node finite-state diagram (`Rest`, `Hold`, `Sold`) with directed transition arrows (`Buy (-p)`, `Hold`, `Sell (+p)`, `Cooldown (0)`, `Rest (0)`) in canonical palette.
4. **NEW Figure (`fig:m06_interval_diag`) — Interval DP Diagonal-Wave Order:** Clean $4 \times 4$ upper-triangular DP matrix showing cells filling along diagonals `len = 1 -> 2 -> 3 -> 4`, with dependency arrows entering cell `[L, R]` from left (`[L, k]`) and below (`[k+1, R]`), visibly explaining why row-major loops fail.
5. **NEW Figure (`fig:m06_rolling_stencil`) — 2D-to-1D Rolling-Array Dependency Stencils:** Compact 3-panel visual rule card showing (1) Grid DP (reads Top + Left $\to$ 1D **forward**), (2) 0/1 Knapsack (reads Top + Top-Left $\to$ 1D **backward**), and (3) LCS / Edit Distance (reads Top + Left + Top-Left $\to$ **two rows** or `prev_diag`).

*(Note: Existing Figs. 1, 3, and 6 only need their `\label{fig:dp-*}` renamed to `fig:m06_dp_*` by `prose-writer` in Stage 3B.)*

---

## 5. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

- Execute all Clean-Slate Rewrites (Section 1 above) and integrate `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim for 100% Prose-to-Code & Diagram Parity.
- Address every `[B1]`–`[B5]` and `[M1]`–`[M14]` item thoroughly, keeping individual paragraphs to airy **4–5 rendered PDF lines (~60–80 words)** with zero numeric page/subsection caps.
- Maintain strict **zero interactivity wording**, **platform-agnostic naming**, **`\modlink` Home vs. Consumer boundaries**, **`\idxterm` taxonomy** (15–18 Title Case singular entries), and a single new `2026-12-17` Version History row (after removing the verbatim duplicate `2026-11-29` row).
- Emit exact new signal rows for the **Pending `00.problem_solving_guide` Sync Queue** in `stage3/writer_handoff.md` (including Exact-Capacity Knapsack `-INF` init, Bounded Knapsack binary splitting, Push vs. Pull DP, 2D Dominance / Nesting sort + $O(N \log N)$ LIS, and Prefix-Partition DP `dp[i][k]`).
