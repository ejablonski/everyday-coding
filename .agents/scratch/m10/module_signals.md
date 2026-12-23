# Extracted `00.problem_solving_guide.tex` Signals & Registry for `m10` (`10.greedy_algorithms.tex`)

## Input-Shape Router & Goal Decision Ladder (`00.problem_solving_guide.tex`)
- **L311:** `\modlink{m10}{Mod.~10}` — Greedy / Schedules
- **L346:** `\modlink{m10}{Mod.~10}` — Heap Greedy (Rooms)
- **L355:** `\modlink{m10}{Mod.~10}` — Sweep-Line Event Sort
- **L404:** `\modlink{m10}{Mod.~10}` (Greedy: intervals, jump horizon, gas tour) | Dynamic min/max picks $\to$ pair with `\modlink{m14}{Mod.~14}` (Heap)

## False-Friends Disambiguation Table
- **L578:** `Greedy vs. DP vs. Binary Search on Answer` | Try a 3-item counterexample: can you prove a local swap never hurts? Else check monotonic `can_do(x)` before DP. | Swap holds $\to$ `Mod. 10` (Greedy); monotonic check $\to$ `Mod. 08` | Overlapping states / unequal weights $\to$ `Mod. 06` (DP)

## Symptom-First Problem Signal Index (Lines 774–779)
- **L774:** `"max non-overlapping events"`, `"min arrows"` | Maximize disjoint intervals on a timeline. | Sort by Earliest Finish $f_i$ | `Mod. 10`
- **L775:** `"min meeting rooms"`, `"min platforms"` | Host all overlapping events simultaneously. | Sort by Start $s_i$ + Min-Heap | `Mod. 10`
- **L776:** `"fractional amounts"`, `"divisible goods"` | Slice items to maximize value per unit weight. | Sort by Density $v_i / w_i$ | `Mod. 10`
- **L777:** `"min cost to merge ropes"`, `"optimal prefix code"` | Repeatedly combine smallest two active items. | Min-Heap / Huffman Greedy | `Mod. 10`
- **L778:** `"assign tasks to workers"`, `"boats to save people"` | Pair sorted demands and supplies greedily. | Sort + Two-Pointer Matching | `Mod. 10`
- **L779:** `"can reach end / min jumps"`, `"circular gas tour"` | Track furthest reach $R_{\max}$ or prefix tank surplus. | Linear $O(N)$ Horizon Greedy | `Mod. 10`

## Module Registry & Complexity Reference
- **L862:** `10. Greedy Algorithms` — Exchange Argument, Greedy vs. DP, Intervals/Min Rooms, Fractional Knapsack, Huffman, 2-Ptr, Jump Game.
- **L916:** `Interval Sched. / Knapsack (10)` | $O(N \log N)$ | $O(1)^*$ | Earliest finish, divisible items, 2-ptr match.
- **L917:** `Min Rooms / Huffman Heap (10)` | $O(N \log N)$ | $O(N)$ | Dynamic min-heap room reuse or rope merges.
- **L918:** `Jump Horizon / Gas Tour (10)` | $O(N)$ | $O(1)$ | Furthest reachability or circular surplus start.
