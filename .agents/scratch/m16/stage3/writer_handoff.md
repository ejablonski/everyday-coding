# Stage 3B Prose & Teaching Writer Handoff — Module 16 (`m16`, Deliverable E4.4)

- **Target Monograph:** `learning_materials/16.fenwick_and_segment_trees.tex`
- **Date:** 2026-12-29
- **Verbatim Embedding Parity:** All **7 TikZ figures** from `.agents/scratch/m16/stage3/diagrams.tex` and all **9 C++23 `lstlisting` blocks** from `.agents/scratch/m16/stage3/sec5_code.tex` embedded **100% byte-for-byte verbatim** (verified programmatically).
- **Hygiene Pre-Check:** 0 non-ASCII characters, 0 raw Markdown constructs, 0 platform names, 0 non-exempt interactivity words (only external Brilliant.org description in Section 9), 0 bare `Module`/`Mod.` cross-references outside `\modlink{mXX}{...}`, 0 `lmlazy` occurrences, 0 unprefixed non-`sol:` labels, 0 Practice Sheet subsection hint leaks, **18** `makeindex`-safe `\idxterm{...}` anchors, and **4 immutable historical Version History rows preserved verbatim + 1 new `2026-12-29` row appended**.

---

## 1. Revision Brief Checklist Mapping (`[B1]`–`[B7]`, `[M1]`–`[M9]`, `[E1]`–`[E5]`)

### `[BLOCKER]` Items
| ID | Resolution in `learning_materials/16.fenwick_and_segment_trees.tex` |
|---|---|
| **`[B1]`** | Restructured strictly into **Front Matter + 9 Numbered Core Sections + 3 Unnumbered Back-Matter Sections**: Sec. 1 (`1.1` Three-Stop Roadmap, `1.2` Commutative Groups vs. Monoids), Sec. 2 (`2.1` Fenwick & `lowbit` + Linear Build, `2.2` Recursive $4N$, `2.3` Iterative $2N$), Sec. 3 (`3.1` Diff/Two/2D BIT, `3.2` Coord. Comp./Inversions/Offline Sweep, `3.3` BIT Lifting & SegTree Walk, `3.4` Seam Closure Custom Monoids, `3.5` Lazy Propagation/Affine/Implicit/Euler Tour), Sec. 4 (`4.1`–`4.6`), Sec. 5 (`5.1`–`5.9`), Sec. 6 Pattern Recognition, Sec. 7 Summary & Complexity, Sec. 8 Glossary, Sec. 9 Further Reading, Back Matter (Practice Sheet with zero subsection hints, Solutions, Version History). Preamble synced verbatim with `canonical_preamble.tex` (with `\providecommand{\modlink}[2]{#2}`, `hyperref` after `tikz`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` on `notationbox`, `\whybeat`, zero `lmlazy`, canonical opener sizing). |
| **`[B2]`** | Sec. 1.2 states the exact **commutative (Abelian) group** requirement for dynamic Fenwick Trees and proves why non-commutative invertible groups fail via the concrete $GL_2(\mathbb{R})$ counterexample $M_1=\bigl(\begin{smallmatrix}1&1\\0&1\end{smallmatrix}\bigr)$, $M_2=\bigl(\begin{smallmatrix}1&0\\1&1\end{smallmatrix}\bigr)$, $\Delta=\bigl(\begin{smallmatrix}2&0\\0&1\end{smallmatrix}\bigr)$: true $(M_1\Delta)M_2=\bigl(\begin{smallmatrix}3&1\\1&1\end{smallmatrix}\bigr) \ne (M_1 M_2)\Delta=\bigl(\begin{smallmatrix}4&1\\2&1\end{smallmatrix}\bigr) \ne \Delta(M_1 M_2)=\bigl(\begin{smallmatrix}4&2\\1&1\end{smallmatrix}\bigr)$. |
| **`[B3]`** | Removed subtraction `$-$` as a BIT query operator everywhere (Sec. 6 Step 2 lists only $+$ and $\oplus$). Rewrote Sec. 6 Step 1 to branch on both updates and invertibility/dimensionality (zero updates + invertible 1D $\to$ Prefix Sums `\modlink{m04}{Module~04}`; zero updates + non-invertible 1D $\to$ static SegTree / Sparse Table; zero updates + offline 2D/distinct $\to$ Offline Sweep + BIT; batch range adds + final scan $\to$ Difference Array). |
| **`[B4]`** | Embedded verbatim `FenwickTree` (Listing `lst:m16_fenwick`) and `RangeAddFenwick` (Listing `lst:m16_two_bit`) with `if (idx0 >= n_) return;` in `add` and `SIZE_MAX`-safe clamping `(idx0 >= n_) ? n_ : idx0 + 1` in `prefix_sum`, plus mentor explanation in Sec. 5.1. |
| **`[B5]`** | Embedded verbatim `RangeMaxWalkSegTree`, `LazyAddSumSegTree`, `LazyAssignMinSegTree`, `LazyAffineSumSegTree`, and `ImplicitSegTree` (Listings `5.5`–`5.9`), every one with explicit `pull(v)` called in `build` and `update`, matching Sec. 3.5's 3-verb (`apply`/`push`/`pull`) teaching. |
| **`[B6]`** | Fixed Sol. 4(2) (formerly Ex. 5(2)) to the exact threshold $R = \lfloor N/2 \rfloor > P/4$ where $P = 2^{\lceil\log_2 N\rceil}$, explicitly contrasting $N=9$ ($R=4 \not> 4, v_{\max}(9)=17 < 18$) against $N=10$ ($R=5 > 4, v_{\max}(10)=25 > 20$). Fixed Sol. 3 Bug 1 to explicitly mandate `i <= n` (not `i < n`, which drops index `n`). |
| **`[B7]`** | Clean-slate unpacked all 4 core whiteboards: (1) Sec. 2.1 visually discovers `lowbit(i)` by crossing out right children in `fig:m16_fenwick_pruning`, gives the 2-line binary gap proof for `i += lowbit(i)`, and traces the fused $N=4$ linear build (`+=` vs. `=`); (2) Sec. 3.1 gives Difference BIT & Two-BIT their own narrative subsection with cloud-scheduler hook, concrete Difference BIT trace, Two-BIT verified at both $p=5$ and $p=6$, $O(N)$ initialization, and $N\times$ `int64_t` overflow `watchoutbox`; (3) Sec. 2.3 teaches odd/even peeling on power-of-2 $N=8$ first, then unpacks wrap-split `tree[1]="cdefab"` on $N=6$, gives the 3-line associative invariant + power-of-2 proof why `while (l < r)` never reads wrap-split `tree[1]`, $\le \lfloor\log_2 N\rfloor + 1$ iteration bound, and direct-root warning; (4) Sec. 3.5 opens with procrastinating-manager Post-it storytelling, states at-rest + cleared-ancestor descent invariants, dispels the non-cascade fear, gives general Lazy axioms + Range-Add & Range-GCD counterexample, traces colliding `add`+`assign`, and derives Affine $(a,b)$ in full (identity `(1,0)`, `a*sum + b*len`, composition, $a \ge 0$ for min). |

### `[MAJOR]` Items
| ID | Resolution |
|---|---|
| **`[M1]`** | Reserved $\oplus$ exclusively for bitwise XOR (introduced with `5 ^ 9 = 0101_2 ^ 1001_2 = 1100_2 = 12` in `prereqbox`) and $\star$ exclusively for generic monoid merge across all prose, formulas, tables, and diagrams. Defined $S, \mathbb{Z}, \mathbb{Z}_{\ge 0}, \mathbb{Z} \cup \{+\infty\}, I, GL_2(\mathbb{R})$ in Sec. 1.2 `notationbox` and $i \ge 1$ precondition on $\operatorname{lowbit}(i)$ in `prereqbox` & Sec. 2.1. Added 1-sentence explanation why point *increases* break prefix-min BITs in Sec. 1.2 `watchoutbox`. |
| **`[M2]`** | Clean-slate rewrote Sec. 1 with live exchange order-book hook, $\sqrt{N}$ summary-block bridge $\to$ "summarize the summaries" binary hierarchy, lightweight 3-stop roadmap replacing the premature 6-row spec table, and added "Wait --- What CANNOT Go Into a Plain Segment Tree?" `watchoutbox` (range median & distinct-element count counterexamples). |
| **`[M3]`** | Anchored Sec. 2.2 in regional-manager metaphor; distinguished full (proper) binary tree ($4N$) from complete binary tree ($2N$); added leaf-to-root `set(3, 9)` trace; proved $O(N \cdot T_\star)$ build via $2N - 1$ active nodes; showed intermediate sums $1 + 2 + 4(\lceil\log_2 N\rceil - 1) = 4\lceil\log_2 N\rceil - 1$ and $1 + 2 + 4 + \dots + P = 2P - 1$ inline; reconciled plain SegTree range updates ($O(N \log N)$ loop vs. $O(N)$ rebuild); fixed Sol. 15(1) to "pairwise disjoint subintervals of $[0, N-1]$". |
| **`[M4]`** | Rewrote BIT Binary Lifting in Sec. 3.3 with matchmaking leaderboard hook, "giant power-of-2 strides stopping right before the cliff edge" analogy, explicit $N \ge 1, A[i] \ge 0, K_{\text{orig}} > 0$ preconditions + guards, 1-line multiset check (`{1,1,3,3,3} -> [2,0,3]`), full $N=6$ zero-gap trace (`[3,0,0,2,0,4]`, $K=4$) demonstrating strict `<`, complete alignment + upper-bound invariant, and explicit 1-based `pos+1` $\leftrightarrow$ C++ 0-based `pos` bridge in Sec. 5.1. |
| **`[M5]`** | Clean-slate rewrote Sec. 3.4 teaching the 3-step "Seam Closure" inner monologue + verbatim `fig:m16_max_subarray_merge` + second mini-example (`min + frequency count`). Explicitly wrote mathematical identity $e = (0, -\infty, -\infty, -\infty)$, demonstrated `(0,0,0,0)` failing on `[-5, -2, -8]`, warned against `INT64_MIN + negative` UB, and paired with sentinel-safe `MaxSubNode` (`bool empty = true`) inside `IterativeSegTree` (Listing `lst:m16_iter_segtree`). |
| **`[M6]`** | Promoted Coordinate Compression + Duplicate-Safe Inversion Counting + Offline Distinct Sweep into Sec. 3.2 (including offline query-threshold collection, `prefix(rank)` vs. `prefix(rank - 1)` duplicate contrast, and Listing `lst:m16_coord_compress`). Extended Example 4.6 with an entry-only Euler Tour recap (`\modlink{m15}{Module~15}`) and a live **subtree range-add** (`range_add(2, 4, +5)`) via `RangeAddFenwick`, plus a 2-sentence consumer pointer to Module 15's Length-$2N$ Euler Tour for root-to-node path sums in Sec. 3.5. |
| **`[M7]`** | Clean-slate rewrote Sec. 4 with mentor invitation opener and inner-monologue headers across all 6 examples (replacing repetitive old Example 5.3 with fresh Example 4.3 Warehouse Bin Packing via `RangeMaxWalkSegTree` and Example 4.4 Dynamic Max Subarray Sum via `MaxSubNode`). Added "Why this line looks subtle/weird" mentor notes in Sec. 5 (`i & (~i + 1)`, `+=` in linear build, `i-- > 1`, non-`const` lazy queries, 95% shared Lazy scaffolding, vector-pool local `lc` capture). Clean-slate rewrote Sec. 6 with 3 "Spot the Disguise" vignettes. |
| **`[M8]`** | Removed Practice Sheet subsection hint leak (`from Section~3.3` removed from Ex. 10); relocated Ex. 3 into Sec. 2.1; added inline drills for Difference/Two-BIT (Ex. 6), Coord. Comp./Sweep (Ex. 7), and SegTree Walk (Ex. 8 Part 2); upgraded Ex. 5 to non-commutative string concatenation; replaced duplicate $0$-sentinel bug with broken `add`+`assign` tag-composition debug drill (Ex. 11); upgraded Ex. 13 Edge Cases to cover all-negative `MaxSubNode`, Two-BIT overflow amplification, `r = N - 1`, `find_first` not-found, and $N > 0$ vs. $N = 0$ in Sol. 13(1); disguised Ex. 14 prompts as real-world stories with Sol. 14(1) `$O(\log M)$ + freq[x] > 0` and Sol. 14(2) `$O(\log N + \log(\max A))$` telescoping proof note. |
| **`[M9]`** | Full `SKILL.md` compliance: canonical preamble parity, canonical opener sizing, all cross-module refs wrapped in `\modlink{mXX}{...}` (`m00b`, `m04`, `m08`, `m12`, `m14`, `m15`), all non-`sol:` labels prefixed `m16_`, 18 `makeindex`-safe `\idxterm{...}` entries, local `notationbox` tables added to Sec. 1.2, 2.1, 2.2, 3.1, 3.4, 3.5, crisp 4–5 line paragraphs, `\Needspace*` guards on table lead-ins, `\texttt{tree[--r]}` formatting, and exhaustive Sec. 8 Glossary (including $D[1] = A[1]$). |

### `[EXPANSION]` Items
| ID | Resolution |
|---|---|
| **`[E1]`** | Recursive $O(\log N)$ Segment Tree Walk (`find_first`) in Sec. 3.3 + verbatim `fig:m16_segtree_walk` + $O(\log N)$ canonical-node + single-dive proof + Ex. 8 Part 2 + Worked Example 4.3 + verbatim Listing `lst:m16_segtree_walk`. |
| **`[E2]`** | Offline Sweep-Line + Coordinate Compression + BIT (`last_pos` toggle trick) in Sec. 3.2 + $N=6$ trace (`[7, 3, 7, 5, 3, 9]`) + Ex. 7 Part 2 + verbatim Listing `lst:m16_coord_compress`. |
| **`[E3]`** | Modular Affine Lazy Segment Tree (`x -> ax + b mod M`, identity `(1, 0)`, `a*sum + b*len`, composition, $a \ge 0$ for min, 1-line Range-Add + Range-Min `tree_[v] += delta` hook) in Sec. 3.5 + Ex. 9 Part 2 + verbatim Listing `lst:m16_lazy_affine_sum`. |
| **`[E4]`** | Dynamic (Implicit / Sparse) Vector-Pool Segment Tree ($O(Q \log U)$) in Sec. 3.5 + vector-reallocation safety mentor note + verbatim Listing `lst:m16_implicit_segtree`. |
| **`[E5]`** | 2D Fenwick Tree ($O(\log R \log C)$) with 4-term inclusion-exclusion (`\modlink{m04}{Module~04}`) in Sec. 3.1 + verbatim `Fenwick2D` in Listing `lst:m16_fenwick`. |

---

## 2. Clean-Slate Rewritten Sections (Rule 5)
- **Front Matter:** `overviewbox` and `prereqbox` (updated with XOR binary check & $i \ge 1$ `lowbit` precondition + `\modlink`).
- **Section 1 (`1.1`, `1.2`):** Completely rewritten fresh from clean whiteboard.
- **Section 2 (`2.1`, `2.2`, `2.3`):** Completely rewritten fresh from clean whiteboard.
- **Section 3 (`3.1`–`3.5`):** Brand-new canonical Section 3 written fresh from clean whiteboard.
- **Section 4 (`4.1`–`4.6`):** Rewritten with solver inner monologue; Examples 4.3, 4.4, and Step 3–4 of Example 4.6 are newly authored.
- **Section 5 (`5.1`–`5.9`):** New conceptual overviews + mentor notes framing the 9 verbatim Stage-3A C++23 listings.
- **Section 6, 7, 8:** Clean-slate rewritten Pattern Recognition (with 3 disguised vignettes), expanded 14-row Summary table, and complete Glossary.
- **Exercises & Solutions (`Ex 1`–`Ex 15`):** Relocated Ex. 3; upgraded Ex. 1, 4, 5, 11, 13, 14, 15; newly added Ex. 6, 7, 8(2), 9(2).

---

## 3. Numerical Calculations, Traces & Exercises Inventory (For Stage-4 Python Audit)

1. **`prereqbox`:** Prefix sum on `[3, 1, 4, 2]` (`P[4]-P[1] = 10-3 = 7`); `5 ^ 9 = 12`, `12 ^ 5 = 9`; `6 & (-6) = 2`; `ceil(log2(10^5)) = 17`.
2. **Sec. 1.2 ($GL_2(\mathbb{R})$ Counterexample):** $M_1=\bigl(\begin{smallmatrix}1&1\\0&1\end{smallmatrix}\bigr), M_2=\bigl(\begin{smallmatrix}1&0\\1&1\end{smallmatrix}\bigr), \Delta=\bigl(\begin{smallmatrix}2&0\\0&1\end{smallmatrix}\bigr)$: $M_1M_2=\bigl(\begin{smallmatrix}2&1\\1&1\end{smallmatrix}\bigr)$, $M_1\Delta=\bigl(\begin{smallmatrix}2&1\\0&1\end{smallmatrix}\bigr)$, $(M_1\Delta)M_2=\bigl(\begin{smallmatrix}3&1\\1&1\end{smallmatrix}\bigr)$, $(M_1M_2)\Delta=\bigl(\begin{smallmatrix}4&1\\2&1\end{smallmatrix}\bigr)$, $\Delta(M_1M_2)=\bigl(\begin{smallmatrix}4&2\\1&1\end{smallmatrix}\bigr)$.
3. **Sec. 1.2 (Non-Mergeable Counterexamples):** Range median of `[1,2,10]+[100,101,102] -> 55` vs. `[2,2,2]+[101,101,101] -> 51.5`; distinct count `[1,2]+[2,3] -> 3` vs. `[1,2]+[3,4] -> 4`.
4. **Sec. 2.1 (Fenwick $N=8$ & Linear $N=4$):** $A = [3, 2, -1, 6, 5, 4, -3, 3] \implies \text{bit}[1..8] = [3, 5, -1, 10, 5, 9, -3, 19]$; `prefix(7) = 16`; `add(3, +4)` updates `3, 4, 8`; fused $N=4$ build produces `[3, 5, -1, 10]`.
5. **Sec. 2.2 (Recursive $4N$):** $A = [5, 2, 7, 1, 8, 3]$: `set(3, 9)` updates `v=12->9, v=6->8, v=3->3, v=1->2`; `query(1, 4) = min(2, 7, 1) = 1`; $v_{\max}(6) = 13 > 12$.
6. **Sec. 2.3 (Iterative $2N$):** `["a".."f"]` gives `tree[5]="ef", tree[4]="cd", tree[3]="ab", tree[2]="cdef", tree[1]="cdefab"`; `query(1, 5) = "bcde"`; `fig:m16_segtree_iterative` gives `query(1, 5) = 1`.
7. **Sec. 3.1 (Difference BIT & Two-BIT):** Six zeros + `range_add(2, 5, +3)` + `range_add(4, 6, +2)` $\implies A = [0, 3, 3, 5, 5, 2]$, $D = [0, 3, 0, 2, 0, -3]$; Two-BIT at $p=5$: $5\cdot 5 - 9 = 16$; at $p=6$: $6\cdot 2 - (-6) = 18$.
8. **Sec. 3.2 (Coord. Comp. & Offline Sweep):** `[5, 2, 5, 1]` duplicate check; $A = [7, 3, 7, 5, 3, 9]$ offline sweep gives $Q_1=[0, 3] \to 3$, $Q_2=[2, 5] \to 4$.
9. **Sec. 3.3 (BIT Lifting & SegTree Walk):** Zero-gap $A = [3, 0, 0, 2, 0, 4]$ (`bit = [3, 3, 0, 5, 0, 4]`), `lower_bound(4) -> 1-based 4` (`0-based 3`); negative counterexample `[5, -4, 3, 2]` fails at index `3` instead of `1`; `fig:m16_segtree_walk` `[9, 3, 2, 7, 4, 8]`, `find_first(1, 5, 6) -> 3`.
10. **Sec. 3.4 (Seam Closure):** `L=[2,-1] (1,2,1,2)` $\star$ `R=[3,-4] (-1,3,-1,3) = (0,4,0,4)`; all-negative `[-5,-2,-8]` naive `(0,0,0,0)` fails (`0` vs `-2`); min+count `[4,2,2] (2,2)` $\star$ `[2,5] (2,1) = (2,3)`.
11. **Sec. 3.5 (Lazy, GCD, Affine):** `fig:m16_lazy_propagation` `[2,1,4,3,5,2]` `range_add([0,4],+3)` then `query([2,3]) -> 13`; GCD counterexample `[3,5]->[4,6] (gcd 2)` vs `[2,5]->[3,6] (gcd 3)`; Affine `[2,5]` (`sum=7`) with `(2,3)` then `(5,1)` $\to$ composed `(10,16)`, sum `10*7 + 16*2 = 102`.
12. **Worked Examples 4.1–4.6:**
    - Ex. 4.1: `[2,-3,5,1,4,-2,6,3]` $\to$ `bit=[2,-1,5,5,4,2,6,16]`, `add(5,+7)`, `range_sum(3,7) = 21`.
    - Ex. 4.2: `[5,2,6,1,3]` $\to 6$ inversions.
    - Ex. 4.3: Shelves `[4,7,2,9,5,6]`, parcels of size `6` on `[0,5], [0,5], [0,4]` $\to$ shelves `1`, `3`, `6 (not found)`, final `[4,1,2,3,5,6]`.
    - Ex. 4.4: `[-3,4,-2,5]` `MaxSubNode` build `(4,4,7,7)`, `set(2,-10)` $\to$ `tree[1]=(-4,1,5,5)`, `query(0,4).best = 5`, `query(0,3).best = 4`.
    - Ex. 4.5: `[3,1,4,1,5,9]`, `add([0,2],+5)`, `add([2,4],-2)`, `query([1,3]) = 12`.
    - Ex. 4.6: 6-node tree `flat=[4,7,5,3,2,6]`, `+6` on `[4,4]` $\to$ `sub(1)=21, sub(0)=33`, `+5` on `[2,4]` $\to$ `flat=[4,12,10,14,2,6]`, `D=[4,8,-2,4,-12,4]`, `(i-1)D=[0,8,-4,12,-48,20]`, `sub(1)=36, sub(0)=48, sub(2)=8`.
13. **Exercises 1–15:**
    - Ex. 2: `[4,1,5,-2,3,7,0,2]` $\to$ `bit=[4,5,5,8,3,10,0,20]`, `add(3,+5)`, `range_sum(2,7) = 19`.
    - Ex. 4: $v_{\max}(5)=9$, $v_{\max}(6)=13$, $v_{\max}(9)=17$, $v_{\max}(10)=25$; threshold $R = \lfloor N/2 \rfloor > P/4$.
    - Ex. 5: `["p".."u"]` $\to$ `tree[1]="rstupq"`, `query(1,5)="qrst"` (buggy `"qtrs"`).
    - Ex. 6: Six zeros + `add(1,4,+2)` + `add(3,6,+5)` $\to D=[2,0,5,0,-2,0]$, $p=4 \to 18$, $p=6 \to 28$.
    - Ex. 7: `[400,-50,400,10,-50]` $\to 6$ strict inversions; sweep active `{2,3,4}` $\to 3$ distinct on `[1,4]`.
    - Ex. 8: Lifting `[2,0,3,1,0,2,1,1]`, `K=7 -> 1-based 6`; Walk `[9,3,2,7,4,8]`, `find_first(1,5,8) -> 5` (prunes `v=6`).
    - Ex. 9: Affine `a=-1` on `[2,10]` gives true min `-10` vs. wrong `-2`.
    - Ex. 10: `[3,-2,4,-5]` $\to [0,1]=(1,3,1,3)$, $[2,3]=(-1,4,-1,4)$, $[0,3]=(0,5,0,5)$.
    - Ex. 11: `[1,1]`, `add([0,1],+5)`, `assign([0,1],3)`, `sum([0,0])` $\to$ buggy `8` vs. true `3`.
    - Ex. 12: XOR `[6,3,5,1,7,2]` $\to \text{bit}=[6,5,5,1,7,5]$, `range_xor(2,5)=0`; `set(3,9)` ($\Delta=12$) $\to 12$.

---

## 4. Pending `00.problem_solving_guide.tex` Sync Queue (For Coordinator / Phase E5.2)

Please queue the following rows for `learning_materials/00.problem_solving_guide.tex` (in `.agents/plans/learning_materials_editorial_review.md`):

### A. Symptom-First Problem Signal Index Additions
| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
|---|---|---|---|
| ``leftmost index in $[l, r]$ with $A[i] \ge X$'' / bin packing with live updates | Single $O(\log N)$ pruned left-first descent on a Range-Max tree | Recursive Segment Tree Walk (`find_first`) | `\modlink{m16}{Module~16}` |
| ``count distinct elements in $Q$ static ranges $[l, r]$'' (offline) | Sort queries by $r$; keep rightmost copy of each value active at $1$ | Coordinate Compression + Offline Sweep-Line BIT | `\modlink{m16}{Module~16}` |
| ``interleaved range multiply, range add, and range assign mod $M$'' | Unified affine lazy tag $(a, b)$ with identity $(1, 0)$ | Affine Lazy Segment Tree ($4N$) | `\modlink{m16}{Module~16}` |
| ``strictly online point updates and range sums over $[0, 10^9]$'' | On-demand child creation in a flat vector pool ($O(Q \log U)$) | Implicit (Dynamic) Segment Tree | `\modlink{m16}{Module~16}` |
| ``live 2D grid point additions + subrectangle sum queries'' | Nested row/column `lowbit` loops + 4-term inclusion-exclusion | 2D Fenwick Tree (`Fenwick2D`) | `\modlink{m16}{Module~16}` |

### B. False-Friends Disambiguation Refinement
- **Static Prefix Sums (`\modlink{m04}{Module~04}`) vs. Static Segment Tree / Offline Sweep (`\modlink{m16}{Module~16}`):** Clarify that ``zero updates'' alone does NOT guarantee static Prefix Sums --- non-invertible static queries ($\min, \max, \gcd$) require a static Segment Tree (or Sparse Table), and static distinct-element queries require Offline Sweep-Line + BIT.
- **Fenwick Tree vs. Segment Tree (Algebraic Boundary):** Clarify that dynamic Fenwick Trees require a **commutative (Abelian) group** (invertible AND commutative); non-commutative invertible groups like $GL_2(\mathbb{R})$ matrices require a Segment Tree.
