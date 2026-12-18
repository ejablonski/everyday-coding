# Stage 3A Diagram Inspection Report — Module 07 (`m07`)

- **Output Source File:** `.agents/scratch/m07/stage3/diagrams.tex`
- **TikZ Libraries Required:** `\usetikzlibrary{arrows.meta,positioning,decorations.pathreplacing}` (100% synced with `canonical_preamble.tex` and `complete_study_guide.tex`; zero custom macros or extra libraries added)
- **Compilation & Visual Inspection:** Standalone build against `canonical_preamble.tex` via `pdflatex -interaction=nonstopmode` (0 errors, 9/9 pages rendered at 150 DPI via `pdftoppm` and visually inspected; 1 polish iteration completed on Figures 4, 8, and 9; all temporary test files and PNGs deleted).

---

## Visual Inspection Checklist & Placement Guidance (All 9 Figures)

| # | New Label (Legacy Label) | Target Section / Placement | Fixes / Authoring Summary | Visual Inspection Status |
|---|---|---|---|---|
| 1 | `fig:m07_repr` *(was `fig:graph-repr`)* | **Section 1.2** (Graph Representations), `[!htb]` | Renamed label to `fig:m07_*`; tightened float placement to `[!htb]` so it pairs cleanly with representation prose. | **PASS** — Zero collisions; crisp 4-card alignment within `0..15.4cm`. |
| 2 | `fig:m07_bfs_wave` *(was `fig:graph-bfs-wave`)* | **Section 2.1** (BFS), `[!htb]` | Renamed label; added opaque white pill (`fill=white, inner sep=1.2pt`) and adjusted anchors on `Ring 1/2/3` labels so dashed rings no longer clip text. | **PASS** — Ring labels completely legible with zero dashed-line clipping. |
| 3 | `fig:m07_dfs_3color` *(was `fig:graph-dfs-3color`)* | **Section 2.2** (DFS & Cycle Detection), `[!htb]` | Renamed label; tightened float placement to `[!htb]` so it stays inside Section 2.2. | **PASS** — Zero collisions across Case 1 (back-edge), Case 2 (diamond DAG), and right trace panel. |
| 4 | `fig:m07_kahn_dag` *(was `fig:graph-kahn-dag`)* | **Section 2.4** (Topological Sort & Kahn's), `[!htb]` | Renamed label; shifted `N0..N4` horizontally/vertically and lowered divider (`y = 0.20`) so `deg^- = 1` above node `1` clears `DAG Topology:` and `deg^- = 1` below node `2` clears the divider cleanly. | **PASS** (verified after Iteration 2 polish) — Generous clearance on all labels and dividers. |
| 5 | `fig:m07_dijkstra_relax` *(was `fig:graph-dijkstra-relax`)* | **Section 2.5** (Dijkstra's Algorithm), `[!htb]` | Renamed label; tightened placement to `[!htb]`; verified all edge labels and card text. | **PASS** — Zero collisions; clean relaxation and lazy-deletion cards. |
| 6 | `fig:m07_bipartite` *(was `fig:graph-bipartite`)* | **Section 2.6** (Bipartite 2-Coloring), `[!htb]` | Renamed label; widened Case B `T1`/`T2` horizontal spacing (`9.15` to `13.85`) and increased `below=6pt` offset on `CONFLICT: Color(1) == Color(2)`. | **PASS** — Conflict label clears both node rims and step-by-step text below. |
| 7 | `fig:m07_dsu_compress` *(was `fig:graph-dsu-compress`)* | **Section 2.7** (DSU subsection), `[!htb]` | Renamed label; standardized `N` $\to$ `V` in left panel header (`Depth O(V)`) and caption (`O(\alpha(V))`); updated center header to `Path Compression + Size/Rank` for parity with Listing 11. | **PASS** — Clean 3-panel flow; consistent `V` notation throughout. |
| 8 | `fig:m07_01bfs_deque` *(NEW — `[E1]`)* | **Section 3** (0-1 BFS Pattern), `[!htb]` | Authored 2-panel canonical diagram: left panel shows popped vertex $u$ ($\text{dist} = d$) relaxing $w = 0$ neighbor $v_0$ and $w = 1$ neighbor $v_1$; right panel shows sorted `std::deque` $[d, d, d, d+1, d+1]$ with `push_front(v_0)`, `pop_front(u)`, and `push_back(v_1)`. | **PASS** (verified after Iteration 2 polish: shortened right-panel header and shifted deque strip right so `pop_front(u)` clears cell `D1`). |
| 9 | `fig:m07_layered_graph` *(NEW — `[B2]`)* | **Section 3** (State-Space / Layered Graph Pattern), `[!htb]` | Authored 2-panel canonical diagram: left panel shows 3-node graph ($0 \xrightarrow{10} 1 \xrightarrow{3} 2$) with $K = 1$ free skip; right panel expands into Layer $k = 0$ (coupon unused) and Layer $k = 1$ (coupon spent) with cross-layer $w = 0$ skip edges and highlighted optimal path $(0,0) \xrightarrow{0} (1,1) \xrightarrow{3} (2,1)$ (cost $3$). | **PASS** (verified after Iteration 2 polish: shortened right-panel header and tightened 2-line summary box so it fits with clean margins). |

---

## Global Hygiene Verification

- **Module-Prefixed Labels:** All 9 labels use `\label{fig:m07_...}` (zero unprefixed `fig:graph-*` labels remain).
- **No Double-Scaling:** Every diagram is authored natively within `0..15.4cm` (`\textwidth \approx 16.7\text{cm}` on A4 with `0.85in` margins); zero `\resizebox` or `scale=` stacking.
- **Canonical Color Discipline:** Uses only `canonical_preamble.tex` colors (`primaryblue`, `accentteal`, `accentamber`, `codegreen`, `codebg`, `codeframe`, `codegray`, `codeink`, and `red!70!black` strictly for cycle/conflict states in Figures 3 and 6).
- **Zero Interactivity Wording:** All captions and labels are 100% print-native.
- **Placement Hints for `prose-writer`:** Update all `\ref{fig:graph-...}` references in `07.graph_algorithms.tex` to the new `\ref{fig:m07_...}` labels, and reference `\ref{fig:m07_01bfs_deque}` and `\ref{fig:m07_layered_graph}` directly in the Section 3 0-1 BFS and State-Space / Layered Graph subsections.
