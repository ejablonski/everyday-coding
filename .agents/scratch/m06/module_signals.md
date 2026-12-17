# Extracted `00.problem_solving_guide.tex` Signals & Registry Rows for Module 06 (`m06`)

## Module Registry (L858)
- `\modlink{m06}{06. Dynamic Programming}` | State design, 1D/2D grids, 0/1 & Unbounded Knapsack, LCS/Edit Distance, Interval & Bitmask DP.

## Symptom-First Problem Signal Index Rows
- **Strings (L669):** `"longest common subsequence"`, `"edit distance"` -> Align or transform two strings prefix-by-prefix -> Two-Sequence 2D DP (`Mod. 06`)
- **Bitmasks (L698):** `"all K-element subsets"`, `"visit N <= 20 cities"` -> Fixed-cardinality masks or subset state DP -> Gosper's Hack / Bitmask DP (`Mod. 12 / 06`)
- **Combinatorics / Counting (L722):** `"count ways with obstacles / arbitrary costs"` -> Symmetric closed form breaks; accumulate transitions -> Counting DP (`Mod. 06`)
- **Dynamic Programming Cluster (L780–787):**
  - `"no two adjacent chosen"`, `"climbing stairs"` -> Best/count depending on immediate prior states -> 1D DP (House Robber / Stairs) (`Mod. 06`)
  - `"minimum coins / ways to make target"` -> Unbounded transition over coin denominations -> 1D Coin Change (forward loop) (`Mod. 06`)
  - `"max value within capacity"`, `"equal partition"` -> Indivisible items with capacity budget $W$ -> 0/1 Knapsack (backward loop) (`Mod. 06`)
  - `"grid paths with obstacles / min path sum"` -> Navigate 2D grid moving right and down only -> 2D Grid DP (`Mod. 06`)
  - `"longest increasing subsequence"` -> Best strictly increasing chain ending at $i$ -> LIS DP ($O(N^2)$ / $O(N \log N)$) (`Mod. 06`)
  - `"min cost to merge segments"`, `"longest palindrome"` -> Subproblem depends on contiguous interval $[i, j]$ -> Interval DP (fill by length) (`Mod. 06`)
  - `"buy/sell stock with cooldown or fee"` -> Finite set of distinct roles per day -> State-Machine DP (`Mod. 06`)
  - `"visit every node once"` ($N \le 20$) -> Track visited set as integer mask + last node -> Bitmask DP (`Mod. 06 / 12`)

## Complexity Reference Rows (L899–903)
- 1D DP (Robber / Coin Change) (`06`) | $O(N)$ / $O(N \cdot C)$ | $O(1)$ / $O(N)$ | Optimal value or count from prior states.
- 0/1 Knapsack (`06`) | $O(N \cdot W)$ | $O(W)$ | Indivisible items maximizing value under $W$.
- LCS / Edit Distance (`06`) | $O(N \cdot M)$ | $O(N \cdot M)$ | Two-string alignment or min edit ops.
- Interval DP (`06`) | $O(N^3)$ | $O(N^2)$ | Optimal merging/splitting of segments.
- Bitmask DP / TSP (`06`/`12`) | $O(N^2 \cdot 2^N)$ | $O(N \cdot 2^N)$ | Permutation/subset optimization ($N \le 18$).

## Constraint Sieve, False-Friends & Triage References
- **Constraint Sieve (L543–546, L555–556):** $N \le 15$ ($O(3^N)$ submask enumeration DP), $N \le 20$ ($O(2^N)$ / $O(N \cdot 2^N)$ Bitmask DP; $N \le 18$ for $O(N^2 2^N)$ TSP), $N \le 500$ ($O(N^3)$ Interval DP), $N \le 5{,}000$ ($O(N^2)$ 2D DP tables LCS/Edit Distance), $N = 10^5$ (1D DP $O(N)$ or $O(N \log N)$).
- **False-Friends & Triage Examples (L575–590, L639, L642, L1045, L1053):**
  - Counting DP vs. Combinatorics; Greedy vs. DP vs. Binary Search on Answer; Grid DP (right/down acyclic DAG) vs. 4-direction BFS/Dijkstra; Tree DP (static snapshot) vs. live subtree BIT/SegTree; Weighted Interval DP (sort by $f_i$ + binary search predecessor, $O(N \log N)$).
