# Extracted `00.problem_solving_guide.tex` Signals & Registry Rows for Module 15 (`m15`)

Source: `learning_materials/00.problem_solving_guide.tex`

## 1. Input-Shape Router & Goal Decision Ladders
- **L336 (`fig:input_router`):** `Mod. 15` — `Euler Tour, Diam., LCA, BST`
- **L409 (`fig:goal_opt_feas`):** `Trees -> Mod. 15 (Tree DP)`
- **L499 (`fig:goal_count_query`):** `Tree LCA/subtrees -> Mod. 15`
- **L512 (`fig:goal_count_query` Fallback):** `Non-invertible (min/max/gcd), range assign, or live subtrees -> Mod. 16 (SegTree/Lazy; + Mod. 15).`

## 2. False-Friends Disambiguation & Cold-Start Walkthrough
- **L582:** `Static Prefix/Euler vs. Live BIT/SegTree` — *Are mutations interleaved live with queries (not all updates before all queries)?* $\to$ Live: `Mod. 16`; Static: `Mod. 04 (Prefix/Diff)` or `Mod. 15 (Static Euler Tour)`.
- **L639–L644 (Worked Cold-Start Walkthrough):** Rooted tree / hierarchy + live subtree raises & queries $\to$ `Module 15 (Euler Tour flattening every subtree u to contiguous array slice [tin[u], tout[u]])` + `Module 16 (Two-BIT or Lazy Segment Tree)`.

## 3. Symptom-First Problem Signal Index (L808–L812)
| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
| :--- | :--- | :--- | :--- |
| ``is $u$ an ancestor of $v$?'', ``static subtree sum'' | Flatten each subtree to slice $[\text{tin}[v], \text{tout}[v]]$. | Euler Tour + Prefix Sums | `Mod. 15` |
| ``longest path in a tree'', ``tree diameter'' ($w \ge 0$) | Two passes from arbitrary start $s \to u \to v$. | Two-BFS / Two-DFS ($O(N)$) | `Mod. 15` |
| ``max tree path sum'' (negative weights/values) | Combine top two non-negative child legs at peak $v$. | Bottom-Up Tree DP ($O(N)$) | `Mod. 15` |
| ``lowest common ancestor'', ``$k$-th ancestor'', ``tree dist'' | Jump upward in powers of $2$ via `up[v][k]`. | Binary Lifting LCA ($O(\log N)$) | `Mod. 15` |
| ``validate BST'', ``dynamic sorted set'', ``predecessor'' | Enforce global $(\text{lo}, \text{hi})$ bounds or balanced tree. | Range DFS / `std::set` | `Mod. 15` |

## 4. Module Registry (L867)
- `15. Trees & BSTs` — Tree invariants ($|E|=|V|-1$), Euler Tour flattening, Two-BFS/Tree DP diameter, Binary Lifting LCA, BSTs.

## 5. Complexity Reference (L929–L931)
- **Euler Tour / Subtree Sum (`15`):** Time `$O(N)$ / $O(1)$`, Space `$O(N)$` — Static ancestor tests or subtree range flattening.
- **Tree Diameter (2-BFS / DP) (`15`):** Time `$O(N)$`, Space `$O(N)$` — Longest tree path ($w \ge 0$ via 2-BFS; any $w$ via Tree DP).
- **Binary Lifting LCA / BST (`15`):** Time `$O(N \log N)$ / $O(\log N)$`, Space `$O(N \log N)$ / $O(N)$` — Pairwise LCA, tree path distances, or `std::set` order.
