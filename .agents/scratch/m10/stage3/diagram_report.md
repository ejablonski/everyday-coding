# Stage 3A Diagram Inspection & Parity Report -- `m10` (`10.greedy_algorithms.tex`)

- **Date:** `2026-12-23`
- **Deliverable:** `.agents/scratch/m10/stage3/diagrams.tex` (7 verified `\begin{figure}...\end{figure}` environments: 3 upgraded + 4 new)
- **Compendium Compatibility:** Tested standalone using exact `canonical_preamble.tex` preamble with active TikZ libraries ONLY (`arrows.meta,positioning,decorations.pathreplacing`). Zero custom macros, zero extra packages, zero `\resizebox`, zero `scale=` double-scaling.
- **Automated Hygiene Verification:**
  - `pdflatex -interaction=nonstopmode` (2-pass stabilized): **0 errors, 0 warnings, 0 overfull/underfull hboxes**.
  - Non-ASCII characters in `diagrams.tex`: **0** (100% ASCII LaTeX).
  - Reader-facing interactivity / platform wording: **0**.
  - Outer container card widths: all $\le 15.3\text{ cm}$ (comfortably within A4 `0.85in`-margin $\le 15.6\text{ cm}$ budget).
  - Red color discipline: reserved strictly for pruned/error/conflict/suboptimal/dead-end states (`accentred` / `red!70!black`).
  - Temporary render directory cleaned up completely after visual PNG inspection (`pdftoppm -png -r 150`); zero PNGs stored in `.agents/scratch/`.

---

## Visual Inspection Checklist & Exact Prose-Parity Specification

| # | Label | Status | Home Section / Placement Hint | Width | Visual Inspection Result |
|---|-------|--------|-------------------------------|-------|--------------------------|
| 1 | `fig:m10_exchange_argument` | Upgraded | **Sec 1.1** (Replacement Exchange Argument, right after the concrete interval swap walkthrough) | `15.3 cm` | **PASS** -- Zero collisions; half-open `[s, f)` consistent throughout; crisp swap arc & summary card padding. |
| 2 | `fig:m10_greedy_failure` | Upgraded | **Sec 1.2** (When Greedy Fails, right after the `{1, 3, 4}` coin-change counterexample) | `15.3 cm` | **PASS** -- Zero collisions; bare `dp[6-3]` jargon replaced with `DP optimal: 3 + 3 = 2 coins`; clean target-6 braces. |
| 3 | `fig:m10_interval_partitioning` | NEW | **Sec 2.2** (Interval Partitioning / Min Rooms, right after the room-reuse min-heap trace) | `15.3 cm` | **PASS** -- Zero collisions; red conflict bottleneck line at `t = 15` sits cleanly clear of all interval labels; idle handoff arrow and touching reuse marker crisp. |
| 4 | `fig:m10_fractional_knapsack` | Upgraded | **Sec 2.3** (Fractional Knapsack, right after the $W = 50\text{ kg}$ density walkthrough) | `15.2 cm` | **PASS** -- Zero collisions; clean `#1/#2/#3` badges, leader arrows, amber `Cap W = 50 kg` wall, and bottom comparison strip. |
| 5 | `fig:m10_huffman_trees` | NEW | **Sec 2.4** (Huffman Prefix-Free Codes & Rope Merging, right after the `[3, 4, 5, 6]` contrast) | `15.3 cm` | **PASS** -- Zero collisions; roomy header/badge spacing; crisp `0`/`1` edge bit labels, leaf codes (`00`--`11`), depths, and Weighted Path Length footer. |
| 6 | `fig:m10_jump_horizon` | NEW | **Sec 2.6** (Furthest-Reach Jump Horizon, right after introducing BFS waves & `E_cur`/`R_max`) | `15.3 cm` | **PASS** -- Zero collisions; wave banners below array leave open sky for curved reach arcs; amber arc label clear of teal arc; dead-end `0` at `i = 3` clearly highlighted as `skipped (0)`. |
| 7 | `fig:m10_gas_station_curve` | NEW | **Sec 2.7** (Circular Gas-Station Tour, right after the 5-station credit-card fuel curve trace) | `15.3 cm` | **PASS** -- Zero collisions; shared `y`-scale `[-3, +5]`; left debt zone, `lift +3` arrow, and segment deltas cleanly separated; right lifted curve `[0, 3, 4, 5, 2, 1]` and masked `wrap past st. 4` guide spotless. |

---

## Exact Data & Labels Shown Per Figure (For 100% `prose-writer` Parity)

### 1. `fig:m10_exchange_argument` (Sec 1.1)
- **Timeline axis:** $t \in \{0, 1, \dots, 12\}$ (half-open intervals $[s, f)$).
- **Optimal $O^*$ (before):** $o_1 = [2, 6)$ (finishes at $6$), $o_2 = [6, 9)$, $o_3 = [9, 12)$.
- **Swapped $O'$ (after):** $g_1 = [1, 4)$ (finishes at $4$), $+2$ free slack on $[4, 6)$, $o_2 = [6, 9)$, $o_3 = [9, 12)$.
- **Key inequality shown:** $f(g_1) = 4 \le 6 = f(o_1) = s(o_2)$, keeping $|O'| = |O^*| = 3$.
- **Reference via:** `Figure~\ref{fig:m10_exchange_argument}`.

### 2. `fig:m10_greedy_failure` (Sec 1.2)
- **Coin set & target:** $\{1, 3, 4\}$, target amount $= 6$.
- **Left panel (Greedy -- Largest First):** `3 coins --- WRONG`; bar `Coin 4` + `1` + `1`; steps `4 + 1 + 1 = 6` (`rem = 2`, coin `3` no longer fits).
- **Right panel (Optimal DP -- All Choices):** `2 coins --- OPTIMAL`; bar `Coin 3` + `Coin 3`; `DP optimal: 3 + 3 = 2 coins (strictly beats greedy)`.
- **Reference via:** `Figure~\ref{fig:m10_greedy_failure}`.

### 3. `fig:m10_interval_partitioning` (Sec 2.2)
- **Intervals (half-open, sorted by start time):** $\{[0, 30), [5, 10), [10, 25), [15, 20), [22, 35)\}$.
- **Lane assignments:**
  - **Room 1:** $[0, 30)$ (opens Room 1; heap: $\{30\}$).
  - **Room 2:** $[5, 10) \to [10, 25)$ (touching half-open reuse at $t = 10$, since $10 \le 10$).
  - **Room 3:** $[15, 20) \to [22, 35)$ (idle gap $[20, 22)$, reuses Room 3 at $t = 22$, since $20 \le 22$).
- **Conflict bottleneck:** Dashed red vertical line at $t = 15$ piercing $[0, 30)$, $[10, 25)$, and $[15, 20)$ simultaneously (heap top $25 > 15$), proving $K_{\min} = 3$.
- **Note for `prose-writer`:** Ensure the Section 2.2 walkthrough traces this exact 5-interval set `{[0,30), [5,10), [10,25), [15,20), [22,35)}` (or cites it directly alongside `Figure~\ref{fig:m10_interval_partitioning}`).
- **Reference via:** `Figure~\ref{fig:m10_interval_partitioning}`.

### 4. `fig:m10_fractional_knapsack` (Sec 2.3)
- **Capacity:** $W = 50\text{ kg}$.
- **Sorted items:**
  - `#1` **Item A:** $v = 60, w = 10\text{ kg}, \rho_A = 6.0/\text{kg}$ ($100\%$ taken: $10\text{ kg} \to +60$).
  - `#2` **Item B:** $v = 100, w = 20\text{ kg}, \rho_B = 5.0/\text{kg}$ ($100\%$ taken: $20\text{ kg} \to +100$).
  - `#3` **Item C:** $v = 120, w = 30\text{ kg}, \rho_C = 4.0/\text{kg}$ ($\frac{2}{3}$ taken: $20\text{ kg} \to +80$; $10\text{ kg}$ left behind).
- **Bottom comparison:** Fractional $= 240$ ($0\text{ kg}$ wasted) | 0/1 Greedy $A+B = 160$ ($20\text{ kg}$ wasted) | 0/1 DP $B+C = 220$.
- **Reference via:** `Figure~\ref{fig:m10_fractional_knapsack}`.

### 5. `fig:m10_huffman_trees` (Sec 2.4)
- **Weights / frequencies:** $[3, 4, 5, 6]$.
- **Left panel (Linear Merge -- `Cost 37 --- SUBOPTIMAL`):**
  - Internal nodes: $7$ ($3+4$), $12$ ($7+5$), $18$ ($12+6$).
  - Leaf depths: $3 \to d=3$, $4 \to d=3$, $5 \to d=2$, $6 \to d=1$.
  - Cost: $7 + 12 + 18 = 3(3) + 4(3) + 5(2) + 6(1) = 37$.
- **Right panel (Huffman Min-Heap Tree -- `Cost 36 --- OPTIMAL`):**
  - Internal nodes: $7$ ($3+4$), $11$ ($5+6$), $18$ ($7+11$).
  - Edge bits: left edge `0`, right edge `1`.
  - Leaf codes & depths: $3 \to \texttt{00}$ ($d=2$), $4 \to \texttt{01}$ ($d=2$), $5 \to \texttt{10}$ ($d=2$), $6 \to \texttt{11}$ ($d=2$).
  - Cost: $7 + 11 + 18 = (3 + 4 + 5 + 6) \cdot 2 = 36$.
- **Reference via:** `Figure~\ref{fig:m10_huffman_trees}`.

### 6. `fig:m10_jump_horizon` (Sec 2.6)
- **Input array:** $A = [2, 1, 3, 0, 2, 1, 1]$ ($N = 7$, target index $6$, optimal $= 3$ jumps).
- **Waves & boundaries:**
  - **Wave 0:** $\{0\}$; $i = 0$ has reach $0 + 2 = 2$ ($R_{\max} \leftarrow 2$); boundary $E_{\text{cur}} = 0 \to 2$, $\text{jumps} = 1$.
  - **Wave 1 (1 jump):** $\{1, 2\}$; $i = 1$ reach $2$; $i = 2$ reach $2 + 3 = 5$ ($R_{\max} \leftarrow 5$); boundary $E_{\text{cur}} = 2 \to 5$, $\text{jumps} = 2$.
  - **Wave 2 (2 jumps):** $\{3, 4, 5\}$; $i = 3$ has $A[3] = 0$ marked `skipped (0)` in dashed red; $i = 4$ reach $4 + 2 = 6$ ($R_{\max} \leftarrow 6$); $i = 5$ reach $6$; boundary $E_{\text{cur}} = 5 \to 6$, $\text{jumps} = 3$ (`done!`).
  - **Wave 3:** $\{6\}$ marked `TARGET`.
- **Note for `prose-writer`:** Align Section 2.6 (and/or cross-reference Worked Example 4.4) with `A = [2, 1, 3, 0, 2, 1, 1]` so the array and wave boundaries match `Figure~\ref{fig:m10_jump_horizon}` verbatim.
- **Reference via:** `Figure~\ref{fig:m10_jump_horizon}`.

### 7. `fig:m10_gas_station_curve` (Sec 2.7)
- **Net deltas:** $d = [+1, -3, -1, +3, +1]$ (from $\text{gas} = [3, 1, 2, 5, 4]$, $\text{cost} = [2, 4, 3, 2, 3]$, total surplus $P_5 = +1 \ge 0$).
- **Left panel (Raw Prefix Curve, Start at 0):**
  - Points $(k, P_k)$: `(st. 0, 0) -> (st. 1, +1) -> (st. 2, -2) -> (st. 3, -3) -> (st. 4, 0) -> (st. 0*, +1)`.
  - Deepest valley highlighted: $P_3 = -3$ before station $3$, with vertical `lift +3` arrow up to $0$ and shaded debt zone ($< 0$).
- **Right panel (Lifted Tour, Start at Station 3):**
  - Station order & tanks: `st. 3 (0) -> st. 4 (3) -> st. 0 (4) -> st. 1 (5) -> st. 2 (2) -> st. 3* (1)`, i.e., `[0, 3, 4, 5, 2, 1]`, staying $\ge 0$ everywhere.
  - Dotted vertical guide at `st. 0` labeled `wrap past st. 4`.
- **Algebra shown in footer:** Before wrap ($j \ge 3$): $P_j - P_3 \ge 0$; after wrap ($j < 3$): $P_j + (P_5 - P_3) \ge P_j - P_3 \ge 0$; Greedy Reset fails at $i = 1$ ($P_2 = -2$) and $i = 2$ ($P_3 = -3$), landing on leftmost minimum $s = 3$.
- **Reference via:** `Figure~\ref{fig:m10_gas_station_curve}`.
