# Stage 2 Consolidated Revision Brief — Module 16 (`m16`, Deliverable E4.4)

- **Target File:** `learning_materials/16.fenwick_and_segment_trees.tex` (40-page baseline)
- **Date:** 2026-12-29
- **Stage 3A Routing:** `C++ Work Needed: YES` | `Diagram Work Needed: YES` *(4 repaired/prefixed + 3 new = 7 verified TikZ figures)*
- **Governing Policy:** Zero numeric page/subsection caps; **Rule 5 Clean-Slate Rewrite** authorized across dry/cramped narrative sections while preserving canonical LaTeX shell, `booktabs` tables, verified traces, and the 4 immutable historical Version History rows.

---

## 1. Deduplicated Findings Registry (`[B#]`, `[M#]`, `[E#]`)

### `[BLOCKER]` Items (All Mandatory)
- **`[B1]` Canonical 9+3 Section Restructure *(Visual)*:** Current monograph has 10 numbered core sections (omitting a canonical Section 3 *Key Algorithmic Patterns*). Restructure cleanly into **Front Matter + 9 Numbered Core Sections + 3 Unnumbered Back-Matter Sections**:
  - Sec. 1: Foundations: Why Static Prefix Sums Break Under Updates (`1.1` Live-Updates Wall & Roadmap, `1.2` Commutative Groups vs. Monoids)
  - Sec. 2: Core Range Structures: Fenwick Trees \& Segment Trees (`2.1` Fenwick Trees & $\operatorname{lowbit}(i)$ Discovery + Linear $O(N)$ Build, `2.2` Recursive $4N$ Segment Trees, `2.3` Iterative $2N$ Segment Trees)
  - Sec. 3: Key Algorithmic Patterns \& Modeling (`3.1` Range Updates on BITs: Difference BIT, Two-BIT \& 2D BIT, `3.2` Value-Space BITs: Coordinate Compression, Inversions \& Offline Sweep-Line, `3.3` Searching Inside Range Trees: BIT Binary Lifting \& Segment Tree Walks, `3.4` Custom Monoid Nodes: The "Seam Closure" Method, `3.5` Lazy Propagation, Tag Composition, Dynamic/Implicit Segment Trees \& Live Tree Subtrees)
  - Sec. 4: Worked Examples (`4.1`–`4.6`)
  - Sec. 5: Modern C++23 Implementations (`5.1`–`5.9`)
  - Sec. 6: Problem Pattern Recognition
  - Sec. 7: Summary and Complexity Reference
  - Sec. 8: Glossary
  - Sec. 9: Further Reading
  - Back Matter: Practice Sheet (zero subsection hints!), Solutions, Version History.
- **`[B2]` Commutative (Abelian) Group Requirement for Dynamic BIT *(Scholar — Python Confirmed)*:** Dynamic Fenwick Trees require a **commutative (Abelian) group** (associativity + identity + inverses + **commutativity**), NOT merely an "invertible group." Add the concrete $2\times 2$ invertible matrix $GL_2(\mathbb{R})$ counterexample ($M_1=\begin{pmatrix}1&1\\0&1\end{pmatrix}, M_2=\begin{pmatrix}1&0\\1&1\end{pmatrix}, \Delta=\begin{pmatrix}2&0\\0&1\end{pmatrix}$: true $(M_1\Delta)M_2=\begin{pmatrix}3&1\\1&1\end{pmatrix} \ne (M_1 M_2)\Delta=\begin{pmatrix}4&1\\2&1\end{pmatrix}$) proving why non-commutative groups require a Segment Tree.
- **`[B3]` Remove Subtraction `-` as BIT Query Operator & Fix Step 1 Static Misrouting *(Naive + Scholar + Programmer)*:** Remove `$-$` from Pattern Recognition (old L1589; subtraction is non-associative, only the *inverse* of `+`). Rewrite Step 1 (old L1588) to branch on *both* mutations and invertibility/dimensionality: zero updates + invertible 1D $\to$ Prefix Sums (`\modlink{m04}{Mod.~04}`), zero updates + non-invertible ($\min/\max/\gcd$) $\to$ static Segment Tree (or Sparse Table for idempotent ops), zero updates + offline 2D/distinct ranges $\to$ Offline Sweep + BIT.
- **`[B4]` C++23 `FenwickTree::add` Infinite Loop & Unsigned Clamping Bug *(Programmer + Scholar — Python Confirmed)*:** Add `if (idx0 >= n_) return;` to `FenwickTree::add`, and clamp via `(idx0 >= n_) ? n_ : idx0 + 1` in `FenwickTree::prefix_sum` and `RangeAddFenwick::prefix_sum` so `idx0 == SIZE_MAX` cannot wrap `idx0 + 1` to `0`.
- **`[B5]` Explicit `pull(v)` Helper in All Lazy Segment Trees *(Naive + Programmer)*:** Extract `void pull(std::size_t v)` in every lazy Segment Tree class and invoke it in `build` and `update` so code matches the 3-verb (`apply`/`push`/`pull`) architecture taught in prose.
- **`[B6]` Sol. 5(2) Right-Half Depth Threshold & Sol. 3 Bug 1 `i <= n` Fix *(Scholar — Python Confirmed)*:** Fix Sol. 5(2) to the exact threshold $R = \lfloor N/2 \rfloor > P/4$ where $P = 2^{\lceil\log_2 N\rceil}$ (explaining why $N=9$ has $R=4 \not> 4$ and $v_{\max}(9)=17 < 18$, whereas $N=10$ has $R=5 > 4$ and $v_{\max}(10)=25 > 20$). Fix Sol. 3 Bug 1 to explicitly require `i <= n` (not `i < n`, which drops index `n`).
- **`[B7]` Clean-Slate Discovery & Unpacking of Four Core Whiteboards *(Human)*:**
  1. Sec. 2.1: Discover `lowbit(i)` visually by crossing out every right child of an 8-leaf binary sum tree (`fig:m16_fenwick_pruning`) + 2-line gap proof why `i += lowbit(i)` skips no covering bucket + fused single-pass $O(N)$ build proof & $N=4$ trace (`+=` vs. `=`).
  2. Sec. 3.1: Unpack Difference BIT & Two-BIT out of old overcrowded Sec. 2.2 into their own narrative subsection with a live load-monitor hook, concrete Difference BIT trace, Two-BIT derivation checked at both $p = 5$ AND $p = 6$ (testing the $-\delta r$ boundary), $O(N)$ non-zero array initialization, and `watchoutbox` on $N\times$ `int64_t` overflow amplification.
  3. Sec. 2.3: Teach iterative $2N$ odd/even peeling on a clean power-of-2 tree first, then unpack $N=6$ wrap-split internal nodes (`tree[1] = "cdefab"`), cyclic-seam proof why `while (l < r)` never touches a wrap-split node, loop invariant + $\le \lfloor\log_2 N\rfloor + 1$ iteration bound, and warning never to read `tree[1]` directly for non-commutative monoids.
  4. Sec. 3.5: Open Lazy Propagation and Tag Composition with warm Post-it manager storytelling (never cold-open with a `watchoutbox`), derive the exact strict-ancestor-pending + cleared-ancestor descent invariant, prove $O(\log N)$ non-cascade cost, state general Lazy algebraic axioms (distributivity + action associativity) with a Range-Add + Range-GCD counterexample, trace colliding `add`+`assign` tags, and give Affine tags $(a, b)$ their full derivation (identity `(1, 0)`, sum rule `a*sum + b*len`, $a \ge 0$ for Range Min, concrete verification).

### `[MAJOR]` Items (Deduplicated & Accepted)
- **`[M1]` Operator Disambiguation & Symbol Definitions *(Naive + Scholar)*:** Reserve $\oplus$ exclusively for **bitwise XOR** (introduced with `0101 ^ 1001 = 1100` binary check) and use $\star$ for generic monoid merge throughout the chapter. Define $S$, $\mathbb{Z}$, $\mathbb{Z}_{\ge 0}$ (for $\gcd(0, x)=x$), $\mathbb{Z} \cup \{+\infty\}$ (for $\min$), $I = \begin{pmatrix}1&0\\0&1\end{pmatrix}$, and `i >= 1` precondition on $\operatorname{lowbit}(i)$ on first use. Explain in 1 sentence why point *increases* break prefix-min BITs.
- **`[M2]` Sec. 1 Hook, $\sqrt{N}$ Bridge & Anti-Premature-Table *(Human + Programmer)*:** Clean-slate rewrite Sec. 1 with a vivid live order-book/leaderboard hook, build the whiteboard intuition via $\sqrt{N}$ summary blocks $\to$ "summarize the summaries" binary range trees, and replace the premature jargon-heavy 6-row spec table with a crisp 3-stop story roadmap (keeping full matrix in Sec. 7). Add a concise "What CANNOT Go Into a Segment Tree?" counterexample box (range median, distinct-element count) in Sec. 1.2.
- **`[M3]` Recursive Segment Tree Completeness & Exact Bounds *(Human + Naive + Scholar)*:** Anchor Sec. 2.2 in a regional-manager/tournament metaphor; distinguish "full (proper) binary tree" ($4N$ recursive) from "complete binary tree" ($2N$ iterative); add a leaf-to-root `point_update` trace; prove $O(N)$ build via $2N - 1$ active nodes; show intermediate sums $1 + 2 + \dots + P = 2P - 1$ and $1 + 2 + 4(\lceil\log_2 N\rceil - 1) = 4\lceil\log_2 N\rceil - 1$ inline; note $T_\star$ merge-cost scaling; reconcile plain SegTree range updates ($O(N\log N)$ loop vs. $O(N)$ bulk rebuild); fix Sol. 14(1) ("pairwise disjoint subintervals of $[0, N-1]$").
- **`[M4]` BIT Binary Lifting Rigor & Prose-to-Code Bridge *(Human + Naive + Scholar)*:** Hook with a live $K$-th player leaderboard + "giant power-of-2 strides stopping right before the cliff" analogy; state $N \ge 1, K_{\text{orig}} > 0$ preconditions (plus $K \le 0$ / $N = 0$ guards); include alignment + upper-bound halves of the loop invariant; show a 1-line multiset check (`{1,1,3,3,3} -> [2,0,3]`) and a full $N=6$ zero-gap trace in prose demonstrating strict `<`; bridge 1-based `pos + 1` $\leftrightarrow$ C++ 0-based `pos` explicitly in Sec. 5.1.
- **`[M5]` Custom Monoid "Seam Closure" & `MaxSubNode` C++23 Bridge *(Human + Naive + Scholar + Programmer)*:** Clean-slate rewrite as Sec. 3.4 teaching the general "Seam Closure" inner monologue + `fig:m16_max_subarray_merge` diagram + second mini-example (`min + frequency count`). Explicitly write identity $e = (0, -\infty, -\infty, -\infty)$, show `(0,0,0,0)` failing on `[-5, -2, -8]`, warn against `INT64_MIN + negative` UB, and provide a sentinel-safe `MaxSubNode` (`bool empty = true`) working directly with `IterativeSegTree` (`std::regular_invocable<const Merge&, const T&, const T&>`).
- **`[M6]` Value-Space BITs, Coordinate Compression & Live Subtree Raises *(Human + Programmer + Naive)*:** Promote Coordinate Compression + Inversion Counting out of a 12-line worked example into Sec. 3.2 (including offline query-threshold collection, duplicate `prefix(c)` vs. `prefix(c-1)`, and reusable C++23 code). Extend Example 4.6 (old 5.5) with a brief entry-only Euler Tour consumer recap + `\modlink{m15}{Module~15}` and a **live subtree range-add** over $[\text{tin}[u], \text{tout}[u]]$ using Two-BIT/Lazy SegTree (fulfilling `00A`'s worked walkthrough), plus a 2-sentence consumer pointer to Module 15's Length-$2N$ Euler Tour for root-to-node paths.
- **`[M7]` Worked Examples, C++23 Idioms & Disguised Pattern Triage *(Human + Naive + Programmer)*:** Clean-slate rewrite Sec. 4 Worked Examples with mentor inner monologue (replacing repetitive Example 5.3 with fresh BIT Lifting / SegTree Walk and Custom Monoid traces). In Sec. 5, add brief "Why this line looks weird" mentor notes (`i & (~i + 1)`, `i-- > 1`, non-`const` lazy queries, shared 95% Lazy scaffolding) and standardize `(n)` + `(span)` constructors & `size()`. Clean-slate rewrite Sec. 6 with 3 "Spot the Disguise" cold-problem vignettes.
- **`[M8]` Exercises & Practice Sheet Upgrade *(Human + Programmer + Visual + Scholar)*:** Remove Practice Sheet Ex. 9 subsection hint leak (`from Section~3.3`); relocate Ex. 3 into Sec. 2.1 and add inline drills for Difference/Two-BIT, Coordinate Compression/Sweep, and SegTree Walk/Edge Cases; upgrade Ex. 6 to verify non-commutative merge order; replace duplicate Ex. 10 $0$-sentinel bug with a tag-composition/missing-`push` bug; test all-negative & Two-BIT overflow in Ex. 12; disguise Ex. 13 cold-start prompts; fix Sol. 12(1) ($N > 0$), Sol. 13(1) ($O(\log M)$ + $\text{freq}[x] > 0$), and Sol. 13(2) ($O(\log N + \log(\max A))$ telescoping note).
- **`[M9]` `SKILL.md` Compliance, Preamble Parity, `\modlink`, Labels, `\idxterm` & Glossary *(Visual)*:**
  - Sync preamble verbatim with `canonical_preamble.tex` (`hyperref` after `tikz`, remove unused `lmlazy`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` on `notationbox`, define `\whybeat`, sync `\lstset` keywords, add `\providecommand{\modlink}[2]{#2}`).
  - Restore canonical opener typography (no `\small` inside `overviewbox`, no `\footnotesize\tableofcontents`, no crushed `top=7pt` banner).
  - Wrap ALL cross-module references (`04`, `12`, `14`, `15`, plus `00B` where relevant) in `\modlink{mXX}{...}` with non-breaking `~`.
  - Prefix ALL non-`sol:` labels with `m16_` (`fig:m16_*`, `lst:m16_*`, `sec:m16_*`).
  - Expand `\idxterm{...}` from 8 to 15–18 Title Case, singular, max 2-level, `makeindex`-safe entries.
  - Add local `notationbox` tables to symbol-heavy subsections (Sec. 3.1 Two-BIT, Sec. 3.4 Custom Monoid, Sec. 3.5 Lazy/Affine) and break dense 100+ word paragraphs to airy 4–5 line (~60–80 word) rhythm; eliminate box-stacking on Figures 3 & 4 and fix `\text{tree}[\text{--}r]` $\to$ `\texttt{tree[--r]}`.
  - Complete Sec. 8 Glossary (Core Concepts + Mathematical Symbols, including $D[1] = A[1]$).

### `[EXPANSION]` Items Accepted (Closing Cold-Problem & Technical Gaps)
- **`[E1]` Recursive $O(\log N)$ Segment Tree Walk (`find_first` / `max_right`) *(Human + Scholar + Programmer)*:** Dedicated Sec. 3.3 counterpart to BIT Binary Lifting (solving Cold-Problem #1: leftmost bin with capacity $\ge s$, first index $\ge l$ with $A[i] \ge X$, fulfilling Summary Table & Further Reading mentions), with visual pruning diagram (`fig:m16_segtree_walk`), $O(\log N)$ node-visit proof, worked trace, and standalone C++23 listing (`RangeMaxWalkSegTree`).
- **`[E2]` Offline Sweep-Line + Coordinate Compression + BIT *(Programmer)*:** Dedicated part of Sec. 3.2 (solving Cold-Problem #2: static $Q$ distinct-element range queries via `last_pos` toggle trick & right-endpoint sorting) with a concrete $N=6$ trace.
- **`[E3]` Affine Lazy Segment Tree (`LazyAffineSumSegTree`, mod $M$) + Range-Add & Range-Min Hook *(Human + Programmer + Scholar)*:** Complete derivation & standalone C++23 listing with identity `(1, 0)`, composition `(a2*a1, a2*b1 + b2)`, `a*sum + b*len`, plus explicit 1-line `apply` note for Range-Add + Range-Min (`tree_[v] += delta`).
- **`[E4]` Dynamic (Implicit / Sparse) Vector-Pool Segment Tree ($O(Q \log U)$) *(Programmer)*:** Compact part of Sec. 3.5 + standalone ~35-line vector-pool C++23 listing (`ImplicitSegTree`, zero raw `new`/`delete`, solving Cold-Problem #3: strictly online updates/queries over $[0, 10^9]$).
- **`[E5]` 2D Fenwick Tree ($O(\log R \log C)$) *(Programmer)*:** Concise extension idiom in Sec. 3.1 + compact `Fenwick2D` helper in Sec. 5.1 with 4-term inclusion-exclusion referencing `\modlink{m04}{Module~04}`.

---

## 2. Clean-Slate Rewrite Scope (Rule 5)
Stage 3B (`prose-writer`) should **freely scrap and rewrite fresh** the narrative prose of:
- **Section 1** (Opener, $\sqrt{N} \to \log N$ bridge, Commutative Group vs. Monoid, non-mergeable counterexamples),
- **Section 2** (2.1 Fenwick tree pruning discovery + fused linear build; 2.2 Recursive SegTree metaphor/proofs; 2.3 Iterative $2N$ power-of-2 peeling $\to$ $N=6$ cyclic-seam wrap),
- **Section 3** (all five pattern subsections: 3.1 Diff/Two/2D BIT; 3.2 Coordinate Compression/Inversions/Offline Sweep; 3.3 BIT Binary Lifting & SegTree Walk; 3.4 Seam Closure Custom Monoids; 3.5 Lazy Propagation, Tag Composition/Affine, Implicit SegTree & Euler Tour Bridge),
- **Section 4** (all 6 Worked Examples with mentor inner monologue),
- **Section 6** (Disguised Cold-Problem Pattern Recognition) and upgraded Exercises/Practice Sheet/Glossary,
while **preserving verbatim**: the canonical preamble shell, all 7 Stage-3A verified TikZ figures, all 9 Stage-3A verified C++23 listings, and the **4 immutable historical Version History rows** (appending one new `2026-12-29` row).

---

## 3. Stage 3A — C++23 Engineer Worklist (`cpp-engineer`)
Write standalone, explicit-`#include`, zero-`using namespace std`, `-Wall -Wextra -Werror` + ASan/UBSan unit-tested C++23 listings to `.agents/scratch/m16/stage3/sec5_code.tex` (and test log to `cpp_test_report.md`). Keep line lengths $\le 84$ chars so zero comments wrap onto orphan lines!

1. **Listing 5.1 (`lst:m16_fenwick`) — `FenwickTree` + `Fenwick2D`:**
   - Constructors: `FenwickTree(std::size_t n)` and `FenwickTree(std::span<const std::int64_t> values)` (fused single-pass $O(N)$ build with clear comment on `+=`).
   - Methods: `size()`, `add(idx0, delta)` with `if (idx0 >= n_) return;`, `prefix_sum(idx0)` with `std::size_t i = (idx0 >= n_) ? n_ : idx0 + 1;`, `range_sum(l, r)` (`if (l > r || l >= n_) return 0;`), and `lower_bound(target)` (0-based return `pos`, `target <= 0` returning `0`, empty returning `0 == n_`, using `std::bit_floor(n_)` or descending power of 2).
   - Compact `Fenwick2D` (`rows_, cols_`, `add(r0, c0, delta)`, `prefix_sum(r0, c0)`, `rect_sum(r1, c1, r2, c2)` with bounds guards).
2. **Listing 5.2 (`lst:m16_two_bit`) — `RangeAddFenwick` (Two-BIT):**
   - Constructors: `(std::size_t n)` AND $O(N)$ `(std::span<const std::int64_t> values)` building `b1_` from $D[i]$ and `b2_` from $(i-1)D[i]$.
   - Methods: `size()`, `range_add(l0, r0, delta)` (bounds-guarded, using `std::int64_t` carefully + note on `__int128` when $N \cdot \max|A| > 9{\times}10^{18}$), `prefix_sum(idx0)` (clamped via `idx0 >= n_`), `range_sum(l0, r0)`.
3. **Listing 5.3 (`lst:m16_coord_compress`) — Coordinate Compression, Inversion Count & Offline Distinct-Count Sweep:**
   - Reusable `compress_coordinates(std::span<const std::int64_t>)` (`std::ranges::sort`, `std::ranges::unique` + `erase`) + `rank_1based(sorted_vals, x)`.
   - `count_inversions(std::span<const std::int64_t>)` (handling duplicates cleanly via `seen - bit.prefix_sum(rank)`).
   - `offline_distinct_queries(std::span<const std::int64_t> arr, std::span<const Query> qs)` demonstrating the `last_pos` toggle sweep with a BIT!
4. **Listing 5.4 (`lst:m16_iter_segtree`) — Generic `IterativeSegTree<T, Merge>` + `MaxSubNode`:**
   - Concept: `std::regular_invocable<const Merge&, const T&, const T&>` with return convertible to `T`.
   - Constructors: `(std::size_t n, T identity, Merge merge)` and `(std::span<const T> values, T identity, Merge merge)`.
   - Methods: `size()`, `set(idx0, val)`, `query(l, r)` (half-open `[l, r)`, bounds-clamped, order-preserving `res_left`/`res_right` — NEVER reading `tree_[1]` directly).
   - Sentinel-safe `MaxSubNode` (`bool empty = true; std::int64_t total, pref, suff, best;` with `make_leaf(x)` and `merge(L, R)` returning `R` when `L.empty`, `L` when `R.empty` — zero `INT64_MIN` UB!).
5. **Listing 5.5 (`lst:m16_segtree_walk`) — `RangeMaxWalkSegTree` ($O(\log N)$ Tree Walk):**
   - Recursive $4N$ Range-Max Segment Tree with `(n)` + `(span)` constructors, `size()`, `pull(v)`, `set(idx0, val)`, `range_max(ql, qr)`, and `[[nodiscard]] std::size_t find_first(std::size_t ql, std::size_t qr, std::int64_t target) const` returning the smallest index `i` in `[ql, qr]` with `A[i] >= target` (or `n_` if none), checking left child before right child and pruning when `tree_[v] < target`.
6. **Listing 5.6 (`lst:m16_lazy_add_sum`) — `LazyAddSumSegTree`:**
   - Explicit `apply(v, tl, tr, delta)`, `push(v, tl, tr)`, AND `pull(v)` helpers; `(n)` + `(span)` constructors, `size()`, `range_add(ql, qr, delta)`, `range_sum(ql, qr)` (with `// non-const: query() calls push()` comment).
7. **Listing 5.7 (`lst:m16_lazy_assign_min`) — `LazyAssignMinSegTree`:**
   - `std::optional<std::int64_t>` sentinel-safe tags (assigning `0` works cleanly!), explicit `apply`/`push`/`pull`, `(n)` + `(span)` constructors, `size()`, `range_assign(ql, qr, val)`, `range_min(ql, qr)` (safe `INF = max() / 2`).
8. **Listing 5.8 (`lst:m16_lazy_affine_sum`) — `LazyAffineSumSegTree` (Modular Affine $x \mapsto ax + b \pmod M$):**
   - Identity tag `(1, 0)`, composition `(a2*a1 % M, (a2*b1 + b2) % M)`, sum update `(a * sum + b * len) % M` using safe modular normalization (`((x % M) + M) % M`, `__int128` or overflow-safe multiplication for `M <= 10^9 + 7`), explicit `apply`/`push`/`pull`, `(n, mod)` + `(span, mod)` constructors, `size()`, `range_affine(ql, qr, a, b)`, `range_sum(ql, qr)`.
9. **Listing 5.9 (`lst:m16_implicit_segtree`) — `ImplicitSegTree` (Dynamic Vector-Pool over `[0, U]`):**
   - Flat `std::vector<Node>` pool (`left = 0, right = 0, sum = 0`, root at index `1`, index `0` = null sentinel; `reserve` hint to avoid reallocation invalidation — never hold references across `emplace_back`!), supporting `point_add(pos, delta)` and `range_sum(ql, qr)` over `[0, max_coord]` (`max_coord = 1'000'000'000`) in $O(\log U)$ time and memory per update, zero raw `new`/`delete`.

**Mandatory Runtime Unit Tests (`cpp-engineer`):** Test EVERY listing on `n == 0`, `n == 1`, `n == 2`, `n == 6`, `n == 9`, `n == 10`, `idx0 = SIZE_MAX`, `l > r`, `r >= n`, `K <= 0`, `K > total`, zero-weight gaps, all-negative `MaxSubNode`, non-commutative string concat on `IterativeSegTree` ($N=1..20$), range-assign `0`, colliding affine tags, `ImplicitSegTree` on coordinates near `0` and `10^9`, and randomized brute-force stress equivalence!

---

## 4. Stage 3A — Diagram Artist Worklist (`diagram-artist`)
Write all **7 verified TikZ `figure` environments** (using ONLY canonical preamble styles/libraries `arrows.meta,positioning,decorations.pathreplacing` — NO `lmlazy`! — all labels prefixed `fig:m16_*`, zero double-scaling, visually verified via `pdflatex` + `pdftoppm`) to `.agents/scratch/m16/stage3/diagrams.tex` (and `diagram_report.md`):

1. **`fig:m16_fenwick_pruning` (NEW — Sec. 2.1):** 8-leaf binary sum tree with every right child dimmed/crossed out (`lmpruned` / dashed) and vertical drop arrows sliding the 8 surviving nodes straight down into array indices `1..8`, visually *discovering* why `bit[i]` covers `[i - lowbit(i) + 1, i]`.
2. **`fig:m16_fenwick_intervals` (REPAIRED — Sec. 2.1):** Existing $N=8$ responsibility-bar diagram updated with: (a) label `fig:m16_fenwick_intervals`, (b) `(U3)` tag added to `bit[8]`'s bar label so `U1 -> U2 -> U3` matches the legend, (c) right summary card `text width` reduced to `6.65cm` with clean line breaks so `(all covering bars).` has $\ge 3\text{ mm}$ right inner padding.
3. **`fig:m16_segtree_recursive` (REPAIRED — Sec. 2.2):** Existing $N=6$ Recursive $4N$ Range-Min diagram updated with label `fig:m16_segtree_recursive`, canonical styles, and spotless spacing.
4. **`fig:m16_segtree_iterative` (REPAIRED — Sec. 2.3):** Existing $N=6$ Iterative $2N$ diagram updated with: (a) label `fig:m16_segtree_iterative`, (b) bottom summary box `text width` reduced to `13.7cm` so `partition [1, 5)` never clips the right border, (c) Iteration 1 bullet 2 tightened onto one clean line, (d) crisp annotation on `tree[1]` showing its wrap-split order `[2..5] U [0..1]` (explaining why `while (l < r)` stops before touching it).
5. **`fig:m16_segtree_walk` (NEW — Sec. 3.3):** Recursive $O(\log N)$ Segment Tree Walk finding `find_first(l=1, r=5, X=6)` on a 6-element Range-Max tree ($A = [9, 3, 2, 7, 4, 8]$), highlighting pruned subtrees (`lmpruned` / `lmprunedarrow`: disjoint `[0,0]` and too-small `[1,2]` with max `3 < 6`) and left-before-right descent landing directly on index `3` (`7 >= 6`).
6. **`fig:m16_max_subarray_merge` (NEW — Sec. 3.4):** Visual Seam-Closure diagram splitting an interval into `L = [2, -1]` `(1, 2, 1, 2)` and `R = [3, -4]` `(-1, 3, -1, 3)`, showing horizontal brace brackets for `L.suff` and `R.pref` meeting across the seam `L | R` to form crossing candidate `L.suff + R.pref = 1 + 3 = 4`.
7. **`fig:m16_lazy_propagation` (REPAIRED — Sec. 3.5):** Existing 2-stage Lazy Propagation diagram updated with: (a) label `fig:m16_lazy_propagation`, (b) zero use of removed `lmlazy` style (use inline canonical amber style), (c) Stage A bottom summary card `text width` narrowed from `6.78cm` to `6.60cm` with `+0.15cm` vertical breathing room.

---

## 5. Stage 3B — Prose, Math, Hygiene & Sync Queue Checklist (`prose-writer`)
- Embed all 7 verified figures from `stage3/diagrams.tex` and all 9 verified C++23 listings from `stage3/sec5_code.tex` **verbatim** (100% Prose-to-Code and Diagram Parity!).
- Sync preamble verbatim with `.agents/skills/learning-materials/references/canonical_preamble.tex` + `\providecommand{\modlink}[2]{#2}`; restore canonical opener sizing.
- Enforce **4–5 rendered PDF line (~60–80 word)** airy paragraph rhythm throughout, zero box-stacking without breathing prose, `\Needspace*` guards on table lead-ins, and zero interactivity wording / zero platform names.
- Emit exact **Pending `00.problem_solving_guide.tex` Sync Queue** rows in `stage3/writer_handoff.md` (covering SegTree Walk `find_first`, Offline Sweep + Coord. Comp. + BIT, Affine Lazy SegTree, Implicit SegTree, 2D BIT, and refined Static Prefix vs. Live BIT/SegTree False-Friend row).
- Append one concise, print-native `2026-12-29` Version History row while leaving the 4 historical rows untouched.
