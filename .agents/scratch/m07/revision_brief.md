# Stage 2 Editorial Revision Brief: Module 07 (`m07`) — `learning_materials/07.graph_algorithms.tex`

- **Deliverable:** E3.1 (`learning_materials/07.graph_algorithms.tex`)
- **Baseline Pages:** 39 pages (0 errors, 1 `fancyhdr` headheight warning)
- **Stage 3A Specialists Required:**
  - **C++ Work Needed:** `YES` (`cpp-engineer` — Template S3-A1)
  - **Diagram Work Needed:** `YES` (`diagram-artist` — Template S3-A2)
- **Pre-Rewrite Python Audit:** 14/14 existing suites verified (`pre_python_audit.md`); Item 6 experimentally confirmed `[B3]` (Dijkstra finalized-set vs. lazy-deletion Prose-to-Code disconnect).
- **Precedence & Charter Note:** Every `[BLOCKER]` and `[MAJOR]` across all 5 reviewers is accepted. All 4 high-value `[EXPANSION]` proposals (`[E1]`–`[E4]`) are accepted under Rule 4 (zero numeric page/subsection caps). Zero interactivity wording violations exist; preserve strict print-native prose and platform-agnostic naming throughout.

---

## Clean-Slate Rewrite Scope (Rule 5 — For Stage 3B `prose-writer`)

Preserve the canonical LaTeX shell, color palette, `tcolorbox` hierarchy, Front Matter + 9 Numbered Core Sections + 3 Unnumbered Back-Matter Sections, verified diagrams (`stage3/diagrams.tex`), verified C++23 listings (`stage3/sec5_code.tex`), and immutable historical Version History rows. **Discard legacy prose and write fresh from a clean whiteboard** in all of the following sections:

1. **Section 2.1 (BFS):** Full whiteboard arc (pebble-in-a-pond / flooding-water mental model, DFS corridor failure, enqueue-time marking invariant, Handshaking Lemma $O(V+E)$ proof, `parent[]` path reconstruction).
2. **Section 2.2 (DFS & Cycle Detection):** Cave-and-spool-of-thread intuition, discovering why naive `visited` breaks on undirected parent bounce and directed diamonds so the reader *invents* 3-color (White/Gray/Black) DFS, 4-node recursive DFS trace, converse proof for Black-to-Gray impossibility, relocated Exercise 2, and upgraded Exercise 3.
3. **Section 2.3 (Connected Components & Grid Flood Fill):** Full whiteboard arc for disconnected graphs, outer component loop, local `notationbox` ($\Delta r, \Delta c, R, C, nr, nc$), 4-dir vs. 8-dir, and the `00A` False Friend `watchoutbox` (4-dir grid BFS/Dijkstra vs. right/down Grid DP in `\modlink{m06}{Module~06}`).
4. **Section 2.6–2.7 Split — DSU & MST/Kruskal (two dedicated subsections):**
   - *DSU:* Build from naive `comp[]` $\to$ parent tree $\to$ watch $O(N)$ chain degenerate $\to$ Union by Size + Path Compression $\to$ $\alpha(V)$ (with Rank vs. Size clarified and Ackermann paragraph split cleanly).
   - *MST & Kruskal:* Plain-English cut $(C_u, V \setminus C_u)$ definition, 3-sentence exchange-argument proof of the Cut Property, $O(V + E \log E)$ justification, and Prim's $O(V^2)$ dense-graph contrast callout.
5. **Section 2.8–2.9 Split — Bellman-Ford & Floyd-Warshall (two dedicated subsections):**
   - *Bellman-Ford:* Currency arbitrage (`-log` multiplicative-to-additive derivation), DP-over-hop-count intuition, "reachable from $s$" precision, and virtual super-source (`dist[i] = 0`) global negative-cycle check.
   - *Floyd-Warshall:* Layover-hub $k = 0 \dots V-1$ whiteboard derivation, explicit 3-part matrix initialization, compact **3-node matrix evolution trace ($k = 0, 1, 2$)**, no-negative-cycle precondition, and `dist[i][i] < 0` negative-cycle detection.
6. **Section 3 (Key Algorithmic Patterns):** Replace the 44-line stub with a full **Graph Modeling & Problem-Solving Patterns** playbook: (1) Implicit & State-Space / Layered Graphs (`(vertex, state)`), (2) Multi-Source BFS, (3) 0-1 BFS (`std::deque`), (4) DAG Shortest/Longest Path (Topo DP), (5) Graph Reversal (many-to-one shortest paths), and (6) Path Reconstruction (`parent[]`).
7. **Section 4 (Worked Examples):** Scrap all 5 mechanical/filler examples (especially unweighted Example 4.3 and duplicate $C_4$ Example 4.5); author 5–6 cold-start worked examples with genuine solver inner monologue before every trace.

---

## Master Numbered Worklist

### Blockers (`[B1]`–`[B6]`)
- **`[B1]` Multi-Source BFS Missing From Text & Code:** Listed in Section 6 and tested in Practice Sheet Exercise 11, yet never taught in Sections 1–5. Add a full Multi-Source BFS whiteboard pattern + concrete multi-fire grid trace in Section 3 and a standalone C++23 listing (`multi_source_bfs`) in Section 5.
- **`[B2]` Implicit & State-Space / Layered Graphs Missing:** Word-ladder implicit graphs appear in Section 6 / Ex 9(1), and layered `(vertex, k)` state-space graphs are a core Cold-Problem archetype, yet neither is taught. Teach implicit graphs in Section 1.2, build a full **State-Space / Layered Graph Modeling** pattern in Section 3 (with `fig:m07_layered_graph`), and add a standalone C++23 listing (`shortest_path_with_k_skips` or `layered_dijkstra`) in Section 5.
- **`[B3]` Dijkstra Prose-to-Code Disconnect (Confirmed in Python):** Prose, Watch Out box, and Ex 5 teach finalized-set ("locked") Dijkstra failing on $A\to B(3), A\to C(5), C\to B(-4)$ (returns `3`), whereas Listing 6 uses lazy deletion (`if (d > dist[u]) continue;`), which silently re-relaxes $B$ and returns `1` on 3 nodes. Explicitly bridge finalized-set vs. lazy-deletion Dijkstra in Section 2.5 and Section 5: show why finalized-set returns the wrong answer immediately on 3 nodes, while lazy deletion only recovers by breaking its single-expansion invariant—causing infinite loops on negative cycles and exponential time on chained negative gadgets.
- **`[B4]` Example 4.3 Unweighted Dijkstra Contradiction:** Legacy Example 4.3 runs Dijkstra on edges all having weight `1`. Scrap and replace with genuinely varying positive weights where a 2-hop fast route beats a 1-hop slow link, triggering both an edge re-relaxation and a stale heap discard (plus `parent[]` path reconstruction).
- **`[B5]` Signed Integer Underflow UB in `bellman_ford` & `floyd_warshall`:** Negative cycles cause signed `int64_t` underflow UB (exponentially doubling in Floyd-Warshall for $n \ge 64$). Clamp negative relaxations with `std::max(-inf, ...)` in both listings, document the no-negative-cycle precondition, and check `dist[i][i] < 0` in Floyd-Warshall.
- **`[B6]` Unparameterized `INF` Sentinel in `floyd_warshall`:** `floyd_warshall` hardcodes `INF = INT64_MAX / 2` internally without matching the caller's sentinel. Add defaulted parameter `std::int64_t inf = std::numeric_limits<std::int64_t>::max() / 2` and document the 3-part matrix initialization (`dist[i][i] = 0`, min edge weight, `inf`).

### Majors (`[M1]`–`[M14]`)
- **`[M1]` Section 1 Foundations & Representations:** Rewrite `overviewbox` with a curiosity hook; open Section 1 with Euler's 1736 Seven Bridges of Königsberg; add Handshaking Lemma party-handshake story, odd-degree corollary, and simple-graph self-loop note; fix *simple cycle* definition (closed walk repeating no vertices except start=end: length $\ge 3$ simple undirected, $\ge 2$ simple directed, $\ge 1$ with self-loops) and gloss *simple graph* / *walk*; give **Trees as Special Graphs** its own mini-arc; expand 1.2 with storage decision monologue, C++ undirected double-push vs. directed single-push snippet, and implicit graphs.
- **`[M2]` Section 2.1 BFS (`[CLEAN-SLATE REWRITE]`):** Full whiteboard arc, Handshaking Lemma $O(V+E)$ proof, enqueue-time marking invariant, `parent[]` path reconstruction, and **move Exercise 2 to the end of Section 2.2** (after DFS is taught).
- **`[M3]` Section 2.2 DFS & Cycle Detection (`[CLEAN-SLATE REWRITE]`):** Cave-and-thread mental model, undirected parent-check simple-graph (no parallel edges) & full-forest preconditions, 3-color DFS discovery, *cross-edge* gloss, Black-to-Gray converse proof sketch, 4-node recursive DFS trace, link undirected cycle check to DSU `unite(u, v) == false`, and upgrade Exercise 3 to a fresh 5-node digraph with both a safe cross-edge and a separate cycle.
- **`[M4]` Section 2.3 Connected Components & Grid Flood Fill (`[CLEAN-SLATE REWRITE]`):** Full whiteboard arc, undirected precondition for `label_connected_components`, local `notationbox` ($\Delta r, \Delta c, R, C, nr, nc$), explicit binding $(nr, nc) = (r + \Delta r[k], c + \Delta c[k])$, 4-dir vs. 8-dir & bounds/mutation traps, and the **`00A` False Friend `watchoutbox`** (4-dir grid BFS/Dijkstra vs. right/down Grid DP in `\modlink{m06}{Module~06}`).
- **`[M5]` Section 2.4 Topological Sort & Kahn's:** Relatable ordering hook, "peel off zero blockers" discovery, 2-sentence converse proof for $|\text{order}| < |V| \iff$ cycle, 3-sentence remark on DFS reverse-post-order topo sort, promote min-heap lex-smallest variant into prose with $O(V \log V + E)$ explanation, and replace Practice Sheet Exercise 12 with a genuine Kahn's twist (e.g., minimum parallel semesters / longest dependency chain via level-by-level Kahn's).
- **`[M6]` Section 2.5 Dijkstra's Algorithm:** 1959 café story + burning-fuse / water-in-pipes mental model, fix 3-step contradiction proof with inductive hypothesis (first settled vertex $u$ with $d[u] > \delta(s, u)$ and edge $(y, x)$ relaxation), explain lazy deletion in prose, justify $O((V+E)\log V)$ via $|E| \le |V|^2 \implies \log_2 |E| \le 2\log_2 |V|$ and $O(V+E)$ auxiliary space, and upgrade Exercise 5 to the sharper diagnostic twist (negative edge where locked Dijkstra accidentally succeeds vs. fails).
- **`[M7]` Section 2.6 Bipartite 2-Coloring:** Rival-factions seating-chart hook, domino propagation & disconnected-component outer loop, 2-sentence converse proof of the Odd-Cycle Theorem (same-color BFS edge closes an odd cycle via $\text{LCA}(u, v)$), and disguised bipartite clues.
- **`[M8]` Split & Rewrite DSU and MST/Kruskal (`[CLEAN-SLATE REWRITE]`):** Split into two dedicated subsections; switch `DisjointSetUnion` in Section 5 from `rank_` to `size_` + `component_size(int x)` and explain Rank vs. Size invariants cleanly (100% Prose-to-Code Parity); split Ackermann callout paragraph into two 3–4 line paragraphs and clarify $A(4,2)$; define graph *cut* $(C_u, V \setminus C_u)$, prove MST Cut Property via 3-sentence exchange argument, justify $O(V + E \log E)$ complexity, and fix `kruskal_mst` to return `std::nullopt` for `vertex_count <= 0` (reusing `DisjointSetUnion` or explaining standalone helper cleanly).
- **`[M9]` Split & Rewrite Bellman-Ford and Floyd-Warshall (`[CLEAN-SLATE REWRITE]`):** Split into two dedicated subsections; Bellman-Ford arbitrage hook (`-log` derivation), DP-over-hops intuition, "reachable from $s$" precision, and virtual super-source global negative-cycle check; Floyd-Warshall layover-hub $k$ derivation, explicit 3-part matrix init, compact **3-node matrix trace ($k = 0, 1, 2$)**, no-negative-cycle precondition, and `dist[i][i] < 0` check.
- **`[M10]` Rebuild Section 3 (Key Algorithmic Patterns) (`[CLEAN-SLATE REWRITE]`):** Full Graph Modeling & Problem-Solving Patterns playbook covering Implicit/State-Space Layered Graphs, Multi-Source BFS, 0-1 BFS (`std::deque`), DAG Shortest/Longest Path (Topo DP), Graph Reversal, and Path Reconstruction (`parent[]`).
- **`[M11]` Rewrite Section 4 (Worked Examples) (`[CLEAN-SLATE REWRITE]`):** 5–6 high-value cold-start worked examples with solver inner monologue (no trivial/duplicate filler; fix Ex 4.4 "starts as a tree" wording).
- **`[M12]` Section 5 C++23 Safety, Call-Stack Warnings & Mentor Commentary:** Rename `\section{C++23 Implementations}`; add explicit call-stack warnings (or iterative `std::stack` alternative) for recursive DFS on $10^5$-node paths; comment C++23 `this auto& self` on first use; add 2–4 line "Read the Tricky Lines" mentor commentary beneath listings; remove unused `#include <algorithm>` in DSU; add standalone C++23 listings for Multi-Source BFS, 0-1 BFS, Path Reconstruction, Layered State-Space Dijkstra, and DAG Topo Shortest Path.
- **`[M13]` TikZ Diagram Fixes, Label Prefixing & 2 New Diagrams (`Diagram Work Needed: YES`):** Fix collisions in Fig 4 (`deg^-`) & Fig 6 (`CONFLICT`), fix ring-clipping in Fig 2, unify `N` $\to$ `V` in Fig 7, rename all 7 labels to `fig:m07_*`, constrain float placement for Fig 1 & Fig 3, and create 2 new verified figures (`fig:m07_01bfs_deque` and `fig:m07_layered_graph`).
- **`[M14]` Typography, Preamble Parity, `\modlink`, `\idxterm`, Glossary & Sections 6–7 Hygiene:** Sync preamble (`headheight=22pt`, `\arraystretch{1.32}`, `\providecommand{\modlink}[2]{#2}`, `\whybeat`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` in `notationbox`, `hyperref` last, `lstset` tokens); remove legacy TOC/Section 4 font/spacing crushes; add `\Needspace*` before Sec 6 table & trace lead-ins; wrap `\mbox{\texttt{edges\_used == V - 1}}` in Ex 13; convert module refs to `\modlink{m05}`, `\modlink{m06}`, `\modlink{m14}`, `\modlink{m15}`; clarify Sec 7 Space as auxiliary working space and standardize matrix RAM ($|V| \le 500$) vs. Floyd-Warshall ($|V| \le 400$); expand Glossary & `\idxterm` (16–19 entries); add "30-Second Cold-Read Dialogue" in Sec 6, wildcard bucketing note in Sol 9(1), edge-order note in Ex 10, and tight-bound gloss for $\Theta(M \cdot N)$ in Ex 14(2).

### Expansions (`[E1]`–`[E4]` — All Accepted)
- **`[E1]` 0-1 BFS (`std::deque`) in $O(V + E)$:** Bridges BFS and Dijkstra for $\{0, 1\}$-weighted graphs; include pattern, `fig:m07_01bfs_deque`, and standalone C++23 listing.
- **`[E2]` DAG Shortest / Longest Path via Topological Order (Topo DP) in $O(V + E)$:** Handles negative weights on DAGs without Bellman-Ford's $O(VE)$; include pattern and standalone C++23 listing.
- **`[E3]` Prim's MST Contrast Callout:** Concise whiteboard comparison contrasting Kruskal (sparse edge lists, $O(V + E \log E)$) vs. Prim's ($O(V^2)$ dense/implicit graphs; "Dijkstra pushing $w(u,v)$ instead of $d[u]+w(u,v)$").
- **`[E4]` Currency Arbitrage `-log` Mini-Derivation & Global Negative-Cycle Virtual Super-Source:** 6-line whiteboard derivation $r_1 r_2 r_3 > 1 \iff \sum (-\log r_i) < 0$ plus initializing all `dist[i] = 0` in Bellman-Ford for global negative-cycle detection.

---

## Stage 3A — C++23 Worklist (For `cpp-engineer`)

Write all verified standalone Section 5 listings to `.agents/scratch/m07/stage3/sec5_code.tex` and test results to `.agents/scratch/m07/stage3/cpp_test_report.md`. Every listing MUST have explicit `#include` headers, zero `using namespace std`, `[[nodiscard]]`, safe sentinels, and pass `g++ -std=c++23 -Wall -Wextra -Werror` + live runtime unit tests in `<external_temp_dir>`:

1. **Listing 1 (`breadth_first_search` + `reconstruct_path`):** Keep/refine unweighted BFS returning distances and predecessor `parent` vector, plus a clean `reconstruct_path(int target, const std::vector<int>& parent)` helper using `std::ranges::reverse`.
2. **Listing 2 (`multi_source_bfs` — `[B1]`):** Standalone Multi-Source BFS taking a list of sources (or 2D grid sources) initialized at `dist = 0` in one FIFO queue.
3. **Listing 3 (`zero_one_bfs` — `[E1]`):** Standalone 0-1 BFS using `std::deque<int>` (`push_front` on weight 0, `push_back` on weight 1) with safe `INF` sentinel.
4. **Listing 4 (`count_grid_islands`):** 4-directional grid flood fill with explicit bounds & mutation/visited handling.
5. **Listing 5 (`label_connected_components` — `[M4]`, `[M12]`):** Undirected graph connected components (use iterative `std::stack` OR provide iterative DFS so $10^5$-node path graphs never stack-overflow, or document recursion depth + show iterative version cleanly!). *Recommendation: implement iterative `std::stack` for `label_connected_components` (or keep recursive with `this auto& self` commented + note iterative alternative); let `cpp-engineer` use clean iterative DFS for `label_connected_components` so it is 100% stack-safe at $V = 10^5$!*
6. **Listing 6 (`has_directed_cycle` — `[M3]`, `[M12]`):** 3-color DFS (`uint8_t` White/Gray/Black) with `this auto& self` commented on first use (plus brief note on recursion stack limit / Kahn's iterative alternative for $10^5$-deep graphs).
7. **Listing 7 (`kahn_topological_sort` + `dag_shortest_path` — `[M5]`, `[E2]`):** Kahn's topological sort (`std::optional<std::vector<int>>`) and a concise `dag_shortest_path` relaxing outgoing edges in topological order (handles negative weights in $O(V+E)$).
8. **Listing 8 (`dijkstra` — `[B3]`, `[M6]`):** Lazy-deletion min-heap Dijkstra (`std::greater<Entry>`) with safe `INF = max() / 2`, `if (d > dist[u]) continue;`, and `parent` reconstruction support.
9. **Listing 9 (`shortest_path_with_k_skips` / Layered Dijkstra — `[B2]`):** Compact State-Space / Layered Graph Dijkstra on `(node, skips_used)` demonstrating how `dist[u][k]` models $K$ free/discounted edges without hacking Dijkstra's core loop.
10. **Listing 10 (`is_bipartite`):** Full-component BFS 2-coloring returning `std::optional<std::vector<int>>` (the 2-coloring if valid).
11. **Listing 11 (`DisjointSetUnion` — `[M8]`, `[M12]`):** Switch from `rank_` to `size_` (`std::vector<int> size_(n, 1)`), expose `component_size(int x)`, remove unused `#include <algorithm>`, keep path compression + union by size.
12. **Listing 12 (`kruskal_mst` — `[M8]`):** Return `std::nullopt` for `vertex_count <= 0` (fixing `[M8]` inconsistency), use clean union-by-size DSU matching Listing 11 (inline or reusing `DisjointSetUnion` cleanly so standalone `--cpp` compiles with 0 warnings).
13. **Listing 13 (`bellman_ford` — `[B5]`, `[E4]`):** Clamp negative relaxations with `std::max(-INF, dist[u] + w)` to eliminate signed underflow UB on negative cycles; support optional global negative-cycle check note.
14. **Listing 14 (`floyd_warshall` — `[B5]`, `[B6]`):** Accept defaulted `std::int64_t inf = std::numeric_limits<std::int64_t>::max() / 2`, clamp relaxed values with `std::max(-inf, dist[i][k] + dist[k][j])` to prevent exponential `INT64_MIN` underflow, and return `bool` (`false` if any `dist[i][i] < 0` negative cycle detected, `true` otherwise).

---

## Stage 3A — Diagram Worklist (For `diagram-artist`)

`Diagram Work Needed: YES`. Write all verified `figure` environments (upgraded existing + 2 new) to `.agents/scratch/m07/stage3/diagrams.tex` and inspection report to `.agents/scratch/m07/stage3/diagram_report.md`. Render every figure at 150 DPI in `<external_temp_dir>` and visually inspect every PNG before deleting temp files:

1. **Upgrade `fig:m07_repr` (formerly `fig:graph-repr`):** Rename label; use `[!htb]` placement so it pairs cleanly instead of floating alone.
2. **Fix `fig:m07_bfs_wave` (formerly `fig:graph-bfs-wave`):** Rename label; add `fill=white, inner sep=1pt` (or shift labels) so dashed rings do not clip `Ring 1 (d = 1)` and `Ring 2 (d = 2)`.
3. **Upgrade `fig:m07_dfs_3color` (formerly `fig:graph-dfs-3color`):** Rename label; tighten placement (`[!htb]`) so it stays inside Section 2.2.
4. **Fix `fig:m07_kahn_dag` (formerly `fig:graph-kahn-dag`):** Rename label; adjust node vertical positions (`y`) and divider so `deg^- = 1` above node `1` clears the `DAG Topology:` title and `deg^- = 1` below node `2` clears the horizontal divider (`>= 4pt` clearance).
5. **Upgrade `fig:m07_dijkstra_relax` (formerly `fig:graph-dijkstra-relax`):** Rename label; verify zero text collisions.
6. **Fix `fig:m07_bipartite` (formerly `fig:graph-bipartite`):** Rename label; widen Case B `T1`/`T2` spacing and increase `below=5pt` offset so `CONFLICT: Color(1) == Color(2)` clears node rims cleanly.
7. **Fix `fig:m07_dsu_compress` (formerly `fig:graph-dsu-compress`):** Rename label; standardize `N` $\to$ `V` in left panel header (`Depth O(V)`) and caption (`O(\alpha(V))`).
8. **NEW `fig:m07_01bfs_deque` (`[E1]`):** Clean canonical diagram illustrating the 0-1 BFS `std::deque` wavefront invariant: popping distance-$d$ node from the front, pushing $w = 0$ neighbors to the **front** (staying at layer $d$) and $w = 1$ neighbors to the **back** (layer $d + 1$).
9. **NEW `fig:m07_layered_graph` (`[B2]`):** Clean canonical 2-layer state-space diagram showing how a 3-node graph with $K = 1$ coupon/wall-break expands into Layer $0$ (`(u, 0)`, coupon unused) and Layer $1$ (`(u, 1)`, coupon spent) with horizontal normal edges and downward zero-cost/discounted cross-layer edges.

---

## Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (For `prose-writer`)

1. Apply all **Clean-Slate Rewrite Scope** sections above and embed `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim for 100% Prose-to-Code & Diagram Parity.
2. Resolve every `[B1]`–`[B6]`, `[M1]`–`[M14]`, and `[E1]`–`[E4]` item cleanly with airy 4–5 rendered PDF line (~60–80 word) paragraphs and zero box fatigue.
3. Verify all 14 pen-and-paper exercises (8 inline + 6 Practice Sheet) span all 6 modes (`Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`), with Exercise 2 relocated after Section 2.2, Exercise 3 upgraded (5-node digraph with safe cross-edge + cycle), Exercise 5 upgraded (diagnostic negative-edge twist), Exercise 10 clarifying `(processing edges in the listed order)`, Exercise 12 replaced with a genuine Kahn's level-by-level / parallel-semesters twist, Exercise 13 wrapping `\mbox{\texttt{edges\_used == V - 1}}`, and Exercise 14(2) glossing $\Theta(M \cdot N)$.
4. Append one concise print-native `2026-12-18` row to the **Version History** table (leave all prior rows untouched).
5. In `.agents/scratch/m07/stage3/writer_handoff.md`, map every `[B#]`/`[M#]`/`[E#]` ID, list all new/modified calculations for Stage-4 Python verification, and emit the 4 `00.problem_solving_guide.tex` Sync Queue rows:
   - Multi-Source BFS ($O(V + E)$)
   - 0-1 BFS via `std::deque` ($O(V + E)$)
   - State-Space / Layered Graph BFS & Dijkstra (`(vertex, state)`)
   - DAG Shortest/Longest Path via Topological Order ($O(V + E)$)
