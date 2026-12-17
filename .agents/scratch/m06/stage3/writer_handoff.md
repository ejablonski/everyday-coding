# Stage 3B Writer Handoff — Module 06: Dynamic Programming (`m06`)

**Updated Source:** `learning_materials/06.dynamic_programming.tex` (3,244 lines; pure ASCII, zero raw backticks, zero platform names, zero interactivity wording outside Further Reading carve-out)  
**Verbatim Integrations:**
- Section 5 (`C++23 Implementations`): embedded verbatim from `.agents/scratch/m06/stage3/sec5_code.tex` (16 standalone `#include`-complete listings; one comment-only em-dash normalized to `--` for ASCII hygiene).
- Figures: all 5 fixed/new diagrams embedded verbatim from `.agents/scratch/m06/stage3/diagrams.tex` (one comment-only em-dash normalized to `--`), plus 3 preserved figures (`fig:m06_dp_1d_tape`, `fig:m06_dp_2d_grid`, `fig:m06_dp_edit_distance`) re-labeled to `fig:m06_*`. All 9 figures are referenced via `Figure~\ref{...}`.

---

## 1. Clean-Slate Rewritten Sections (Charter Rule 5)

1. **Front Matter:** Rewrote `overviewbox` in a warm, blank-page-superpower voice; tightened `prereqbox` with `\modlink` macros and explicit glosses for unordered bags (canonical sorted multisets) vs.\ ordered sequences and $\binom{M+N-2}{M-1}$.
2. **Section 1 (1.1–1.3 Foundations):** Opened with Bellman's 1950s RAND/Pentagon naming story and the "$1+1+1+1+1$, add $+1$" memory trick, Fib $f(5)$ call tree + $\Theta(\varphi^n)$ growth, 4-city cycle counterexample where Optimal Substructure breaks for longest simple path, Strong-Induction-on-DAG proof + $O(|V|+|E|)$ formula, organic derivation of the 5 DP ingredients from Climbing Stairs, and the **"Fixing a Broken State" (State Augmentation)** mini-arc on Maximum Product Subarray (`[-2, 3, -4]`).
3. **Section 2.1 (Top-Down vs. Bottom-Up):** Expanded with a 4-state DAG trace for both directions, reachable-vs.-all-states complexity precision, a 3-step top-down-to-bottom-up conversion recipe, and a `watchoutbox` on the `-1` memoization sentinel trap (`std::optional`).
4. **Section 2.2 (House Robber):** Blank-page inner monologue showing greedy and alternating even/odd failing on `[2, 1, 1, 2]`, explicit preconditions ($A[i] \ge 0$, base cases), and rolling variables (`fig:m06_dp_1d_tape`).
5. **Section 2.3 & 2.4 (Split Franken-Subsection):**
   - **2.3 Coin Change:** Greedy failure on `{1, 3, 4}` for `6`, Minimum Coins with loop-order invariance, explicit Counting Ways `formulabox`, and fixed `fig:m06_dp_coin_loop_order`.
   - **2.4 LIS:** Blank-page state-pinning ("ending at `i`"), $O(N^2)$ baseline, full **$O(N \log N)$ Patience Sorting (`tails` + `lower_bound` / `upper_bound` note)**, `watchoutbox` on `[3, 4, 1]` + `tails_idx`/`parent` reconstruction, and the **2D Dominance / Nesting** sort trick.
6. **Section 2.12 (Rolling Arrays):** Rewritten around the universal **Dependency-Arrow Test** (`fig:m06_rolling_stencil`) and the $O(\min(M, N))$ shorter-axis rule.
7. **Section 2.15 (Split Grab-Bag):** Dedicated subsections/blocks for **Solution Reconstruction** (table walk-back vs.\ `parent` pointers), **DP vs. Greedy Showdown** (3-row counterexample table), and crisp **Counting Modulo $M$** consumer recap (`\modlink{m02}{Module~02}`).
8. **Section 3 (Key Algorithmic Patterns):** Expanded into a 10-family Master Pattern Map plus 4 cold-problem modeling habits ("Prefix Best" vs.\ "Ends At", State Augmentation, Pull vs.\ Push DP, Constraint-to-DAG Translation).
9. **Section 4 (Worked Examples):** Replaced duplicated inputs and split glued Part A/B examples into **10 standalone examples**, each guarded with `\Needspace*{9\baselineskip}` and opening with a blank-page thinking monologue.

---

## 2. Revision Brief Checklist Mapping (`[B1]`–`[B5]`, `[M1]`–`[M14]`)

- **`[B1]` Break Formulaic Cadence:** Eliminated mechanical `\painbeat -> \ahabeat -> \examplebeat -> formulabox` stacking across Sections 1–2; varied openings with historical stories, greedy-failure puzzles, card-pile games, and blank-page monologues.
- **`[B2a]`–`[B2g]` Phantom Patterns & `00A` Promises:**
  - `[B2a]` $O(N \log N)$ Patience-Sorting LIS + `parent` reconstruction + 2D dominance sort: Section 2.4, Example 4.3, Section 5.8.
  - `[B2b]` State-Machine DP (Stock with Cooldown + 3-color note): Section 2.7, `fig:m06_state_machine`, Section 5.6.
  - `[B2c]` Prefix-Partition DP (`dp[i][k]`): Section 2.10 with minimax trace on `[2, 5, 1, 4]`.
  - `[B2d]` $O(3^N)$ Submask Enumeration DP + 3-state-per-bit proof: Section 2.13, Section 5.13 (`min_partition_sessions`).
  - `[B2e]` $O(N \log N)$ Weighted Interval Scheduling contrasted with $O(N^3)$ Interval DP: Section 2.11, Example 4.9, Section 5.11.
  - `[B2f]` Post-Order Tree DP (`dp[u][0/1]`): Section 2.14 (cross-referencing `\modlink{m15}{Module~15}` and `\modlink{m07}{Module~07}`), Section 5.14.
  - `[B2g]` Grid Paths with Obstacles: Section 2.5, Example 4.2.
- **`[B3]` Coin Change Formula & Loop Body:** Added explicit counting `formulabox` in Section 2.3 and embedded fixed `fig:m06_dp_coin_loop_order` with loop bodies in both panels.
- **`[B4]` Closed TSP vs. Open Hamiltonian Path:** Aligned Section 2.13, Example 4.10 (`45` closed vs.\ `30` open from 0 vs.\ `25` unconstrained), Section 5.12 (`shortest_tsp_tour`), and Exercise 14.
- **`[B5]` Eliminate 32-bit Overflow UB:** All Section 5 listings use `std::int64_t`, `INF = max() / 4`, explicit `static_cast<std::int64_t>` in `matrix_chain`, `dist[last][nxt] >= INF` guard, and `n > 20` guard.
- **`[M1]` Preconditions & Base Cases:** Added all required preconditions ($A[i] \ge 0$, $c \in \mathbb{Z}_{>0}$, $\min \emptyset = +\infty$, $M, N \ge 1$, $n \ge 1$, $w_i, W, x_i \in \mathbb{Z}_{\ge 0}$, $n \ge 1$ for `2n - 1` Fib memo calls + $\Theta(\varphi^n)$, $n = 0 \implies 0$ in Circular House Robber).
- **`[M2]` Top-Down vs. Bottom-Up Precision:** Clarified $O(|V| + |E|)$ worst-case equivalence vs.\ reachable-only memoization visits in Section 2.1.
- **`[M3]` Grid DP Upgrades:** Added delivery-truck toll-road hook, obstacle recurrence, 2-row rolling 1D trace, $O(\min(M, N))$ shorter-axis explanation, and `Figure~\ref{fig:m06_dp_2d_grid}`.
- **`[M4]` Contiguous Subarrays Warmth:** Anchored Kadane's on "dropping negative baggage at the curb vs.\ extending a winning streak" and connected to Section 1.3's Max Product Subarray.
- **`[M5]` Separate LCS & Edit Distance:** Added `git diff` / DNA / spell-checker hooks, explicit 1-indexed DP vs.\ 0-indexed string warning, and separate arcs for LCS (`fig:m06_dp_lcs_matrix`) and Edit Distance.
- **`[M6]` Knapsack Upgrades:** Added greedy-failure backpack hook (`W=10`, `(6,30), (5,22), (5,22)`), standalone Unbounded Knapsack trace, Subset-Sum / Equal Partition mini-arc, Exact-Capacity (`-INF` init), Bounded Knapsack (binary splitting), and fixed `fig:m06_dp_knapsack_reverse`.
- **`[M7]` Interval DP Upgrades:** Added 3-matrix $6\times$ cost-explosion hook, "Two Flavors of Interval DP" ($O(N^3)$ split-at-$k$ with $\sum_{\ell=2}^N (N-\ell+1)(\ell-1) = \binom{N+1}{3}$ vs.\ $O(N^2)$ outer-endpoint peeling for Palindromes including `len <= 2`), and `fig:m06_interval_diag`.
- **`[M8]` Bitmask DP & Pull vs. Push:** Added "row of $N$ light switches on a wall" mental model, contrasted Pull DP vs.\ Push DP (no `...` placeholder), and linked `\modlink{m12}{Module~12}`.
- **`[M9]` Section 5 Parity:** Renamed to `C++23 Implementations`; verbatim `sec5_code.tex` includes `wt < 0`, `std::optional` in `min_path_memo` and `get_min_coins`, `MOD = 1'000'000'007` in `count_coin_ways`, closed TSP in `shortest_tsp_tour`, rectangular grid notes, deducing-`this` note, and 1-sentence "Watch this line" mentor notes.
- **`[M10]` Section 6 & 7 Upgrades:** Added 2-problem Cold-Start Whiteboard Triage walkthrough; converted 25-row Keyword table to `xltabular` with `\endhead` + `\Needspace*{8\baselineskip}`; fixed `k blocks` / `dp[i][k]`; eliminated "BS"; tightened pseudo-polynomial ($\log_2 W$) and constant $k = O(1)$ rolling space wording.
- **`[M11]` Exercise Upgrades:** Replaced Ex 2 with `{1, 5, 6}, 10`; upgraded Ex 4 to `"cat" -> "cute"`; updated Ex 8 to `shortest_tsp_tour`; updated Ex 9 to disguised cold-start prompts; updated Ex 12 for $n = 0$; updated Ex 13 Part 1 to `can_reach_sum({}, -3)` unsigned-conversion bug; updated Ex 14 to $4\times$--$8\times$ transition factor and $6.7\text{ GB}$ RAM for `std::int64_t`.
- **`[M12]` Hygiene:** Prefixed all 9 figures with `fig:m06_*`; added `\providecommand{\modlink}[2]{#2}` and converted all plain `Module XX` refs to `\modlink`; expanded `\idxterm` to 18 Title Case singular `makeindex`-safe entries.
- **`[M13]` Glossary, Preamble & Version History:** Added all missing Glossary terms & symbols; synced preamble with `canonical_preamble.tex`; added `\Needspace*{9\baselineskip}` before all examples; removed verbatim duplicate `2026-11-29` row and appended `2026-12-17` row.
- **`[M14]` Front Matter Polish:** Completed in `overviewbox` and `prereqbox`.

---

## 3. Newly Added / Updated Calculations & Traces for Stage-4 Python Audit

Please independently verify all of the following in Python during Stage 4 Pass 1:
1. **Sec 1.1:** Fib calls $2 f(n+1) - 1$ at $n = 5$ (`15`), $n = 40$ (`331,160,281`); memo calls $2n - 1$ at $n = 5$ (`9`), $n = 40$ (`79`).
2. **Sec 1.2:** 4-cycle $A-B-C-D-A$ longest simple paths ($A \to B = 3$, $B \to C = 3$, $A \to C = 2$).
3. **Sec 1.3:** Max Product Subarray on `[-2, 3, -4]` (`+24` with `min_end` vs.\ `3` naive).
4. **Sec 2.1:** 4-state min-cost stairs `[0, 10, 15, 20]` (answer `30`).
5. **Sec 2.2:** House Robber on `[2, 1, 1, 2]` (alternating `3`, optimal `4`).
6. **Sec 2.3 & Ex 2:** Coin Change min coins on `{1, 3, 4}, A = 6` (`dp = [0,1,2,1,1,2,2]`); Ex 2 on `{1, 5, 6}, A = 10` (`dp = [0,1,2,3,4,1,1,2,3,4,2]`, `[5, 5]` vs.\ greedy `5` coins).
7. **Sec 2.4 & Ex 4.3:** Patience Sorting LIS on `[3, 1, 4, 2, 5]` (`tails = [1, 2, 5]`, len `3`); `[3, 4, 1]` (`tails = [1, 4]` counterexample); Ex 4.3 on `[10, 9, 2, 5, 3, 7, 101, 18]` (`[2, 3, 7, 18]`, len `4`).
8. **Sec 2.5 & Ex 4.2:** 2-row rolling 1D trace on Fig 3 (`[1,4,5]` $\to$ `[2,7,6]`); Ex 4.2 obstacle grid `[[1,4,2],[2,X,3],[5,1,1]]` (optimal `10` vs.\ upper `11`).
9. **Sec 2.7:** State-Machine Stock with Cooldown on `[1, 2, 3, 0, 2]` (optimal `3`).
10. **Sec 2.8 & Ex 4:** Edit Distance `"cat" -> "cute"` ($4 \times 5$ table, answer `2`: replace `'a'->'u'`, insert `'e'`).
11. **Sec 2.9:** Greedy knapsack counterexample `W = 10`, `(6,30), (5,22), (5,22)` (`30` vs.\ `44`); Unbounded Knapsack `(2,5), (3,8), W = 6` (`dp = [0,0,5,8,10,13,16]`).
12. **Sec 2.10:** Prefix-Partition minimax on `[2, 5, 1, 4], k = 2` (answer `7`: `[2,5] | [1,4]`).
13. **Sec 2.11 & Ex 4.9:** Matrix Chain $A(10\times 30) B(30\times 5) C(5\times 60)$ (`4,500` vs.\ `27,000`); $\sum_{\ell=2}^N (N-\ell+1)(\ell-1) = \binom{N+1}{3}$ checked at $N = 3$ (`4`); Ex 4.9 Weighted Interval Scheduling `[1,3](5), [2,5](6), [4,6](5), [5,8](6)` (`dp = [0,5,6,10,12]`, answer `12`).
14. **Sec 2.13 & Ex 4.10:** 3-city TSP $d(0,1)=10, d(0,2)=15, d(1,2)=20$: closed TSP `45`, open from `0` `30`, unconstrained open `25`; $3^{15} = 14{,}348{,}907$.
15. **Sec 2.14:** 4-node Tree MIS (root `0`:10, children `1`:6, `2`:5; `1`'s child `3`:8 $\implies$ answer `18`).
16. **Ex 4.1:** House Robber on `[5, 1, 2, 10, 6, 2]` (`dp = [5,5,7,15,15,17]`, answer `17`).
17. **Ex 14:** RAM estimate for $N = 25$ with 8-byte `std::int64_t`: $2^{25} \times 25 \times 8 \approx 6.71\text{ GB}$.

---

## 4. Pending `00.problem_solving_guide` Sync Queue (For Phase E5.2)

Append these new signal rows to `learning_materials/00.problem_solving_guide.tex` (do NOT edit `00A` during `m06` Stage 3B):
1. **Exact-Capacity Knapsack (`-INF` init):** Symptom: *"Fill knapsack to exact weight $W$ (not $\le W$)"* $\to$ `dp[0] = 0, dp[1..W] = -INF` 0/1 Knapsack (`\modlink{m06}{Module~06}`).
2. **Bounded Knapsack (Binary Splitting):** Symptom: *"At most $k_i$ copies of each item within budget $W$"* $\to$ Power-of-two bundle splitting + 0/1 Knapsack in $O(N \cdot W \cdot \log K)$ (`\modlink{m06}{Module~06}`).
3. **2D Dominance / Nesting + $O(N \log N)$ LIS:** Symptom: *"Max nested 2D boxes / envelopes $(w, h)$ with strict $w_1 < w_2, h_1 < h_2$"* $\to$ Sort $(w \uparrow, h \downarrow)$ then Patience Sorting LIS in $O(N \log N)$ (`\modlink{m06}{Module~06}`).
4. **Prefix-Partition DP (`dp[i][k]`):** Symptom: *"Split sequence into $k$ contiguous blocks minimizing total or max block cost"* $\to$ Prefix-Partition DP `dp[i][k]` (`\modlink{m06}{Module~06}`).
5. **Push vs.\ Pull DP & $O(3^N)$ Submask Enumeration:** Symptom: *"Partition $N \le 15$ tasks into fewest bounded-capacity groups / sparse forward transitions"* $\to$ Submask Enumeration DP `sub = (sub - 1) & mask` ($O(3^N)$) / Push DP (`\modlink{m06}{Module~06}`).
6. **Weighted Interval Scheduling:** Symptom: *"Maximum-weight subset of non-overlapping intervals ($N \le 10^5$)"* $\to$ Sort by finish time + `upper_bound` DP in $O(N \log N)$ (`\modlink{m06}{Module~06}`).
