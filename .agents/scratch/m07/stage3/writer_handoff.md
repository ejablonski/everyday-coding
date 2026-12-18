# Stage 3B Writer Handoff: Module 07 (`m07`) — `learning_materials/07.graph_algorithms.tex`

- **Updated Target:** `learning_materials/07.graph_algorithms.tex` (2,867 lines; 9/9 verified `fig:m07_*` figures embedded verbatim; 14/14 verified Section 5 standalone C++23 listings embedded verbatim + 1 short Section 1.2 illustrative snippet without `#include`; 19 `\idxterm` entries; 14 pen-and-paper exercises across all 6 modes; 2026-12-18 Version History row appended; all 7 prior historical rows untouched).
- **Hygiene Pre-Check:** 0 old `fig:graph-*` references, 0 non-ASCII characters, 0 raw Markdown tokens, 0 platform names, 0 interactivity wording violations in visible prose. (`pdflatex` not run in `learning_materials/`; Stage 4 handles compilation & visual inspection.)

---

## Clean-Slate Rewritten Sections (Rule 5)

All 7 sections in the Revision Brief's Clean-Slate Rewrite Scope were discarded and authored fresh from a blank whiteboard:
1. **Section 2.1 (BFS):** Pebble-in-a-pond / flooding-water mental model, DFS corridor failure, FIFO monotonicity invariant, enqueue-time vs. pop-time marking diamond trap, Handshaking Lemma $O(V + E)$ proof, `parent[]` path reconstruction, and 6-node trace with `parent[]` backtracking.
2. **Section 2.2 (DFS & Cycle Detection):** Cave-and-spool-of-thread mental model, 4-node recursive trace, undirected `v != parent` simple-graph & full-forest preconditions + DSU link, discovering 3-color (White/Gray/Black) DFS from the directed diamond failure, Black-to-Gray impossibility converse proof, relocated Exercise 2, and upgraded 5-node Exercise 3.
3. **Section 2.3 (Connected Components & Grid Flood Fill):** Disconnected archipelago motivation, outer component loop, undirected precondition + stack-safe iterative DFS link, local `notationbox` ($R, C, (r,c), \Delta r, \Delta c, (nr, nc)$), 4-dir vs. 8-dir & bounds/mutation traps, and the `00A` False Friend `watchoutbox` (4-dir Grid Search vs. right/down Grid DP in `\modlink{m06}{Module~06}`).
4. **Sections 2.7 & 2.8 (Split DSU and MST/Kruskal):**
   - *Section 2.7 (DSU):* Built from scratch: naive `comp[]` $\to$ parent-pointer tree $\to$ $O(V)$ chain $\to$ Union by Size (`size_` + `component_size`) & Rank contrast + Path Compression $\to$ two-paragraph $\alpha(V)$ callout with $A(4,2) = 2^{65536} - 3$.
   - *Section 2.8 (MST & Kruskal):* Plain-English cut $(S, V \setminus S)$ definition, 3-sentence exchange-argument proof of the MST Cut Property, $O(V + E \log E)$ complexity justification, 4-node trace, and Prim's $O(V^2)$ dense-graph contrast callout.
5. **Sections 2.9 & 2.10 (Split Bellman-Ford and Floyd-Warshall):**
   - *Section 2.9 (Bellman-Ford):* Currency arbitrage `-log` derivation, DP-over-hop-count intuition, "reachable from $s$" precision, virtual super-source (`dist[i] = 0`) global negative-cycle check, and underflow clamping explanation.
   - *Section 2.10 (Floyd-Warshall):* Layover-hub $k = 0 \dots V-1$ derivation, explicit 3-part matrix initialization, compact 3-node matrix evolution trace ($k = 0, 1, 2$), $k$-innermost counterexample, and `dist[i][i] < 0` negative-cycle detection + clamping.
6. **Section 3 (Key Algorithmic Patterns):** Rebuilt into a full 6-subsection modeling playbook: Why Naive Exploration Fails (3.1), Implicit & State-Space / Layered Graphs (3.2, `fig:m07_layered_graph`), Multi-Source BFS (3.3, $3 \times 4$ multi-fire grid trace), 0-1 BFS via `std::deque` (3.4, `fig:m07_01bfs_deque`), DAG Shortest/Longest Path via Topo DP (3.5, 4-node negative-weight trace), and Graph Reversal & `parent[]` Path Reconstruction (3.6).
7. **Section 4 (Worked Examples):** Replaced all 5 mechanical/filler examples with 5 cold-start examples featuring a **Solver's Monologue** before every trace: Warehouse Robot 2D Grid BFS + Path Reconstruction (4.1), Build-System Deadlock via Kahn's (4.2), Cloud Router Latency via Dijkstra with fast 2-hop detour, re-relaxations, stale discards & `parent[]` (4.3), Streaming Fiber Links via Union-by-Size DSU (4.4), and Toll Highway with $K = 1$ Free Pass via Layered Dijkstra (4.5).

---

## Revision Brief Checklist Mapping (`[B1]`–`[B6]`, `[M1]`–`[M14]`, `[E1]`–`[E4]`)

### Blockers
- **`[B1]` Multi-Source BFS:** Added full pattern + $3 \times 4$ multi-fire grid trace in Section 3.3 and embedded verbatim Listing 2 (`multi_source_bfs`) in Section 5.2 with mentor commentary.
- **`[B2]` Implicit & State-Space / Layered Graphs:** Introduced implicit graphs in Section 1.2; built full State-Space / Layered Graph pattern in Section 3.2 with verbatim `fig:m07_layered_graph`, worked Example 4.5, and verbatim Listing 9 (`shortest_path_with_k_skips`) in Section 5.9.
- **`[B3]` Dijkstra Prose-to-Code Bridge:** Added explicit finalized-set ("locked") vs. lazy-deletion comparison inside Section 2.5's `watchoutbox` and echoed it in Section 5.8's "Read the Tricky Lines" commentary.
- **`[B4]` Example 4.3 Unweighted Dijkstra Fix:** Replaced with 5-router Cloud Router Latency example having varying positive weights (`1..10`), 2-hop detour beating 1-hop direct link, two edge re-relaxations, two stale heap discards, and `parent[]` path reconstruction.
- **`[B5]` Signed Integer Underflow UB in Bellman-Ford & Floyd-Warshall:** Embedded verbatim Listings 13 & 14 (`std::max(-INF, ...)` / `std::max(-inf, ...)` clamping and `dist[i][i] < 0` check) and documented the underflow hazard and clamping in Sections 2.9, 2.10, 5.13, and 5.14.
- **`[B6]` Parameterized `inf` in Floyd-Warshall:** Embedded verbatim Listing 14 with defaulted `inf = INT64_MAX / 2` and documented the 3-part matrix initialization in Section 2.10 and Section 5.14.

### Majors
- **`[M1]` Section 1 Foundations & Representations:** Rewrote `overviewbox` with curiosity hook; opened Section 1 with Euler's 1736 Seven Bridges of Königsberg; glossed *simple graph* & *walk*; tightened *simple cycle* definition; gave **Trees as Special Graphs** a dedicated whiteboard arc + `\modlink{m15}`; added party-handshake origin, odd-degree corollary, and self-loop note; expanded Section 1.2 with decision monologue, directed vs. undirected C++ push snippet, and implicit graphs.
- **`[M2]` Section 2.1 BFS:** Clean-slate rewritten (see above); relocated Exercise 2 to the end of Section 2.2.
- **`[M3]` Section 2.2 DFS & Cycle Detection:** Clean-slate rewritten (see above); upgraded Exercise 3 to a 5-node digraph with both a safe cross-edge (`2 -> 3` to Black) and a separate back-edge cycle (`4 -> 2` to Gray).
- **`[M4]` Section 2.3 Connected Components & Grid Flood Fill:** Clean-slate rewritten (see above); added local `notationbox`, undirected precondition, stack-safe iterative DFS note, and `00A` False Friend `watchoutbox` (`\modlink{m06}`).
- **`[M5]` Section 2.4 Topological Sort & Kahn's:** Added getting-dressed/build hook, "peel off zero blockers" discovery, 2-sentence converse proof for $|\text{order}| < |V| \iff$ cycle, 3-sentence DFS reverse-post-order remark, promoted min-heap lex-smallest variant ($O(V \log V + E)$) into prose, and replaced Practice Sheet Exercise 12 with Kahn's level-by-level minimum parallel semesters twist.
- **`[M6]` Section 2.5 Dijkstra:** Added 1959 café story + burning-fuse mental model, tightened 3-step inductive contradiction proof, explained lazy deletion in prose, justified $O((V+E)\log V)$ via $|E| \le |V|^2$ and $O(V+E)$ auxiliary space, and upgraded Exercise 5 to the diagnostic negative-edge twist (locked Dijkstra accidentally succeeds vs. fails on 1 weight tweak).
- **`[M7]` Section 2.6 Bipartite 2-Coloring:** Added rival-diplomats banquet hook, domino propagation + disconnected outer loop, 2-sentence LCA converse proof of Odd-Cycle Theorem, and disguised bipartite clues.
- **`[M8]` Split DSU & MST/Kruskal:** Split into Sections 2.7 and 2.8; aligned prose & Example 4.4 with Listing 11's Union by Size (`size_` + `component_size`); split $\alpha(V)$ callout into two crisp paragraphs; proved MST Cut Property via 3-sentence exchange argument; justified $O(V + E \log E)$; embedded verbatim Listings 11 & 12 (with `vertex_count <= 0` $\to$ `std::nullopt` and standalone-TU mentor note).
- **`[M9]` Split Bellman-Ford & Floyd-Warshall:** Split into Sections 2.9 and 2.10 with arbitrage `-log` derivation, virtual super-source global check, layover-hub $k$ derivation, 3-node matrix trace ($k = 0, 1, 2$), and `dist[i][i] < 0` check.
- **`[M10]` Section 3 Patterns:** Clean-slate rebuilt into 6-subsection modeling playbook.
- **`[M11]` Section 4 Worked Examples:** Clean-slate rewritten (5 cold-start examples with Solver's Monologue; removed legacy `\vspace{-4pt}` / cramped `itemsep`; fixed Ex 4.4 "starts as a tree" wording).
- **`[M12]` Section 5 C++23 Implementations:** Renamed `\section{C++23 Implementations}`; embedded all 14 verified listings verbatim with "Read the Tricky Lines" mentor commentary beneath every listing, explicit recursion call-stack warning in Listing 6, and `this auto& self` note.
- **`[M13]` Diagrams:** Embedded all 9 verified `fig:m07_*` figures verbatim from `stage3/diagrams.tex` (zero old `fig:graph-*` references).
- **`[M14]` Preamble, Typography, `\modlink`, `\idxterm`, Sections 6–8 & Practice Sheet:** Synced canonical preamble (`headheight=22pt`, `\arraystretch{1.32}`, `\providecommand{\modlink}`, `\whybeat`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` in `notationbox`, `hyperref` last, `lstset` tokens); removed TOC/Sec 4 spacing crushes; added `\modlink{m05}`, `\modlink{m06}`, `\modlink{m14}`, `\modlink{m15}`; added 30-Second Cold-Read Dialogue & `\Needspace*{10\baselineskip}` in Section 6; clarified Aux. Space & standardized $|V| \le 500$ vs. $|V| \le 400$ in Section 7; expanded Glossary & `\idxterm` (19 entries); added wildcard bucketing note in Sol 9(1), `(processing edges in the listed order)` in Ex 10, `\mbox{\texttt{edges\_used == V - 1}}` in Ex 13, and $\Theta(M \cdot N)$ tight-bound gloss in Ex 14(2).

### Expansions
- **`[E1]` 0-1 BFS (`std::deque`):** Added Section 3.4, verbatim `fig:m07_01bfs_deque`, and verbatim Listing 3 (`zero_one_bfs`) in Section 5.3.
- **`[E2]` DAG Shortest/Longest Path (Topo DP):** Added Section 3.5 with 4-node negative-weight trace and verbatim Listing 7 (`dag_shortest_path`) in Section 5.7.
- **`[E3]` Prim's MST Contrast:** Added dedicated Kruskal vs. Prim's comparison `calloutbox` in Section 2.8 and Prim's dense-array row in Section 7.
- **`[E4]` Currency Arbitrage `-log` & Virtual Super-Source:** Added 6-line `-log` derivation and global `dist[i] = 0` super-source technique in Section 2.9 (matching Listing 13's comment).

---

## New / Modified Numerical Traces & Exercises for Stage-4 Python Verification

Stage 4 (`Scholar`) should independently verify every new or modified numerical calculation below via Python:
1. **Section 2.1 BFS Path Reconstruction:** Undirected 6-node graph (`0-1, 0-2, 1-3, 2-4, 3-5, 4-5`), source `0`: `dist = [0, 1, 1, 2, 2, 3]`, `parent = [-1, 0, 0, 1, 2, 3]`, reconstructed path `0 -> 1 -> 3 -> 5`.
2. **Section 2.2 4-Node Recursive DFS Trace:** Undirected (`0-1, 1-2, 0-3`, sorted neighbors), source `0`: visit order `0, 1, 2, 3`.
3. **Exercise 3 (Upgraded 5-Node Digraph):** `0 -> {1, 2}, 1 -> {3}, 2 -> {3, 4}, 3 -> {}, 4 -> {2}` from `0`: safe cross-edge to Black is `2 -> 3`; back-edge to Gray is `4 -> 2` (cycle `2 -> 4 -> 2`).
4. **Exercise 5 (Upgraded Dijkstra Negative-Edge Twist):** `A -> B (5), A -> C (2), C -> B (-4)`: locked Dijkstra from `A` pops `C (2)` first, relaxes `B` to `-2` (matches true distance `-2`). Changing `w(A, C)` to `6`: locked Dijkstra pops `B (5)` first (wrong `5`), true distance is `6 - 4 = 2`.
5. **Section 2.10 Floyd-Warshall 3-Node Matrix Trace:** Edges `0->1 (4), 0->2 (11), 1->0 (6), 1->2 (2), 2->0 (3)`:
   - Init: `[[0,4,11],[6,0,2],[3,INF,0]]`
   - After `k=0`: `d[2][1] = 7`
   - After `k=1`: `d[0][2] = 6`
   - After `k=2`: `d[1][0] = 5`
   - Final: `[[0,4,6],[5,0,2],[3,7,0]]`, all diagonals `0`.
6. **Section 3.3 Multi-Source BFS $3 \times 4$ Grid Trace:** Fires at `(0,0)` and `(2,3)`, wall at `(1,1)`: distances `[[0,1,2,2],[1,X,2,1],[2,2,1,0]]`.
7. **Section 3.5 DAG Topo DP 4-Node Trace:** `0->1 (3), 0->2 (5), 1->2 (-4), 2->3 (2)` from `0`: topo `[0, 1, 2, 3]`, `dist = [0, 3, -1, 1]`.
8. **Example 4.1 ($3 \times 4$ Warehouse Grid BFS):** Walls at `(0,2), (1,0), (2,2)`, start `(0,0)`, target `(2,3)`: `dist = [[0,1,X,5],[X,2,3,4],[4,3,X,5]]`, min steps `5`, path `(0,0)->(0,1)->(1,1)->(1,2)->(1,3)->(2,3)`.
9. **Example 4.3 (Cloud Router Dijkstra + Path Reconstruction):** `0->1 (10), 0->2 (2), 2->1 (3), 2->3 (9), 1->3 (1), 3->4 (4)` from `0`: `dist = [0, 5, 2, 6, 10]`, `parent = [-1, 2, 0, 1, 3]`, stale pops `(10, 1)` and `(11, 3)`, path `0 -> 2 -> 1 -> 3 -> 4` (cost `10`).
10. **Example 4.4 (Union-by-Size DSU):** Edges `(0,1), (1,2), (2,3), (3,1)` on `0..3`: sizes grow `1 -> 2 -> 3 -> 4` at root `0`, components `4 -> 3 -> 2 -> 1`, `(3,1)` flagged redundant.
11. **Example 4.5 (Layered State-Space Dijkstra, $K = 1$):** `0->1 (2), 1->3 (10), 0->2 (5), 2->3 (4)`, start `0`, target `3`, $K = 1$: optimal cost `2` via `0->1` (pay `2`) + `1->3` (skip `0`); beats naive first-edge skip (`4`) and unskipped shortest path (`9`).
12. **Exercise 12 (Upgraded Kahn's Parallel Semesters):** DAG `0->1, 0->2, 1->3, 2->3, 3->4`: waves `{0}`, `{1, 2}`, `{3}`, `{4}` $\implies$ `4` semesters.

---

## Pending `00.problem_solving_guide.tex` Sync Queue Rows (For Phase E5.2)

Append these 4 rows to the Pending Sync Queue for `learning_materials/00.problem_solving_guide.tex`:
1. **Multi-Source BFS ($O(V + E)$):** *"Nearest exit, spreading fire, or simultaneous distance from $K$ starting sources"* $\to$ Seed all $K$ sources at `dist = 0` in one FIFO queue $\to$ `\modlink{m07}{Module~07}` (Sec 3.3, Listing 2).
2. **0-1 BFS via `std::deque` ($O(V + E)$):** *"Shortest path where every edge weight is strictly $0$ or $1$ (free moves vs. cost-1 actions)"* $\to$ `push_front` on $w = 0$, `push_back` on $w = 1$ $\to$ `\modlink{m07}{Module~07}` (Sec 3.4, Listing 3).
3. **State-Space / Layered Graph BFS & Dijkstra (`(vertex, state)`):** *"Shortest path with a small budget $K$ (free coupons, wall breaks, keys collected)"* $\to$ Expand each node into $(u, k)$ layers and run unmodified BFS/Dijkstra $\to$ `\modlink{m07}{Module~07}` (Sec 3.2, Listing 9).
4. **DAG Shortest / Longest Path via Topological Order ($O(V + E)$):** *"Shortest or longest (critical) path on a weighted acyclic directed graph, even with negative weights"* $\to$ Relax outgoing edges once in Kahn's topological order $\to$ `\modlink{m07}{Module~07}` (Sec 3.5, Listing 7).
