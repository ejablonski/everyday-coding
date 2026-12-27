# Stage 3B Prose & Teaching Writer Handoff — Module 15 (`m15`)

- **Target File:** `learning_materials/15.trees_and_bsts.tex`
- **Date:** 2026-12-27
- **Embedded Locked Artifacts:**
  - All **8 C++23 listings** from `.agents/scratch/m15/stage3/sec5_code.tex` embedded **100% verbatim** (`cpp_checked=8`, 0 errors, 0 warnings via `verify_learning_materials.py --strict-dir --cpp`).
  - All **8 TikZ figures** from `.agents/scratch/m15/stage3/diagrams.tex` embedded **100% verbatim** and explicitly cited via `\ref{fig:m15_...}` in adjacent prose.
  - Canonical preamble synced **verbatim** from `.agents/skills/learning-materials/references/canonical_preamble.tex` (with only `forest`, `tikz`, `arrows.meta,positioning,decorations.pathreplacing`, and `\tikzset` uncommented).

---

## 1. Checklist Resolution Matrix (`[B1]`–`[B9]`, `[M1]`–`[M12]`, `[E1]`–`[E7]`)

### Blockers (`[B1]`–`[B9]`)
- **`[B1]` Canonical 9+3 Architecture:** Consolidated legacy Sections 1–4 into canonical Sections 1–3 (`1. Foundations, Tree Properties, and Binary Tree Shapes`, `2. Traversals, Reconstruction, and Binary Search Trees`, `3. Key Algorithmic Patterns on Trees`), placing Worked Examples through Further Reading in Sections 4–9 and the 3 unnumbered Back-Matter sections (`Practice Sheet`, `Solutions`, `Version History`) at the end.
- **`[B2]` Module-Prefixed Labels:** Prefixed all non-`sol:` labels and matching `\ref` calls with `m15_` (`sec:m15_foundations`, `sec:m15_traversals_bst`, `sec:m15_patterns`, `sec:m15_examples`, `sec:m15_cpp`, `sec:m15_patterns_recog`, `sec:m15_summary`, `sec:m15_glossary`, `sec:m15_reading`, all 8 `fig:m15_*`, and all 8 `lst:m15_*`). Zero hardcoded `Listing~N` strings remain.
- **`[B3]` Exact AVL/Red-Black Bounds & $\operatorname{height}(\emptyset) = -1$:** Defined $\operatorname{height}(\emptyset) = -1$ in `prereqbox`, Section 1 `notationbox`, Section 1.3, and Glossary. Replaced the false AVL bound in Section 2.5 with $h < \frac{1}{\log_2 \varphi}\log_2(N + 2) - 1.327 \approx 1.4404\log_2(N + 2) - 1.327 < 1.441\log_2(N + 2)$ (with $\varphi = (1+\sqrt{5})/2$) and Red-Black $h \le 2\log_2(N + 1) - 1 < 2\log_2(N + 1)$.
- **`[B4]` Binary Tree Reconstruction Taught & Coded:** Added dedicated **Subsection 2.2** covering Pre+In and Post+In inductive uniqueness for distinct keys, 2-node duplicate counterexample `{5, 5}`, Pre+Post ambiguity & full-tree condition, $O(N^2) \to O(N)$ expected hash-map index lookup, embedded `fig:m15_tree_reconstruct`, Example 4.6, and Listing~\ref{lst:m15_traversals_reconstruct}.
- **`[B5]` `BinaryLifting` Hardening:** Embedded verified Listing~\ref{lst:m15_binary_lifting} verbatim (validates `n > 0` and `0 <= root < n` before setting `n_`, uses `depth_.assign(n_, -1)`, guards invalid/unreachable vertices in every query).
- **`[B6]` Safe `std::multiset` Single-Copy Erase:** Replaced unguarded `ms.erase(ms.find(p))` with `if (auto it = ms.find(p); it != ms.end()) ms.erase(it);` in Subsection 2.5 `watchoutbox`, Solution 14, and Listing~\ref{lst:m15_stl_ordered_utils}.
- **`[B7]` Exercise 7 (now Exercise 2) Genuine Two-Bug BST Validator:** Rewrote the snippet as a left-aligned `#include`-free `lstlisting` with two genuine bugs: (1) `INT_MIN`/`INT_MAX` sentinel collision (isolated by 1-node `{INT_MIN}`), and (2) un-tightened left upper bound `ok(v->left, lo, hi)` (isolated by 2-node `10(left: 15)`), with clean `std::optional<int>` + `v->key` fixes documented in Solution 2.
- **`[B8]` `up[v][k]` $\to$ `up_[k][v]` Bridge:** Added explicit memory-layout bridge in Subsection 3.4 explaining the $2 \times 3$ row-major cache rationale and rewriting `up_[k][v] = up_[k - 1][up_[k - 1][v]]`, matching Listing~\ref{lst:m15_binary_lifting}.
- **`[B9]` Iterative Post-Order `expanded` State Machine:** Unified flag name to `expanded` (removing `visited_children`) and added a concrete 3-node `1(2, 3)` LIFO stack trace in Subsection 2.1 matching Listing~\ref{lst:m15_traversals_reconstruct}.

### Majors (`[M1]`–`[M12]`)
- **`[M1]` Cadence & Breathing Room:** Broke the mechanical beat-box march; kept narrative prose airy (4–5 lines per paragraph) with human bridges between boxes and zero flush-stacked `tryitbox` cards.
- **`[M2]` Clean-Slate Rewrites:** Rewrote Front Matter, Sections 1.1–1.3, 2.1–2.5, 3.1–3.5, all 6 Section 4 Worked Examples (fresh trees, zero recycling of Figures 2–4), Section 6 opener, and upgraded Sections 6–8 tables & Exercises/Solutions from a blank whiteboard.
- **`[M3]` Unrooted vs. Rooted Leaves & Full-Tree Preconditions:** Reconciled unrooted degree-$1$ leaves ($N \ge 2$) vs. rooted $0$-child leaves in `prereqbox`, Section 1.2 (4-node path chandelier rooting), and Glossary; stated $N = 2I + 1 \ge 1$ odd, $L = I + 1$, and zig-zag proof $H \le (N - 1)/2$ in Section 1.3.
- **`[M4]` Euler Tour Parity, Length-$2N$ Path Cancellation & Module 16 Bridge:** Fixed `tout[v] = timer - 1` (with 1-node $[0, 0]$ sanity check and `flat_nodes.size()` / iterative `(u, p, entered)` bridge), added a full 4-node traced walkthrough of Length-$2N$ (`+w`/`-w`) path cancellation, added the 3-row Euler Tour comparison table (Length-$N$, Length-$2N$, Length-$(2N-1)$), and added the Consumer index-mapping bridge (`tin[v]`, `[tin[v], tout[v]]`) linking `\modlink{m16}{Module~16}`.
- **`[M5]` Stack-Safe C++23 & `std::bit_width` Preconditions:** Embedded all 8 stack-safe iterative C++23 listings verbatim; documented `std::bit_width(static_cast<std::size_t>(n))` with `std::unsigned_integral` and $N \ge 1$ preconditions in `prereqbox` and Section 3.4; added the `std::unique_ptr<BstNode>* cur = &root;` bridge in Section 2.4.
- **`[M6]` Binary Lifting Completeness:** Explained root self-clamping (`up[root][0] = root`), monotone `F...F T...T` binary-search connection (`\modlink{m08}{Module~08}`), strengthened Step 3 invariant $0 \le r < 2^k$ + upward-bit counterexample (target climb $4$ stopping at $3$), $\Theta(N\log N)$/$O(\log N)$ prose derivation, and weighted distance formula (valid even with negative weights).
- **`[M7]` Tree DP Conventions & `Module 06` Cross-Reference:** Contrasted $0$-edge diameter ($D \ge 0$) vs. mandatory $\ge 1$-node `max_node_path_sum` (`best = -\infty`, traced on `[-5, -2, -8]`), wrote `cand` explicitly, and added a concise Consumer signpost to `\modlink{m06}{Module~06}` for subset `dp[u][0/1]`.
- **`[M8]` BST Complete Definitions, Duplicate Caveat, BST LCA & STL Utilities:** Matched $\operatorname{succ}(v)$ in Section 2 `notationbox` and Glossary (handling `v->right == nullptr` via lowest left-turn ancestor), proved strict in-order equivalence + duplicate-key warning (`10` with right child `10`), taught $O(h)$ BST split-point LCA, explained Order-Statistic Trees (`subtree_size`), and embedded Listing~\ref{lst:m15_stl_ordered_utils}.
- **`[M9]` Visual Fixes & Inline Anchoring:** Embedded all 8 verified figures verbatim (`fig:m15_binary_tree_shapes` inline in 1.3, `fig:m15_tree_reconstruct` in 2.2, `fig:m15_bst_validation` inside 2.3, `fig:m15_bst_deletion` in 2.4, `fig:m15_bst_rotation` in 2.5, `fig:m15_euler_tour` in 3.1, `fig:m15_tree_diameter` in 3.3, `fig:m15_binary_lifting` in 3.4) and cited every figure in prose.
- **`[M10]` Exercise & Solution Precision Upgrades:** Formatted all `Debug` snippets (`ex2`, `ex4`, `ex10`) as left-aligned `#include`-free `lstlisting` blocks; disguised `ex8` scenarios + added `std::multiset` note in Solution 8B; replaced legacy `ex13` with a fresh cold `Derive` drill on **Weighted-Population Rerooting Shift**; upgraded Solutions 3, 4, 5, 7, 11, and 14 with every requested detail (prefix sum $P$, minimal 2-node/1-node Tree DP counters, all five $(h_1, h_2)$ pairs, $K$ boundary contrasts at $N=1,2$, $w(e) > 0$ proof + $0$-weight counterexample + weight-independent Euler Tour test, strict `A != B` in 14A, guarded `multiset` erase in 14C).
- **`[M11]` Preamble, `\modlink`, `\idxterm`, Summary Table & Glossary:** Synced canonical preamble and front-matter spacing; added **23 `\modlink` calls** across `m04, m06, m07, m08, m12, m14, m16`; expanded `\idxterm` from 5 to **19** Title Case singular / max-2-level `makeindex`-safe entries; harmonized Section 7 `xltabular` (uncaptioned, `\endhead`, zero `\showrowcolors`, exact justified complexities); achieved 100% Glossary coverage; added `\Needspace*{8\baselineskip}` before all 6 Worked Examples.
- **`[M12]` "How Trees Hide in Disguise" Opener:** Added concrete structural giveaway framing at the top of Section 6 before the 3-step decision filter and upgraded 11-row lookup table.

### Accepted Expansions (`[E1]`–`[E7]`)
- **`[E1]` Rerooting Tree DP:** Derived two-pass `sub[u]`/`down[u]` + `ans[c] = ans[u] + w * (N - 2 * sub[c])` (plus prefix/suffix non-invertible `max` note) in Subsection 3.3, Example 4.3, Exercise 13, and Listing~\ref{lst:m15_rerooting_and_centers}.
- **`[E2]` Tree Centers & 3-BFS Eccentricities:** Added onion-peeling leaf-trimming proof (1 or 2 centers) and 3-BFS $\operatorname{ecc}(v) = \max(\operatorname{dist}(v, u), \operatorname{dist}(v, w))$ shortcut in Subsection 3.2 and Listing~\ref{lst:m15_rerooting_and_centers}.
- **`[E3]` Binary Lifting Path Aggregates & Functional Graphs:** Extended Subsection 3.4 with `agg[k][v]` (`max_edge_[k][v]`), 1-paragraph functional graph $k$-th successor note, Example 4.4, and Listing~\ref{lst:m15_binary_lifting}.
- **`[E4]` Tree Difference Arrays:** Added dedicated **Subsection 3.5** (vertex `+d/+d/-d/-d` and edge `+d/+d/-2d` on deeper child + 5-node concrete trace), Example 4.4, and Listing~\ref{lst:m15_tree_diff}.
- **`[E5]`–`[E7]` New Figures:** Embedded `fig:m15_tree_reconstruct`, `fig:m15_bst_deletion`, and `fig:m15_bst_rotation` verbatim in Subsections 2.2, 2.4, and 2.5 respectively.

---

## 2. Exercise Renumbering Map (Due to Canonical 9+3 Consolidation `[B1]`)

Because BSTs moved into Section 2 and Algorithmic Patterns into Section 3, `tryitbox` auto-stepping (`\theexercise`) aligns 1-to-1 with Solutions `sol:ex1`–`sol:ex14` in document reading order (with Exercise 8 placed at the end of Section 3 so readers have learned all tools before triaging):

| New Exercise # / Label | Legacy # | Location | Topic / Upgrade |
| :--- | :--- | :--- | :--- |
| Ex 1 (`sol:ex1`) | Ex 1 | Sec 1.3 | Peeling Leaves & Full Binary Tree Counts ($N \ge 1$ odd) |
| Ex 2 (`sol:ex2`) | Ex 7 | Sec 2.3 | Two Bugs in a BST Validator (`INT_MIN` + un-tightened `hi`) |
| Ex 3 (`sol:ex3`) | Ex 2 | Sec 3.1 | Flatten a 6-Node Tree with Euler Tour (explicit $P$ array) |
| Ex 4 (`sol:ex4`) | Ex 3 | Sec 3.3 | Two Bugs in a Tree DP Diameter Snippet (`lstlisting` + minimal counters) |
| Ex 5 (`sol:ex5`) | Ex 4 | Sec 3.3 | Negative-Edge Tree: Two-DFS vs. Tree DP (all 5 $(h_1, h_2)$ pairs) |
| Ex 6 (`sol:ex6`) | Ex 5 | Sec 3.4 | Build and Query a Binary Lifting Table |
| Ex 7 (`sol:ex7`) | Ex 6 | Sec 3.4 | Stress-Test Binary Lifting Boundaries ($K$ at $N=1, 2$) |
| Ex 8 (`sol:ex8`) | Ex 8 | Sec 3.5 | Choose the Right Tree Structure (disguised scenarios + `multiset` note) |
| Ex 9–12, 14 | Unchanged | Practice Sheet | Upgraded Ex 10 (`lstlisting`), Ex 11 ($w>0$ proof), Ex 14 (14A `A!=B`, 14C guarded erase) |
| Ex 13 (`sol:ex13`) | Replaced | Practice Sheet | **NEW Derive:** Weighted-Population Rerooting Shift |

---

## 3. Clean-Slate Rewritten Sections
- Front Matter (`overviewbox`, breakable `prereqbox`)
- Section 1 (`1.1`, `1.2`, `1.3`)
- Section 2 (`2.1`, new `2.2`, `2.3`, `2.4`, `2.5`)
- Section 3 (`3.1`, `3.2`, `3.3`, `3.4`, new `3.5`)
- Section 4 (all 6 Worked Examples — 100% fresh trees)
- Section 6 opener + expanded signal table; Section 7 `xltabular`; Section 8 Glossary; upgraded Exercises/Solutions.

---

## 4. Newly Added Numerical Traces, Examples & Exercises (For Stage 4 Python Verification)

1. **Sec 1.3 Height Boundary Check:** $N=7 \implies H_{\min}=2$; $N=8 \implies H_{\min}=3$; $N=10^6 \implies \lfloor \log_2 10^6 \rfloor = 19$.
2. **Sec 2.1 Four-Way Traversal Trace (`10(5(2,7), 15)`):** Pre `[10, 5, 2, 7, 15]`, In `[2, 5, 7, 10, 15]`, Post `[2, 7, 5, 15, 10]`, Level `[[10], [5, 15], [2, 7]]`; iterative postorder LIFO trace on `1(2, 3)` $\to$ `[2, 3, 1]`.
3. **Sec 3.1 Length-$2N$ Path Cancellation (4-Node Trace):** `0->[1,2], 1->[3]`, `w=[5,3,2,7]` $\to$ `A=[+5,+3,+7,-7,-3,+2,-2,-5]`, `entry[2]=5`, prefix sum `= 7 = 5+2`.
4. **Sec 3.3 All-Negative Node-Weight Trace (`[-5, -2, -8]`):** `best = -2`; 3-node Rerooting check `0--(2)--1--(3)--2`: `sub=[3,2,1]`, `down=[7,3,0]`, `ans=[7,5,8]`.
5. **Sec 3.5 Tree Difference Array (5-Node Trace):** `0-1, 1-2, 1-3, 3-4`, add `+5` to path `2..4` (`lca=1`, `parent[1]=0`): `vdiff=[-5,-5,5,0,5]` $\to$ `[0,5,5,5,5]`; `ediff=[0,-10,5,0,5]` $\to$ `[0,0,5,5,5]`.
6. **Example 4.1 (Fresh 7-Node Euler Tour + Length-$2N$):** `0->[1,2], 1->[3,4], 2->[5], 4->[6]`, `w=[4,6,3,2,5,8,1]`: `flat=[0,1,3,4,6,2,5]`, `P=[0,4,10,12,17,18,21,29]`, `sub_sum(1)=14`, `sub_sum(2)=11`; Length-$2N$ prefix to `entry[5]=10` gives `15`.
7. **Example 4.2 (Fresh 6-Node Negative Node & Edge Tree DP):** `0-1, 0-2, 1-3, 1-4, 2-5`. Part A `val=[-4,6,3,5,-2,7]` $\to$ `max_node_path_sum = 17` (`3-1-0-2-5`). Part B edges `0--(2)--1, 0--(-9)--2, 1--(4)--3, 1--(3)--4, 2--(10)--5` $\to$ Two-DFS from `0` reports `7`, true Tree DP diameter is `10` (`2-5`).
8. **Example 4.3 (Fresh 5-Node Weighted Rerooting DP):** `0--(3)--1, 1--(2)--2, 1--(4)--3, 3--(1)--4` $\to$ `sub=[5,4,1,2,1]`, `down=[23,11,0,1,0]`, `ans=[23,14,20,18,21]` (hub = node `1`).
9. **Example 4.4 (Fresh 9-Node Binary Lifting + `max_edge` + TreeDiff):** Left `0--(3)--1--(8)--3--(2)--5--(6)--7`, Right `0--(5)--2--(4)--4--(9)--6--(1)--8` ($N=9$ is the mathematical minimum $2(3)+3=9$ for a 2-bit Step 3 jump!). `lca(7,8)=0` (jumps `k=1` and `k=0`), `weighted_dist=38`, `max_edge=9`. TreeDiff updates `(7,4,+3)` and `(5,1,+2)` $\to$ `vertex_val=[3,5,3,5,3,5,0,3,0]`, `edge_val=[0,3,3,5,3,5,0,3,0]`.
10. **Example 4.5 (Fresh 10-Node BST Delete + BST LCA + Guarded Pred/Succ):** Insert `[25,14,40,8,19,32,50,28,35,30]`, delete `25` $\to$ successor `28` promotes, `30` splices into `32->left`; `bst_lca(30,50)=40`; `strict_predecessor(28)=19`, `strict_predecessor(8)=nullopt`, `weak_successor(31)=32`.
11. **Example 4.6 (Fresh 7-Node Pre+In Reconstruction):** `Pre=[20,7,14,2,9,5,11]`, `In=[14,7,9,2,20,5,11]` $\to$ `Post=[14,9,2,7,11,5,20]`.
12. **Exercise 13 (NEW Derive — Weighted-Population Rerooting Shift):** `0--(2)--1--(3)--2--(4)--3`, `p=[5,1,2,4]` ($P_{\text{tot}}=12$): `cost=[48,44,44,60]`, shifts `-4, 0, +16`, matching `w*(P_tot - 2*sub_pop[c])` with `sub_pop=[12,7,6,4]`.

---

## 5. Pending `00.problem_solving_guide` Sync Queue (Append in Phase E5.2 — Do NOT Edit `00.` Now)

| Table / Section in `00.problem_solving_guide.tex` | Exact Row to Append |
| :--- | :--- |
| Symptom-First Signal Index (Trees) | `` ``sum of distances / aggregate from every node as root'' `` \| Compute once for root $0$, then shift root across each edge in $O(1)$. \| **Rerooting Tree DP** ($\Theta(N)$) \| `\modlink{m15}{Module~15}` |
| Symptom-First Signal Index (Trees) | `` ``add $+d$ to all nodes or edges along $M$ tree paths (offline)'' `` \| Mark endpoints and LCA with cancelling tags, then run one bottom-up subtree sum. \| **Tree Difference Array + LCA** ($O((N{+}M)\log N)$) \| `\modlink{m15}{Module~15}` |
| Symptom-First Signal Index (Trees) | `` ``heaviest / narrowest edge on tree path $u \leadsto v$ ($Q$ static queries)'' `` \| Maintain associative jump table `agg[k][v]` parallel to `up[k][v]`. \| **Binary Lifting Path Aggregates** ($O(\log N)$) \| `\modlink{m15}{Module~15}` |
| Symptom-First Signal Index (Trees) | `` ``minimize max distance to any node'' / ``all node eccentricities'' `` \| Peel degree-$1$ leaves to $1$--$2$ centers, or run 3-BFS from diameter endpoints ($w \ge 0$). \| **Tree Centers / 3-BFS** ($\Theta(N)$) \| `\modlink{m15}{Module~15}` |
| Symptom-First Signal Index (Trees) | `` ``dynamic root-to-node path sum on a tree'' `` \| Flatten with $+w$ on entry and $-w$ on exit so finished branches cancel to $0$. \| **Length-$2N$ Euler Tour + Fenwick** ($O(\log N)$) \| `\modlink{m15}{Module~15}` / `\modlink{m16}{Module~16}` |
| Complexity / Summary Reference | Rerooting Tree DP / Tree Centers / 3-BFS Eccentricities: $\Theta(N)$ time, $\Theta(N)$ space (`\modlink{m15}{Module~15}`); Tree Difference Array ($M$ path updates): $O((N{+}M)\log N)$ time, $\Theta(N\log N)$ space (`\modlink{m15}{Module~15}`); Binary Lifting Path Aggregates: $\Theta(N\log N)$ build, $O(\log N)$ query (`\modlink{m15}{Module~15}`). |
