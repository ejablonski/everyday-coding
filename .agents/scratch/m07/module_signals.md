# Extracted `00.problem_solving_guide.tex` Signals for Module 07 (`m07`)

## Triage Funnel & Decision Ladders
- **L327 (Input-Shape Router):** `\modlink{m07}{Mod.~07}` — BFS/Dijk./Topo/DSU
- **L390 (Goal A — Optimization / Shortest Path):** Unweighted $\to$ `Mod.~07` (BFS) | Weights $\ge 0$ $\to$ `Mod.~07` (Dijkstra) | Negative $\to$ `Mod.~07` (Bellman-Ford) | Right/Down DAG $\to$ `Mod.~06` (Grid DP)
- **L431 (Goal B — Feasibility / Structure / Cycles):** Graphs/DAGs/2-Color $\to$ `Mod.~07` (BFS/DFS/Kahn/DSU/2-Color) | Sequence loop in $O(1)$ RAM $\to$ `Mod.~13` (Floyd Cycle)

## Input-Size Constraint Sieve & False Friends
- **L545:** $N \le 500$ | $O(N^3)$ | Floyd-Warshall, Interval DP, or three nested loops. (`Mod.~06`, `Mod.~07`)
- **L547:** $N \le 10^6$ | $O(N \log N)$ or $O(N)$ | Sorting, Greedy, BS, Sieves, BFS/DFS, Mono Stack, Window, Heaps, Trees, BIT/SegTree, Hulls. (`03`, `04`, `07`–`11`, `13`–`17`)
- **L581 (False Friends):** BFS vs. Dijkstra vs. Bellman-Ford vs. Grid DP — Can you move in all 4 directions / arbitrary graph cycles? Check edge weights ($1$, $\ge 0$, or $< 0$). Graph/4-dir $\to$ `Mod.~07` (BFS / Dijkstra / Bellman-Ford); Acyclic right/down-only grid or DAG $\to$ `Mod.~06` (Grid DP).
- **L590 (False Friends note):** "Grid of cells" does *not* automatically mean Grid DP (`Mod.~06`) — if you can walk left, right, up, and down, cycles break DP and require Graph BFS/Dijkstra (`Mod.~07`).

## Symptom-First Problem Signal Index (L800–L807)
- **L800:** `"shortest path in unweighted maze / word ladder"` | Level-by-level minimum hops. | BFS (FIFO queue) | `Mod.~07`
- **L801:** `"number of islands"`, `"connected components"` | Explore full component from each unvisited node. | DFS / BFS Flood Fill | `Mod.~07`
- **L802:** `"shortest path with edge weights >= 0"` | Greedily finalize closest unsettled vertex. | Dijkstra (min-heap) | `Mod.~07`
- **L803:** `"negative edge weights"`, `"negative cycle"` | Relax all edges $V - 1$ times. | Bellman-Ford | `Mod.~07`
- **L804:** `"all-pairs shortest paths"` ($V \le 400$) | Intermediate-vertex matrix relaxation. | Floyd-Warshall | `Mod.~07`
- **L805:** `"course prerequisites"`, `"directed cycle"` | Order DAG nodes or detect leftover in-degree. | Kahn's Topo / 3-Color DFS | `Mod.~07`
- **L806:** `"dynamic connectivity"`, `"min cost to connect all"` | Merge components or build minimum spanning tree. | DSU / Kruskal's MST | `Mod.~07`
- **L807:** `"split into two conflict-free teams"` | 2-color adjacent nodes with opposite colors. | Bipartite 2-Coloring | `Mod.~07`

## Module Registry (L859)
- **L859:** `07. Graph Algorithms` | Representations, BFS/DFS, Dijkstra, Bellman-Ford, Floyd-Warshall, Kahn's, DSU, Kruskal, 2-Coloring.

## Complexity Reference (L904–L909)
- **L904:** BFS / DFS / 2-Coloring (`07`) | $O(V + E)$ | $O(V)$ | Unweighted shortest path, components, bipartite.
- **L905:** Dijkstra (`07`) | $O((V + E) \log V)$ | $O(V + E)$ | Shortest paths with weights $\ge 0$.
- **L906:** Bellman-Ford (`07`) | $O(V \cdot E)$ | $O(V)$ | Negative edges or negative cycle detection.
- **L907:** Floyd-Warshall (`07`) | $O(V^3)$ | $O(V^2)$ | All-pairs shortest paths ($V \le 400$).
- **L908:** Kahn's Topo Sort (`07`) | $O(V + E)$ | $O(V)$ | Dependency ordering and DAG cycle check.
- **L909:** DSU / Kruskal's MST (`07`) | $O(\alpha(V))$ / $O(E \log E)$ | $O(V)$ / $O(V{+}E)$ | Dynamic connectivity and sparse MST.

## Triage Practice Drill Reference (L1057)
- **L1057:** Exercise 3 (*P7*): Step 1: Networks/Dependencies; Step 2: Goal B $\to$ B3 (DAG order & cycle check); Step 3: $O(V + E)$; Step 4: **Kahn's Topological Sort** (`Mod.~07`).
