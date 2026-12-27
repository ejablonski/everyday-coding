# Stage 4 Round-1 Consolidated Revision List — Module 15 (`m15`)

- **Date:** 2026-12-27
- **Round-1 Verdicts:** `post-human`: `REVISE` (4 items) | `post-scholar`: `REVISE` (3 items) | `post-tech-visual`: `REVISE` (3 items)
- **Locked Artifacts (DO NOT MODIFY):**
  - All **8 Section 5 C++23 `lstlisting` blocks** (`0` C++23 defects — leave untouched!).
  - All **8 TikZ diagram `tikzpicture` bodies** (`0` visual defects — touch ONLY the two `\modlink` calls inside `fig:m15_euler_tour`'s `\caption{...}`!).
  - **Version History:** Keep the existing 4 historical rows + current `2026-12-27` row (do NOT add a duplicate `2026-12-27` row).

---

## Surgical Revision Checklist (`[R1-1]`–`[R1-6]`)

- **`[R1-1]` Section 1.1 `(1) => (3)` Cycle Segment Proof (`post-scholar` — Line 361):**
  - *Issue:* Saying "following the first path *until they diverge* and returning along the second would trace a closed cycle" walks the shared prefix (retracing identical edges with zero cycle).
  - *Fix:* Replace with: *"following the first path from the vertex where they diverge until they first reconverge, then returning to that divergence vertex along the second, traces a closed cycle, contradicting acyclicity."*

- **`[R1-2]` Section 2.5 AVL Fibonacci Intuition & Exact Red-Black Height Proof (`post-human` + `post-scholar` — Lines 996–1008):**
  - *Issue:* AVL drops $N(h) = 1 + N(h-1) + N(h-2) = F_{h+3} - 1 \implies h < \frac{1}{\log_2\varphi}\log_2(N+2) - 1.327$ without a tiny $h = 0,1,2,3$ check or Fibonacci-to-$\varphi$ intuition; Red-Black omits the black-root axiom, skips $N \ge 2^b - 1 \implies b \le \log_2(N+1)$, and conflates root-to-null edges ($b$ to $2b$) with real-node edge height $h$ ($\operatorname{height}(\text{leaf}) = 0$).
  - *Fix:* Unpack both cleanly in two airy mentor paragraphs:
    - **AVL:** List the sparsest-AVL node counts for $h = 0, 1, 2, 3 \Rightarrow N(h) = 1, 2, 4, 7$ ($= F_{h+3} - 1$), and explain in plain English how Fibonacci numbers grow like $\varphi^h$ ($\varphi \approx 1.618$), so inverting $N \approx \varphi^h$ yields $h \approx \log_\varphi N = \frac{1}{\log_2 \varphi}\log_2 N \approx 1.4404 \log_2 N$, giving the exact bound $h < \frac{1}{\log_2 \varphi}\log_2(N+2) - 1.327 < 1.441 \log_2(N+2)$.
    - **Red-Black:** Explicitly state that **the root is black** alongside rules (a) no two adjacent red nodes and (b) every root-to-null path contains the same black count $b \ge 1$. Show that the top $b$ black layers form at least a perfect tree of $2^b - 1$ internal nodes, so $N \ge 2^b - 1 \implies b \le \log_2(N + 1)$. Because a root-to-null path alternates at most black--red starting from a black root, it has between $b$ and $2b$ edges (at most $2b$ real nodes), meaning the real-node edge height ($\operatorname{height}(\text{leaf}) = 0$) satisfies $h \le 2b - 1 \le 2\log_2(N + 1) - 1 < 2\log_2(N + 1)$.

- **`[R1-3]` Section 2.5 Order-Statistic Trace & `lower_bound` / `upper_bound` Derivation (`post-human` — Lines 1008–1016 & Section 5.8 intro):**
  - *Issue:* Order-Statistic Trees have no concrete `subtree_size` lookup trace, and neither Section 2.5 nor Section 5.8 explains `lower_bound(x)` ($\ge x$) vs. `upper_bound(x)` ($> x$) or why `std::prev(lower_bound(x))` yields strict $< x$ while `std::prev(upper_bound(x))` yields weak $\le x$.
  - *Fix:*
    - Add a crisp 5-node `subtree_size` trace (e.g., BST `10(5(2, 7), 15)` with sizes `10:5, 5:3, 2:1, 7:1, 15:1`) finding the $4$-th smallest ($k = 4$: at root `10`, $L = 3$, $k = 4 = L + 1 \implies$ return `10`; for $k = 5$: $k > L + 1 \implies$ step right with $k' = 5 - (3 + 1) = 1$, returning `15`) so readers see *why* stepping right subtracts $L + 1$.
    - Add a crisp concrete `{10, 20, 30}` mini-table or 4-line walkthrough contrasting `lower_bound(20)` (points to `20`, first $\ge 20$) vs. `upper_bound(20)` (points to `30`, first $> 20$), showing how stepping one slot left (`std::prev`, after checking `it != s.begin()`) cleanly derives strict predecessor (`10`, $< 20$) from `lower_bound` and weak predecessor (`20`, $\le 20$) from `upper_bound`—matching Listing 5.8 verbatim.

- **`[R1-4]` Section 3.1 Euler Tour Table Orphan Lead-In & Figure 6 Caption `\modlink` (`post-tech-visual` — Lines 1126, 1150):**
  - *Issue:* Figure 6's caption has raw text `(Module~04)` and `(Module~16)`, and Line 1150's colon lead-in line strands alone at the bottom of Page 17 while its 3-row table breaks onto Page 18.
  - *Fix:* Replace `(Module~04)` and `(Module~16)` in `fig:m15_euler_tour`'s `\caption{...}` with `(\modlink{m04}{Module~04})` and `(\modlink{m16}{Module~16})`, and insert `\Needspace*{10\baselineskip}` immediately before Line 1150 so the lead-in stays glued to the 3-row table.

- **`[R1-5]` Section 3.2 Tree Centers Wave-Peeling Trace & 3-BFS Justification (`post-human` — Lines 1208–1217):**
  - *Issue:* Tree Centers and 3-BFS eccentricities lack a concrete trace, omit why `tree_centers` must peel in synchronized waves (`next_leaves`) rather than a single flat queue and why weighted trees cannot use leaf-peeling, and hand-wave the 3-BFS eccentricity proof.
  - *Fix:* Add a short, vivid synchronized wave-peeling trace contrasting a 6-node path `0-1-2-3-4-5` (Wave 1 trims `{0, 5}`, Wave 2 trims `{1, 4}`, leaving $2$ centers `{2, 3}`) against a 7-node Y-tree `0-1, 1-2-3, 1-4-5-6` (Wave 1 trims `{0, 3, 6}`, Wave 2 trims `{2, 5}`, leaving $2$ centers `{1, 4}`—or a 5-node path `0-1-2-3-4` yielding single center `{2}`!). Explain in 2 sentences why synchronized wave boundaries (`next_leaves`) prevent an earlier-queued leaf from peeling too deep before all current leaves finish, why weighted trees break leaf-peeling (a single long edge of length $100$ beats ten length-$1$ edges), and give a crisp 1-sentence splice justification for $\operatorname{ecc}(v) = \max(\operatorname{dist}(v, u), \operatorname{dist}(v, w))$ (any farthest vertex from $v$ would otherwise let us splice onto diameter $u \leadsto w$ and beat $D$, just as in the Two-BFS proof).

- **`[R1-6]` Section 3.4 Restore Paper Indexing `up[v][k]`/`agg[v][k]`, Commutativity & Root Identity Clamping (`post-human` + `post-scholar` + `post-tech-visual` — Lines 1474–1487, 1033, 2713):**
  - *Issue:* Lines 1474–1487 silently flip to un-underscored transposed `up[k][v]`, `agg[k][v]`, `agg[0][v]`, and `up[0][v]`, contradicting Section 3's `notationbox`, Figure 8, Example 4.4, and Glossary; L1486 omits commutativity when folding both the $u$-leg and $v$-leg into a single accumulator; and Static Path Aggregates omits why root identity clamping (`kNegInf`) stays safe and why $u == v$ returns `std::nullopt`.
  - *Fix:*
    - Standardize Lines 1474–1487 on vertex-first paper order `up[v][k]` and `agg[v][k]`: `agg[v][0] = w(parent[v], v)`, $\text{agg}[v][k] = \operatorname{op}(\text{agg}[v][k - 1],\, \text{agg}[\text{up}[v][k - 1]][k - 1])$, and `up[v][0] = next[v]` (keeping transposed `up_[k][v]` / `max_edge_[k][v]` strictly for the C++23 memory-layout bridge and Listing 5.4).
    - Tighten "associative aggregate" to **"associative and commutative aggregate"** (matching `max`, `min`, bitwise `OR`, `GCD`) across Lines 1480–1487, Section 3's `notationbox` (Line 1033), and Section 8's Glossary (Line 2713/2729).
    - Add 2–3 sentences explaining why initializing root's self-edge to the operator identity (`kNegInf` for `max`, matching Listing 5.4) ensures any jump clamped at the root contributes harmlessly, and why $u == v$ returns `std::nullopt` (a 0-edge path has no edges whose maximum can be taken).
