# Stage-3B Writer Handoff — `m13` (`learning_materials/13.two_pointers_and_sliding_window.tex`)

**Author:** Prose & Teaching Writer (`prose-writer`, clean context)  
**Target File:** `learning_materials/13.two_pointers_and_sliding_window.tex`  
**Automated Check:** `python3 learning_materials/verify_learning_materials.py learning_materials/13.two_pointers_and_sliding_window.tex --strict-dir --cpp` $\rightarrow$ **`[PASS]` (`cpp_checked=5`, `0` errors, `0` warnings)**.  
**Verbatim Integration:** All `5` standalone C++23 listings from `stage3/sec5_code.tex` and all `7` TikZ figures from `stage3/diagrams.tex` embedded **100% verbatim** (verified programmatically). All `4` historical Version History rows preserved **100% verbatim**; one concise print-native `2026-12-26` row appended.

---

## 1. Master Issue Resolution Map (`[B1]`–`[B5]`, `[M1]`–`[M18]`, `[E1]`–`[E5]`)

### Blockers (`[B1]`–`[B5]`)
- **`[B1]` Canonical 9-Section Architecture:** Merged legacy Opposite-Direction + Fast/Slow into **Section 2 (Two-Pointer Techniques)**, promoted Sliding Window Patterns to **Section 3**, and restored Sections `4`–`9` + 3 unnumbered Back-Matter sections (`Practice Sheet`, `Solutions`, `Version History`).
- **`[B2]` Solution 1 Math Fix:** Corrected `sol:ex1`: `while (L <= R && ...)` bounds `L++` at $N$ ($N - 1$ for strict `L < R`); removed the false length-2 counterexample and replaced with `[0, ..., 0, 100]` (sum $\le 50 \implies \frac{N(N+1)}{2} = \Theta(N^2)$) plus explicit analysis of resetting `L = 0` on empty windows (infinite loop inside `while`, or $\Theta(N^2)$ once per outer $R$).
- **`[B3]` Listing 5 `#include <algorithm>` & `k + 1` Wrap:** Embedded verified Listing 5.5 verbatim (`#include <algorithm>`, `freq.reserve(k < nums.size() ? k + 1 : nums.size())`).
- **`[B4]` Spoiled Exercises 6 & 9 Replaced:** Replaced Ex. 6 with fresh multi-shrink zero-containing trace `[1, 0, 4, 2, 1, 5, 1]`, sum $\ge 6$ (`best = 2`); replaced Ex. 9 with a 3-bug C++23 `Debug` bug-hunt (no `#include` so `--cpp` skips it cleanly) covering forward Three-Sum skip (`[-1,-1,2]`), missing `std::max` on `last_plus_one` (`"abba"`), and inclusive `std::size_t high--` underflow (`[2]` / `[2,2,2]`).
- **`[B5]` Prose-to-Code Parity on 3 Core Mechanisms:** Fully derived and hand-traced in Section 3 before Sections 4–5: (a) grocery debt ledger `need`/`missing` in Sec. 3.3 (`"ABBC"` / `"ABC"` + asymmetric expand/shrink `if` order), (b) `last_plus_one` jump + `std::max` guard in Sec. 3.2 (`"abba"`), and (c) `diff[256]` + `nonzero` zero-crossing sandwich in Sec. 3.1 (`"aab"` / `"ab"` and `"cbaebabacd"` / `"abc"`).

### Major Findings (`[M1]`–`[M18]`)
- **`[M1]` Preamble & Front Matter:** Synced preamble verbatim with `canonical_preamble.tex` (`headheight=22pt`, `hyperref` after `tikz`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` on `notationbox`, `\whybeat`, `\providecommand{\modlink}[2]{#2}`, full `lstset` `morekeywords[2]`). Removed `\footnotesize` / `\vspace{-6pt}` front-matter hacks and added `\clearpage` before `prereqbox` so Page 1 never strands a stub.
- **`[M2]` Prefixed Labels & Figure Citations:** All `45` labels obey scoping (`m13_*` on every non-`sol:` label); all `7` figures (`fig:m13_*`) cited with `Figure~\ref{fig:m13_...}` in their owning subsections.
- **`[M3]` `\modlink` & `\idxterm` Hygiene:** All external module mentions (`m02`, `m04`, `m08`, `m10`, `m11`) wrapped in `\modlink{mXX}{Module~XX}`. Added `18` Title Case, singular, max 2-level, `makeindex`-safe `\idxterm{...}` entries.
- **`[M4]` Figure Anchoring, Rhythm & Practice Sheet Balance:** Anchored all `7` `[htbp]` figures cleanly inside their owning subsections (`fig:m13_fixed_window` in 3.1, `fig:m13_variable_window` in 3.2, `fig:m13_atmost_exact_trick` in 3.4); shortened Ex. 10 title to `At Most $K$ Character Replacements`; inserted `\clearpage` between Ex. 11 and Ex. 12 for a clean `3 + 3` Practice Sheet balance.
- **`[M5]` Byte-Safe Anagrams & Signed Widths:** Integrated verified Listing 5.3 (`std::array<std::ptrdiff_t, 256>`, `static_cast<unsigned char>`) and Listing 5.5 (`std::ptrdiff_t` `need`) verbatim, explained in Sec. 3.1 & 5.3/5.5.
- **`[M6]` Dutch National Flag Subsection & Listing:** Added dedicated Sec. 2.5 with 4-region invariant, half-open `high = N` underflow protection, unclassified-width $O(N)$ termination proof, why `A[low] == 1` when `low < mid`, `[2, 1, 0, 2, 0]` trace, `fig:m13_dutch_flag`, and Listing 5.2 `dutch_national_flag`.
- **`[M7]` Floyd Rigor, Unified `$d$`, Phase 3 $\lambda$ & $K$-Step Jump:** Unified offset notation on `$d$` and tick `$t$` everywhere; added speed `1 & 2` vs. `1 & 3` counterexample ($\mu = 1, \lambda = 4$); proved `< \lambda` meeting and Phase 2 non-early-collision uniqueness; derived $t = \lceil \mu / \lambda \rceil \cdot \lambda$ with ceiling gloss; summed $O(\mu + \lambda)$ + $O(L)$ acyclic; added Phase 3 $\lambda$ and $K$-step jump formula + Listing 5.2 `find_cycle_info` / `advance_k_steps`.
- **`[M8]` Canonical Template A + Variable Window Proofs:** Integrated Listing 5.4 `longest_with_at_most_k_zeros` (`right + 1 - left`); fixed Template B post-loop invariant to $L = L^*(R) + 1$ with 2-line dominance proofs for Templates A and B, `L <= R` guard, and `non_neg_nums[i] >= 0` precondition.
- **`[M9]` Pair Sum & Container Closure + Three-Sum Honesty:** Motivated $(0, N-1)$ vs. $(0, 1)$; added inductive global-optimality closure for Sorted Pair Sum and Container With Most Water (`h[i] >= 0`); justified advancing both `L++` and `R--` in Three-Sum; stated honest Three-Sum space ($O(\log N)$ in-place introsort stack / $O(N)$ working copy) across Sec. 2.2, 5.1, and 7; noted 64-bit `3 * A[i] > T` early stop.
- **`[M10]` Read/Write Deduplication Proof & Live Bug:** Replaced example-less beat in Sec. 2.4 with concrete `[1, 1, 1, 2, 2]` ($k = 2$) trace showing the sorted sandwich $A[w-k] \le \dots \le A[r]$ and live failure of naive `A[r - 2]` after overwrite.
- **`[M11]` Exact-$K$ Precision & Complexity Honesty:** Started telescoping at $E(0)$ with $\text{atMost}(-1) = 0$; stated downward-closure precondition; explained unique-right-endpoint partition (zero double-counting); glossed $L_K(R)$; qualified `std::unordered_map` as $O(N)$ expected (noting deterministic $O(N)$ flat-vector alternative on $[0, V]$).
- **`[M12]` Fixed Window Preconditions, Negatives & $\Sigma$:** Added $1 \le K \le N$ and explicit $S_R$; explicitly stated fixed-size sum windows work with negatives; defined $\Sigma$ in Sec. 3 `notationbox` and Sec. 7 legend; unified Sec. 7 complexity to $O(N + M + \Sigma)$ with justification.
- **`[M13]` Worked Example Proofs & Surplus Ledger:** Added Pigeonhole + in-degree (`0` has in-degree `0` $\implies \mu \ge 1$; entry has in-degree $\ge 2$) proof + Phase 3 $\lambda = 3$ in Example 4.4; added formal `need`/`missing` formulas and explicit `need('A','B','C')` surplus table in Example 4.5.
- **`[M14]` Bulk Inequality, Multiplicity & $k$-Sum:** Taught `ans += R - L` (`A[L] + A[R] <= T` and triangles `A[L] + A[R] > A[k]`) and duplicate multiplicity ($c_L \cdot c_R$ vs. $\binom{m}{2}$) in Sec. 2.1, plus $O(N^{k-1})$ $k$-Sum reduction in Sec. 2.2.
- **`[M15]` Replacement Exercises 4 & 7 + Sol. 14 Qualifiers:** Replaced Ex. 4 with move-zeros in-place (stable read/write vs. unstable half-open tail swap on `[0, 3, 0, 1, 5, 0, 2]`); replaced Ex. 7 with fresh `[2, 1, 2, 3, 2]` + deriving $\text{atLeast}(K) = \frac{N(N+1)}{2} - \text{atMost}(K - 1)$; added precision qualifiers ($D \ge 0$, `L < R`, $R - L$ excluding $i = R$, expected $O(N)$, $P \le 1 \implies 0$, overflow-safe division check) to Sol. 14.
- **`[M16]` Multiplicative & Non-Invertible Windows:** Added Subarray Product $< P$ ($P \le 1$ guard, zero-reset, overflow-safe `prod > (limit - 1) / x`) and $B$-bit column counters for bitwise `OR`/`AND` in Sec. 3.2, traced in Ex. 4.7B, and implemented in Listing 5.4.
- **`[M17]` Section 6 Decoys & Section 8 Glossary:** Added "Three Decoys That Fool Almost Everyone" box in Sec. 6; fixed *Functional Graph* wording (*"in a finite functional graph..."*) and completed all missing concept and symbol entries in Sec. 8.
- **`[M18]` Minor Precision Polishes:** Updated prereq/Sec. 1 wording ("$\frac{N(N+1)}{2}$ non-empty subarrays", "non-negative integer $k$", $0 \le L \le R + 1 \le N$); replaced $O(N \log R)$ with $O(N \log V)$ and glossed `FFFTTT`; introduced plain-English "shrink-safe (downward-closed)" / "expand-safe (upward-closed)"; fixed Three-Sum guard count; separated Sec. 4 worked examples cleanly with `\medskip`.

### Accepted Expansions (`[E1]`–`[E5]`)
- **`[E1]` Sign-of-Change Pointer Geometry Compass:** Added Sec. 1.3 contrasting opposite-direction sums $A[L]+A[R]$ vs. same-direction differences $A[R]-A[L]$.
- **`[E2]` Trapping Rain Water ($O(1)$ Space):** Added to Sec. 2.3 with running-extremum dominance proof, `[2,0,3,1,2]` quick trace, contrast with `\modlink{m11}{Module~11}` monotonic stack, `fig:m13_trapping_rainwater`, Example 4.3 (`[4,2,0,3,2,5] -> 9`), and Listing 5.1 `trap_rain_water`.
- **`[E3]` Lead-Lag & Two-Sequence Pointers:** Added Sec. 2.6 covering $k$-th from end / midpoint, sorted merge + backward in-place merge, sorted interval intersection trace, subsequence matching, and Listing 5.2 `intersect_sorted_intervals` / `is_subsequence`.
- **`[E4]` Complementary & Circular Windows:** Added to Sec. 3.1 (`fig:m13_fixed_window` bottom panel, circular `[5,-2,3,4], K=3 -> 12`) and reinforced in disguised Example 4.7A (`[6,2,3,4,7,2,1,7,1], K=3 -> 14`).
- **`[E5]` Non-Shrinking High-Water-Mark Window & 3-Pointer Note:** Added non-shrinking `if`-step optimization (`"AABCAA", K=1 -> 3`) + explicit validity scope warning in Sec. 3.2, and 2-pass vs. 3-pointer streaming engineering note in Sec. 3.4.

---

## 2. Clean-Slate Rewritten Sections (Rule 5)
- **Front Matter:** Energized `overviewbox`, clean `\small\tableofcontents`, expanded `prereqbox` (with `\clearpage` prevention of Page-1 orphan stub).
- **Section 1 (Foundations):** Full rewrite (`1.1` Four Geometries, `1.2` Burst-Shrink Transit-Token Budget, `1.3` Sign-of-Change Compass).
- **Section 2 (Two-Pointer Techniques):** Full rewrite of `2.1`–`2.7` (merging legacy Sec. 2 & Sec. 3 and adding Trapping Rain Water, standalone Dutch National Flag, Two-Sequence/Lead-Lag, and Floyd Phase 3 + $K$-step jump).
- **Section 3 (Sliding Window Patterns):** Full rewrite of `3.1`–`3.5` (Fixed + Anagrams + Complementary/Circular, Variable Templates A/B + Jumps + High-Water-Mark + Products/Bitwise, brand-new Deficit Counter `3.3`, upgraded Exact-$K$ `3.4`, Monotonicity Litmus Test `3.5`).
- **Section 4 (Worked Examples):** Full rewrite of all `7` examples opening with **Solver's Inner Monologue** (`4.1`–`4.7`).
- **Section 5 Bridges, Section 6–8 Upgrades, Practice Sheet & Solutions:** Warm whiteboard code bridges, Sec. 6 Decoys box + expanded table, Sec. 7 16-row `xltabular` with `\endhead`, complete Sec. 8 Glossary, refreshed Ex. 4, 6, 7, 9, 12, 13 and Sol. 1, 4, 6, 7, 9, 12, 13, 14.

---

## 3. New & Updated Numerical Calculations for Stage-4 Python Audit
1. **Sec. 1.2 Burst Shrink:** `A = [1, 1, 1, 1, 1, 1, 1, 1, 10]`, sum $\le 10$ $\rightarrow$ `R = 0..7` ($0$ shrinks, sum $8$), `R = 8` ($8$ shrinks, `L = 8`, sum $10$); total moves $9 + 8 = 17 \le 18$.
2. **Sec. 2.1 Bulk Inequality & Multiplicity:** Pairs $\le 10$ in `[1, 3, 4, 6, 8, 11]` $= 7$; triangles in `[2, 3, 4, 5]` $= 3$; pairs summing to $6$ in `[1, 2, 2, 3, 3, 3, 4, 4, 5]` $= 1\cdot 1 + 2\cdot 2 + \binom{3}{2} = 8$.
3. **Sec. 2.3 Container & Rain Water:** 4-wall `[1, 5, 4, 3]` $\rightarrow$ best area $6$; Rain Water `[2, 0, 3, 1, 2]` $\rightarrow 3$; Example 4.3 `[4, 2, 0, 3, 2, 5]` $\rightarrow 0+2+4+1+2+0 = 9$.
4. **Sec. 2.4 Dedup Overwrite Bug:** `[1, 1, 1, 2, 2]`, $k = 2$: correct `A[w-2]` $\rightarrow [1,1,2,2]$ ($w = 4$); buggy `A[r-2]` $\rightarrow [1,1,2]$ ($w = 3$).
5. **Sec. 2.5 Dutch National Flag (Half-Open `high = N`):** `[2, 1, 0, 2, 0]` $\rightarrow [0, 0, 1, 2, 2]$ in 5 steps; Ex. 12 `[2, 0, 2, 1, 1, 0]` (`high = 6`) $\rightarrow [0, 0, 1, 1, 2, 2]$ in 6 steps.
6. **Sec. 2.6 Interval Intersection:** `{[0,2],[5,10],[13,23]} \cap {[1,5],[8,12],[15,24]} = {[1,2],[5,5],[8,10],[15,23]}`.
7. **Sec. 2.7 Floyd Speed `1 & 3` Counterexample & Jump:** `0->1->2->3->4->1` ($\mu = 1, \lambda = 4$) collides at $t = 2$, node $2$, Phase~2 loops forever; on `fig:m13_floyd_cycle` ($\mu = 2, \lambda = 4$), $K = 100 \rightarrow$ node $4$; Ex. 13 ($\mu = 3, \lambda = 5$), $K = 100 \rightarrow$ node $5$.
8. **Sec. 3.1 Anagrams, Complementary & Circular:** `"aab"`/`"ab"` match at $1$; `"cbaebabacd"`/`"abc"` matches at $0, 6$; `[2,1,5,1,3,2]` ($K = 2$) max outer $= 14 - 9 = 5$; circular `[5,-2,3,4]` ($K = 3$) max sum $= 12$.
9. **Sec. 3.2 Variable Windows:** At most $1$ zero on `[1,0,1,1,0,0,1]` $\rightarrow 4$; `"abba"` jump bug (`3` vs `2`); non-shrinking `"AABCAA"`, $K = 1 \rightarrow 3$.
10. **Sec. 3.3 & Ex. 4.5 Deficit Ledger:** `"ABBC"`/`"ABC"` $\rightarrow 4$; `"ADOBECODEBANC"`/`"ABC"` explicit `need(A,B,C)` transitions (`need['B'] = -1` at `R = 9`, restored to `0` on drop of `S[3] = 'B'`, best `"BANC"`, len $4$).
11. **Ex. 4.7 Disguised Cold-Start:** Cards `[6, 2, 3, 4, 7, 2, 1, 7, 1]`, $K = 3$, total $33$, min inner 6-window `[1..6]` $= 19 \implies$ max outer $= 14$; Product $< 100$ on `[10, 5, 2, 6]` $= 1 + 2 + 2 + 3 = 8$.
12. **Replaced Exercises:**
    - **Ex. 1 (`sol:ex1`):** `[0, ..., 0, 100]` (sum $\le 50$) $\rightarrow \frac{N(N+1)}{2}$.
    - **Ex. 4 (`sol:ex4`):** `[0, 3, 0, 1, 5, 0, 2]` $\rightarrow$ stable `[3, 1, 5, 2, 0, 0, 0]`, unstable `[2, 3, 5, 1, 0, 0, 0]` in $3$ swaps.
    - **Ex. 6 (`sol:ex6`):** `[1, 0, 4, 2, 1, 5, 1]`, sum $\ge 6 \rightarrow$ best $= 2$.
    - **Ex. 7 (`sol:ex7`):** `[2, 1, 2, 3, 2]` $\rightarrow \text{atMost}(2) = 11$, $\text{atMost}(1) = 5$, $\text{exact}(2) = 6$, $\text{atLeast}(2) = 15 - 5 = 10$.

---

## 4. Pending `00.problem_solving_guide.tex` Sync Queue Rows (For Phase E5.2)

Append the following exact bullet rows under the **Pending `00.problem_solving_guide` Sync Queue** in `.agents/plans/learning_materials_editorial_review.md`:

- **`m13` (Complementary & Circular Sliding Windows):** Add Symptom-First Signal Index row mapping *"pick $K$ items from either end / minimum removals from both ends / wrap-around length-$K$ slice"* $\rightarrow$ Complementary inner window ($N - K$) or circular modulo index $r \bmod N$ (`\modlink{m13}{Module~13}`).
- **`m13` (Sorted Pair Differences & Bulk Inequality Counting):** Add Signal Index / False-Friends clarification distinguishing sorted pair *sums* $A[L] + A[R]$ (opposite-direction converging pointers, plus bulk `ans += R - L` for $\le T$ or triangles) from sorted pair *differences* $A[R] - A[L] \le D$ (same-direction sliding window) (`\modlink{m13}{Module~13}`).
- **`m13` (Two-Sequence & Lead-Lag Pointers):** Add Signal Index row mapping *"merge two sorted arrays in place / intersect two sorted interval lists / subsequence check / $k$-th from end of linked list"* $\rightarrow$ Two-Sequence ($O(N + M)$) & Lead-Lag Pointers (`\modlink{m13}{Module~13}`).
- **`m13` (Trapping Rain Water False-Friend Pair):** Add False-Friends disambiguation entry pairing $O(1)$-space Converging Running-Max Dominance (`\modlink{m13}{Module~13}`, column-by-column when random access exists) vs. $O(N)$-space Monotonic Stack (`\modlink{m11}{Module~11}`, horizontal layer-by-layer streaming).
- **`m13` (Floyd Phase 3 Period $\lambda$ & $K$-Step Functional Graph Jump):** Confirm/cross-check `00A` signal row for *"state after $10^{18}$ deterministic transitions in $O(1)$ space"* maps directly to Floyd Phases 1--3 (`entry, \mu, \lambda`) + $f^{(\mu + (K-\mu)\bmod\lambda)}(x_0)$ (`\modlink{m13}{Module~13}` + `\modlink{m02}{Module~02}`).
