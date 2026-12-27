# Editorial Triage & Revision Brief — Module 15 (`m15`)

- **Deliverable:** E4.3 — `learning_materials/15.trees_and_bsts.tex`
- **Date:** 2026-12-27
- **Baseline:** 37 pages, 10 numbered sections (non-canonical), 5 figures (4 with visual defects), 5 C++23 listings, 0 `\modlink` calls, 5 `\idxterm` hooks, 0 interactivity / platform violations.
- **Stage 3A Scheduling:**
  - `C++ Work Needed:` **`YES`** (`cpp-engineer` will produce 8 stack-safe, `#include`-complete, ASan/UBSan-verified C++23 listings in `stage3/sec5_code.tex`)
  - `Diagram Work Needed:` **`YES`** (`diagram-artist` will upgrade/fix all 5 existing figures and create 3 new figures — 8 total verified TikZ figures in `stage3/diagrams.tex`)

---

## 1. Deduplicated Defect & Expansion Registry

### Blockers (`[B1]`–`[B9]`)
- **`[B1]` Canonical 9+3 Section Architecture (Visual/Skill):** Consolidate legacy Sections 1–4 into canonical Sections 1–3 (`1. Foundations, Tree Properties, and Binary Tree Shapes`, `2. Traversals, Reconstruction, and Binary Search Trees`, `3. Key Algorithmic Patterns on Trees`) so Worked Examples through Further Reading occupy **Sections 4–9**, followed by the 3 unnumbered Back-Matter sections (`Practice Sheet`, `Solutions`, `Version History`).
- **`[B2]` Module-Prefixed Labels & Compendium Collision Fix (Visual/Skill):** Prefix ALL non-`sol:` labels and matching `\ref` calls with `m15_` (`sec:m15_foundations`, `fig:m15_euler_tour`, etc.), eliminating the 4 active label collisions with `17.computational_geometry.tex` (`sec:foundations`, `sec:patterns`, `sec:summary`, `sec:glossary`).
- **`[B3]` False AVL Asymptotic Height Bound & Undefined $\operatorname{height}(\emptyset)$ (Scholar — Python-Confirmed):** Define $\operatorname{height}(\emptyset) = -1$ in `prereqbox` and Section 1's `notationbox` so $\operatorname{height}(v) = 1 + \max(\operatorname{height}(L), \operatorname{height}(R))$ and AVL balance are well-defined at leaves/1-child nodes. Replace the false bound $h < 1.44 \log_2(N + 2)$ (breaks at $h = 4552$) with $h < \frac{1}{\log_2 \varphi} \log_2(N + 2) - 1.327 \approx 1.4404 \log_2(N + 2) - 1.327$ (noting $h < 1.441 \log_2(N + 2)$ as a clean upper bound) and Red-Black $h \le 2\log_2(N + 1) - 1 < 2\log_2(N + 1)$.
- **`[B4]` Untaught Binary Tree Reconstruction (Human + Naive + Scholar + Programmer):** Binary Tree Reconstruction (Pre+In, Post+In, Pre+Post ambiguity, and $O(N)$ hash-map index lookup) is tested in Example 5.5, Exercise 12, and Sections 7–8 tables, yet never taught or coded. Add dedicated **Subsection 2.2** (inductive uniqueness proof for distinct keys, why duplicates break uniqueness, why Pre+Post requires a full binary tree, $O(N^2) \to O(N)$ expected hash-map optimization), diagram `fig:m15_tree_reconstruct`, and a Section 5 C++23 listing.
- **`[B5]` `BinaryLifting` Constructor & Query OOB/Unreachable UB (Programmer):** Fix `BinaryLifting` so invalid `root` is validated *before* setting `n_` (leaving `n_ = 0` on invalid/empty input), initialize `depth_.assign(n_, -1)` (`depth_[root] = 0`) instead of `std::vector<bool>`, and guard invalid/unreachable vertices in `kth_ancestor`, `lca`, and `distance`.
- **`[B6]` Solution 14 `std::multiset` Unguarded Erase UB (Programmer):** Replace `ms.erase(ms.find(p))` with the guarded idiom `if (auto it = ms.find(p); it != ms.end()) ms.erase(it);` in both Solution 14 and a new Section 5 STL Ordered Set/Multiset utility listing.
- **`[B7]` Exercise 7 "Two Bugs" Contradiction (Human + Naive + Scholar + Programmer):** Exercise 7 is titled "Two Bugs in a BST Validator" yet contains only one bug (`INT_MIN`/`INT_MAX` sentinel collision). Inject a genuine second bug (e.g., non-strict `<` / `>` missing duplicate keys, or passing parent's `hi` instead of `v->key` into the left recursive call) and document both bugs with isolated minimal counterexamples in Solution 7.
- **`[B8]` Prose-to-Code Disconnect: `up[v][k]` vs. `up_[k][v]` (Naive + Programmer):** Explicitly bridge mathematical `up[v][k]` (Sections 3–4, diagrams, exercises) to cache-friendly transposed `up_[k][v]` in Section 5 Listing 4 with a crisp 3-line bridge + tiny $2 \times 3$ memory-layout explanation and code comment showing how flipping `(v, k)` to `(k, v)` rewrites `up_[k][v] = up_[k - 1][up_[k - 1][v]]`.
- **`[B9]` Prose-to-Code Disconnect: Iterative Post-Order State Machine (Naive + Human):** Unify the flag name (`expanded`, removing `visited_children`) and add a concrete 3-node (`1(2, 3)`) LIFO stack trace in Subsection 2.1 explaining why pushing `(node, true)`, then `(right, false)`, then `(left, false)` yields Left $\to$ Right $\to$ Node.

### Majors (`[M1]`–`[M18]`)
- **`[M1]` Anti-Formulaic Cadence & Box-Fatigue Cure (Human + Visual):** Break the mechanical `\painbeat -> \ahabeat -> formulabox -> watchoutbox -> tryitbox` march; weave human narrative bridges between every box, distribute exercises near the concepts they test (never stacking 2–3 cards flush), and keep every prose paragraph to 4–5 rendered PDF lines (~60–80 words).
- **`[M2]` Clean-Slate Rewrites of Dry / Crammed Sections (Human — 8 `[CLEAN-SLATE REWRITE]` Targets):** Freely discard and rewrite fresh from a blank whiteboard: Section 1/1.1 (cable-network puzzle + full 3-way equivalence proof), Section 1.3 (balanced $20$ vs. skewed $10^6$ stakes + exact intermediate height algebra & floor/ceiling gloss), Section 2.1 (perimeter walk + 4-way side-by-side trace on one 5-node tree + NLR/LNR/LRN spelled out), Section 3.1 (knotted-rope mental model + visual-guided Case 1/2 proof with explicit no-bypass & simple-path justifications), Section 3.2 (upside-down $\wedge$ Tree DP monologue + edge-weight vs. node-weight max path sum), Section 2.3–2.5 (signpost BST mental model, Hibbard deletion proof, rotations, AVL/RB intuition), and Section 4 Worked Examples (fresh trees, zero recycling of Figures 2–4, narrated cold-start inner monologue).
- **`[M3]` Unrooted vs. Rooted Leaf Reconciliation & Full-Tree Preconditions (Naive + Scholar):** Explicitly contrast unrooted leaves (degree $1$, valid for $N \ge 2$) vs. rooted leaves ($0$ children, even if root has $1$ child) in Section 1.2 and Glossary; state the $N \ge 1$ (odd $N = 2I + 1$) precondition on Full Binary Tree bounds ($L = I + 1$, $H \le (N - 1)/2$).
- **`[M4]` Euler Tour Parity, Length-$2N$ Path Cancellation & Module 16 Bridge (Human + Naive + Programmer + Scholar):** Fix Line 496's off-by-one prose (`tout[v] = timer - 1` + 1-node check $[0, 0]$ + `flat_nodes.size()` bridge), promote the length-$2N$ entry/exit (`+w`/`-w` cancellation) tour out of a parenthetical warning into a clear traced walkthrough + 3-row Euler Tour comparison table (length-$N$ subtree, length-$2N$ root-path, length-$(2N-1)$ RMQ-LCA), and include the explicit Consumer index-mapping bridge (`tin[v]` point update, `[tin[v], tout[v]]` range query) referencing `\modlink{m16}{Module~16}`.
- **`[M5]` Stack-Safe C++23 Conversions & Code Hardening (Naive + Programmer):**
  - Convert `EulerTour` to stack-safe iterative two-phase DFS `(u, p, entered)` + guard `weights.size() != adj.size()`.
  - Convert `diameter_tree_dp` to stack-safe iterative reverse-BFS post-order; add weighted ($w \ge 0$) Two-BFS (`diameter_two_bfs_weighted`) with clean structured bindings (zero unused variables).
  - Add stack-safe `max_node_path_sum` (`best = std::numeric_limits<std::int64_t>::min()`, clamping negative child gains to `0`) fulfilling `00A` L810.
  - Fix `bst_erase` move-from-owned-child hazard (`auto child = std::move(root->right); root = std::move(child);`), single-pass successor splicing via `std::unique_ptr<BstNode>*`, iterative `~BstTree()` destructor (zero stack overflow on skewed chains), and a 2-sentence explanation of `std::unique_ptr<BstNode>* cur = &root;`.
  - Fix prose `std::bit_width(static_cast<std::size_t>(n))` with explicit `std::unsigned_integral` and $N \ge 1$ preconditions (`std::bit_width(0u) == 0`).
- **`[M6]` Complete Binary Lifting Invariant, Clamping Intuition & Weighted Distance (Human + Naive + Scholar):** Explain why root self-clamping (`up[root][0] = root`) makes Step 3 auto-skip overshoots, add the binary-search (`F...F T...T`) insight linking `\modlink{m08}{Module~08}`, strengthen the Step 3 loop invariant with remaining-gap $0 \le r < 2^k$ (proving both safety and completeness) + upward-bit counterexample (target climb $4$ taking $+1, +2 \to 3$), derive $\Theta(N \log N)$ build and $O(\log N)$ query in prose, and state weighted distance `dist_root[u] + dist_root[v] - 2 * dist_root[lca]` (valid for *any* edge weights, including negative!).
- **`[M7]` Tree DP Conventions & `Module 06` Cross-Reference (Scholar + Naive + Programmer):** Explicitly note that edge-weighted diameter $D = \max_{u,v} \operatorname{dist}(u,v)$ permits the trivial 0-edge path $u = v$ ($D \ge 0$), contrast with mandatory $\ge 1$-node `max_node_path_sum` (`best = -\infty`, traced on all-negative `[-5, -2, -8]`), write `cand = d_down[c]` explicitly, and add a 2-sentence Consumer signpost directing take/skip subset Tree DP (`dp[u][0/1]`) to `\modlink{m06}{Module~06}`.
- **`[M8]` BST Complete Definitions, Duplicate-Key Caveat, `$O(h)$` BST LCA & Safe STL `std::set`/`multiset` (Scholar + Programmer + Human):** Fix $\operatorname{succ}(v)$ in `notationbox` to match Glossary (handles `v->right == nullptr`), prove strict in-order equivalence with an explicit duplicate-key warning (`10` with right child `10`), teach `$O(h)$` BST split-point LCA, explain early-exit in-order vs. `subtree_size`-augmented `$k$-th smallest`, and add a standalone Section 5 C++23 utility for guarded `std::optional` strict/weak predecessor (`it == s.begin()`), successor, and guarded `std::multiset` single-copy erase.
- **`[M9]` Four Baseline TikZ Visual Fixes + Inline Figure Anchoring (Visual + Scholar):**
  - Fix `fig:m15_euler_tour` Panel 2 teal summary card overflowing below $y = 0$.
  - Fix `fig:m15_binary_lifting` Panel 1 `$2^1=2$` badge colliding with `$2^2=4$` arrow + update trace box to `$k{=}3,2$: $0{=}0$`.
  - Fix `fig:m15_bst_validation` Panel 1 `$5 < 12\;\checkmark$` colliding with edge $5{-}12$ + anchor cleanly inside its subsection (never cutting into the next subsection's bullets).
  - Fix `fig:m15_tree_diameter` Panel 2 root `0` crowding panel title descenders + cite `\ref{fig:m15_tree_diameter}` in prose.
  - Anchor `fig:m15_binary_tree_shapes` inline in Subsection 1.3 + cite `\ref{fig:m15_binary_tree_shapes}` (no 80%-blank page).
- **`[M10]` Exercise & Solution Precision Upgrades (Scholar + Programmer + Visual):**
  - Format all `Debug` code snippets (Ex 3, Ex 7, Ex 10) as left-aligned `#include`-free `lstlisting` blocks (no awkward centered `\texttt` mid-assignment wraps).
  - Disguise Exercise 8 scenarios (remove giveaway keywords like "subtree", "smallest timestamp $\ge t$", "shortest path length") and note `std::set` vs. `std::multiset` in Solution 8B.
  - Replace Exercise 13 (which merely repeated Sec 1.3's derived $H_{\min}$) with a cold `Derive` exercise on **Tree Difference Array cancellation** or **Rerooting DP root-shift transition** (and keep exact height bounds proved cleanly in Sec 1.3).
  - Fix Solution 2 (show prefix-sum array $P$ and $P[5] - P[1] = 17$), Solution 3 (minimal 2-node `0-1` for Bug 2 `best`, 1-node `0` for return), Solution 4 (list all 5 `(h1, h2)` pairs), Solution 6 (contrast $\lfloor \log_2 N \rfloor$ at $N=1$ and $\lfloor \log_2(N-1)\rfloor + 1$ at $N=1$, plus note $\lfloor \log_2(N-1)\rfloor = 0$ at $N=2$), Solution 11 (prove `$w(e) > 0$` precondition via $+2\operatorname{dist}(x, p)$, note 0-weight failure, highlight weight-independent 1-LCA Euler Tour test), Solution 14A (specify $\operatorname{is\_ancestor}(B, A)$ and strict $A \ne B$), and Solution 14C (guarded `multiset` erase).
- **`[M11]` Canonical Preamble, Front-Matter Breathing Room, `\modlink`, `\idxterm` & Complete Glossary (Visual + Naive + Scholar):**
  - Sync preamble verbatim with `.agents/skills/learning-materials/references/canonical_preamble.tex` (fixing `hyperref` load order, `\subsectionbreak` `11\baselineskip`, `notationbox` `\Needspace*{7\baselineskip}`, `\whybeat`, `\providecommand{\modlink}[2]{#2}`, and full `lstset` keywords).
  - Restore canonical front-matter spacing (`top=12pt, bottom=12pt, after skip=10pt`, normal body size in `overviewbox`, `\vspace{2pt}` + `\small\tableofcontents`).
  - Convert all cross-module references to `\modlink{mXX}{Module~XX}` (`m04`, `m06`, `m07`, `m08`, `m12`, `m14`, `m16`).
  - Expand `\idxterm{...}` from $5$ to **$16\text{--}19$** high-signal Title Case singular / max-2-level entries (splitting bundled `Tree Diameter (Two-BFS / Tree DP)`).
  - Harmonize Section 7 Summary & Complexity table (`$O(1)$ query` space for Euler Tour, `$O(N)$ expected` for hash-map Pre+In, `$O(H+1)$` DFS stack, iterative vs. recursive BST space, non-breaking `weights~$\ge 0$`, justify `$|E| = N - 1 \implies \Theta(N)$` and `$\lceil N/2 \rceil$` max width).
  - Complete Section 8 Glossary (*Core Concepts* + *Mathematical Symbols*) for 100% symbol and term coverage; add `\Needspace*{8\baselineskip}` before each Worked Example; replace hardcoded `(Listing~5)` references with section/label references.
- **`[M12]` "How Trees Hide in Disguise" Framing in Section 6 (Human):** Open Section 6 (Problem Pattern Recognition) with a short concrete framing showing how trees hide behind raw problem stories (unique route to capital, one-boss org chart, $N$ servers with $N-1$ cables, nested folders/brackets) before the lookup table.

### Accepted Expansions (`[E1]`–`[E7]` — Closing Every Cold-Problem & Visual Gap)
- **`[E1]` Rerooting Tree DP (All-Roots Two-Pass DP) (Programmer + Human):** Dedicated portion of Subsection 3.3 + Worked Example 4.3 + stack-safe C++23 listing (`all_nodes_distance_sum`): Pass 1 (`sub[u]`, `down[u]`) + Pass 2 root shift (`ans[c] = ans[u] + w * (N - 2 * sub[c])`), plus prefix/suffix child-aggregate note for non-invertible `max`. *(Closes Cold-Problem Archetype 1.)*
- **`[E2]` Tree Centers (Onion-Peeling BFS) & Diameter-Endpoint Eccentricity (Programmer + Human):** Dedicated part of Subsection 3.2 + C++23 `tree_centers`: prove that every tree has $1$ or $2$ centers (midpoints of every diameter minimizing max distance) via leaf peeling, plus the 3-BFS all-eccentricities shortcut ($\operatorname{ecc}(v) = \max(\operatorname{dist}(v, u), \operatorname{dist}(v, w))$ for $w \ge 0$).
- **`[E3]` Binary Lifting Path Aggregates (`agg[k][v]`) & Functional Graphs (Programmer + Scholar + Human):** Extend Subsection 3.4 + `BinaryLifting` listing with a parallel associative jump table (`max_edge_[k][v]` for $O(\log N)$ static path bottleneck queries) and a brief 1-paragraph note showing how the exact same `up[k][v]` table answers $k$-th successor on functional graphs. *(Closes Cold-Problem Archetype 2b.)*
- **`[E4]` Tree Difference Arrays: Offline Batch Path Updates via LCA (Programmer):** Dedicated Subsection 3.5 + Worked Example 4.4 + stack-safe C++23 listing: vertex marking (`+d` at $u, v$, `-d` at $w$, `-d` at $\operatorname{parent}[w]$) and edge marking (`+d` at $u, v$, `-2d` at $w$ on deeper child) + one $O(N)$ post-order sum, cross-linking `\modlink{m04}{Module~04}`. *(Closes Cold-Problem Archetype 2a.)*
- **`[E5]` New Visual Diagram `fig:m15_tree_reconstruct` (Visual + Naive):** 2-panel TikZ diagram illustrating Pre-Order + In-Order root splitting and the resulting 6-node binary tree.
- **`[E6]` New Visual Diagram `fig:m15_bst_deletion` (Visual + Human):** 3-panel TikZ diagram showing 2-child Hibbard deletion (locate `10`, highlight successor `12`, splice `13` into `15`'s left slot).
- **`[E7]` New Visual Diagram `fig:m15_bst_rotation` (Human + Naive + Scholar):** Clean Left $\leftrightarrow$ Right rotation diagram $(A, x, (B, y, C)) \leftrightarrow ((A, x, B), y, C)$ visually proving in-order $[A, x, B, y, C]$ invariance.

*(Deferred to Further Reading / Other Modules: Heavy-Light Decomposition, Centroid Decomposition, Treaps/Splay Trees, and full subset-selection `dp[u][0/1]` derivations [Home Module: `\modlink{m06}{Module~06}`], plus Fenwick/Segment Tree internals [Home Module: `\modlink{m16}{Module~16}`].)*

---

## 2. Clean-Slate Rewrite Scope (Rule 5 — For Stage 3B `prose-writer`)
Preserve the canonical visual/LaTeX shell (`canonical_preamble.tex`), `tcolorbox` hierarchy, immutable 4 historical Version History rows, and verified Stage 3A listings & diagrams. **Scrap and rewrite fresh from a blank whiteboard:**
- Front Matter `overviewbox` + `prereqbox` (upgraded with $\operatorname{height}(\emptyset) = -1$, `std::bit_width` unsigned/$N \ge 1$ precondition, and `\modlink` consumer recaps)
- Section 1 (`1.1`, `1.2`, `1.3`)
- Section 2 (`2.1`, new `2.2`, `2.3`, `2.4`, `2.5`)
- Section 3 (`3.1`, `3.2`, `3.3`, `3.4`, new `3.5`)
- Section 4 (all 6 Worked Examples — fresh trees, zero recycling of Figures 2–4, narrated cold-start thinking)
- Section 6 opener ("How Trees Hide in Disguise") + upgraded tables in Sections 6–8 + targeted exercise/solution upgrades (`ex3`, `ex4`, `ex6`, `ex7`, `ex8`, `ex10`, `ex11`, `ex13`, `ex14`).

---

## 3. Stage 3A — C++23 Worklist (For `cpp-engineer`)
Write **8 standalone, `#include`-complete, stack-safe, pure 7-bit ASCII (max width $\le 85$ chars)** C++23 `lstlisting` blocks to `.agents/scratch/m15/stage3/sec5_code.tex` and full compile + runtime unit/ASan/UBSan test log to `.agents/scratch/m15/stage3/cpp_test_report.md`:

1. **`EulerTour` (`5.1`):** Iterative two-phase stack `(u, p, entered)` (zero recursion!), validates `root` and `weights.size() == adj.size()`, exposes `tin`, `tout`, `flat_nodes`, `is_ancestor(u, v)`, `subtree_sum(u)` (in `int64_t`), plus a concise comment noting `tin[v]` / `[tin[v], tout[v]]` wiring for Module 16.
2. **`Tree Diameter & Max Node-Weight Path Sum` (`5.2`):**
   - `diameter_two_bfs_weighted` ($w \ge 0$, `int64_t` distances, clean structured bindings with zero unused variables, handles $N \le 1$).
   - `diameter_tree_dp` (iterative reverse-BFS post-order — zero recursion! — arbitrary `int64_t` edge weights, $D \ge 0$ with 0-edge path permitted).
   - `max_node_path_sum` (iterative reverse-BFS post-order on general rooted/unrooted tree with `int64_t` node weights, initializing `best = std::numeric_limits<std::int64_t>::min()`, clamping negative child gains to `0`, mandatory $\ge 1$-node path; tested on all-negative trees `[-5, -2, -8]`).
3. **`Rerooting Tree DP & Tree Centers` (`5.3`):**
   - `all_nodes_distance_sum` (stack-safe iterative two-pass BFS order + reverse-BFS bottom-up `sub[u]`/`down[u]` + forward-BFS top-down `ans[c] = ans[u] + w * (N - 2 * sub[c])` in `int64_t`; verified against brute-force all-pairs BFS!).
   - `tree_centers` (degree-1 onion-peeling BFS returning the 1 or 2 tree center IDs; handles $N = 0, 1, 2$, star, path, asymmetric trees).
4. **`BinaryLifting` (`5.4`):**
   - Validates `n > 0` and `0 <= root < n` *before* setting `n_` (leaves `n_ = 0` on invalid input).
   - Uses `depth_.assign(n_, -1)` (`depth_[root] = 0`), `dist_root_` in `int64_t`, transposed `up_[k][v]` (with explicit comment bridging Section 3's `up[v][k]`), AND parallel `max_edge_[k][v]` (`int64_t`, identity `std::numeric_limits<std::int64_t>::min()`) for weighted edge bottlenecks!
   - `kth_ancestor(v, k)`, `lca(u, v)`, `distance(u, v)` (hop count), `weighted_distance(u, v)` (`int64_t`, works even with negative edge weights!), and `max_edge_on_path(u, v)` (`std::optional<std::int64_t>` returning `std::nullopt` for invalid/unreachable or $u == v$). All guard invalid/unreachable nodes cleanly!
5. **`Tree Difference Array` (`5.5`):** Offline batch vertex and edge path updates (`add_vertex_path(u, v, delta)`, `add_edge_path(u, v, delta)`) built on `BinaryLifting` + iterative reverse-BFS post-order accumulation in `int64_t`, verified against naive path walks on random trees!
6. **`Stack-Safe Traversals & O(N) Pre+In Reconstruction` (`5.6`):**
   - `BinNode` (comment noting non-owning raw pointer decoupling) + `iterative_postorder` using unified `expanded` flag + `level_order`.
   - `build_from_pre_in` returning `std::unique_ptr<OwnedBinNode>` (or iterative-destructed tree) using `std::unordered_map<int, std::size_t>` for $O(N)$ expected time (validating equal lengths & in-range splits via `std::optional` / null check).
7. **`Binary Search Tree: Validation, Insert, Single-Pass Hibbard Deletion & BST LCA` (`5.7`):**
   - `BstTree` owning `std::unique_ptr<BstNode> root` with an **iterative destructor** `~BstTree()` (zero stack overflow on $10^5$-node skewed chains!).
   - `is_valid_bst` using `std::optional<int>` open bounds `(lo, hi)` (zero `INT_MIN`/`INT_MAX` collision).
   - `bst_insert` using `std::unique_ptr<BstNode>* cur = &root;` (commented cleanly).
   - `bst_erase` using safe staged moves (`auto child = std::move((*cur)->right); *cur = std::move(child);`) and single-pass `std::unique_ptr<BstNode>*` in-order successor splicing (zero recursion, zero parent-destroyed-during-move hazard!).
   - `bst_lca(root, a, b)` iterative $O(h)$ split-point walk.
8. **`Safe STL Ordered Set & Multiset Utilities` (`5.8`):**
   - `strict_predecessor(s, x)`, `weak_predecessor(s, x)` (`<= x`), `weak_successor(s, x)` (`>= x`), `strict_successor(s, x)` returning `std::optional<int>` with strict `it == s.begin()` / `it == s.end()` guards.
   - `erase_one(std::multiset<int>& ms, int x)` returning `bool` using `if (auto it = ms.find(x); it != ms.end()) { ms.erase(it); return true; }`.

**Compiler & Runtime Gate:** Compile with `g++ -std=c++23 -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion` (0 warnings!) and run ASan + UBSan runtime tests (including $N = 0, 1, 2$, disconnected forest vertices, negative weights, all-negative trees, `INT_MIN`/`INT_MAX` BST keys, $N = 20{,}000$ skewed chain stack safety, and randomized fuzz tests against brute force). Delete all temp files in `/tmp/m15_*` afterward.

---

## 4. Stage 3A — Diagram Worklist (For `diagram-artist`)
Write **8 visually verified, standalone-compiled (150 DPI inspected)** TikZ `figure` environments to `.agents/scratch/m15/stage3/diagrams.tex` and inspection log to `.agents/scratch/m15/stage3/diagram_report.md`, strictly using ONLY `canonical_preamble.tex` colors/styles and active TikZ libraries (`arrows.meta,positioning,decorations.pathreplacing`):

1. **`fig:m15_binary_tree_shapes` (Upgraded from baseline Fig 1):** Clean 4-panel comparison (Full, Complete, Perfect, Skewed) sized comfortably within `0..15.6cm` so it anchors inline in Subsection 1.3 with zero page overflow.
2. **`fig:m15_tree_reconstruct` (NEW `[E5]`):** 2-panel diagram: Panel 1 shows `Pre = [10, 4, 9, 1, 7, 3]` and `In = [9, 4, 1, 10, 3, 7]` with root `10` highlighted (`lmactive`), left slice `[9, 4, 1]` and right slice `[3, 7]` bracketed cleanly; Panel 2 shows the reconstructed 6-node binary tree with `Post = [9, 1, 4, 3, 7, 10]`.
3. **`fig:m15_bst_validation` (Fixed from baseline Fig 5):** Offset Panel 1's `$5 < 12\;\checkmark$` label cleanly away from edge $5{-}12$ (zero overlap); verify Panel 2's global `(lo, hi)` bounds and red violation box at `12` are crisp.
4. **`fig:m15_bst_deletion` (NEW `[E6]`):** 3-panel diagram tracing two-child Hibbard deletion of root `10` from `10(5(2,7), 15(12(null,13), 20))`: Panel 1 marks target `10` (`lmpruned`) and walks right-then-all-left to successor `12` (`lmactive`); Panel 2 copies `12` into root and splices `12`'s right child `13` into `15`'s left slot (`lmaccepted`); Panel 3 shows the valid resulting BST.
5. **`fig:m15_bst_rotation` (NEW `[E7]`):** Clean side-by-side Left Rotation $\leftrightarrow$ Right Rotation diagram (`(A, x, (B, y, C))` $\leftrightarrow$ `((A, x, B), y, C)`) with triangle subtrees $A, B, C$, curved rotation arrows, and a crisp bottom callout proving in-order sequence $[A, x, B, y, C]$ is invariant.
6. **`fig:m15_euler_tour` (Fixed from baseline Fig 2):** Fix Panel 2 so the teal query summary card never overflows below $y = 0$ (expand panel height or shift array/brace up and anchor summary box cleanly inside the frame with generous bottom margin).
7. **`fig:m15_tree_diameter` (Fixed from baseline Fig 3):** Fix Panel 2 vertical clearance so root node `0` never crowds the descenders of `2. Bottom-Up Tree DP (rooted at 0)`.
8. **`fig:m15_binary_lifting` (Fixed from baseline Fig 4):** Fix Panel 1 so the teal `$2^1 = 2$` label never overlaps or breaks the green `$2^2 = 4$` curved arrow; update Panel 2's trace card from `$k{=}2$: $0{=}0$` to `$k{=}3,2$: $0{=}0$` for exact consistency with $K = 4$.

---

## 5. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Checklist (For `prose-writer`)
- Embed all 8 listings from `stage3/sec5_code.tex` and all 8 figures from `stage3/diagrams.tex` **verbatim**.
- Follow the exact Canonical 9+3 architecture (`[B1]`) and `m15_` label prefixing (`[B2]`).
- Execute all `[B3]`–`[B9]`, `[M1]`–`[M12]`, and `[E1]`–`[E4]` items cleanly in warm "Human Explaining to Another Human" whiteboard voice, keeping every prose paragraph to 4–5 rendered PDF lines (~60–80 words).
- Audit `\idxterm{...}` to 16–19 high-signal Title Case singular / max-2-level `makeindex`-safe hooks; convert all cross-module references to `\modlink{mXX}{Module~XX}`; maintain zero interactivity wording and zero platform names.
- Preserve all 4 historical Version History rows verbatim and append one print-native `2026-12-27` row.
- Emit exact new rows for the **Pending `00.problem_solving_guide` Sync Queue** in `stage3/writer_handoff.md` (Rerooting Tree DP, Tree Difference Array + LCA, Binary Lifting Path Aggregates, Tree Centers/Eccentricity, and complexity rows).
