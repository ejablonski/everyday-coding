# Stage 4 Round-1 Consolidated Revision List — `m12` (`learning_materials/12.bit_manipulation_and_bitmasks.tex`)

All `5/5` standalone C++23 listings (`sec5_code.tex`), all `[B1]`–`[B6]` blockers, canonical preamble sync, `m12_` label scoping, `\modlink` boundaries, print-native/platform-agnostic rules, and `22/22` Python math suites passed cleanly. Resolve these **14 surgical items** cleanly for Round 2 (`VERDICT: PASS` gate). Do NOT alter any tested C++23 code in Section 5 or add unrelated new topics.

---

## Precision & Mathematical Accuracy (`post-scholar` + `post-human` + `post-tech-visual`)

- **`[R1-1]` `std::bit_width(x)` Return Type (Sec. 2.4 & Sol. 3):**
  - Replace the inaccurate claim that `std::bit_width(x)` returns an *unsigned* `int` in C++20/23. State accurately that **original (pre-LWG-3656) C++20 returned unsigned `T`** (so `std::bit_width(0U) - 1` wrapped to `UINT32_MAX`/`UINT64_MAX` on 32/64-bit types), whereas **C++23 (LWG 3656, retroactive DR to C++20) standardized signed `int`**, so `static_cast<int>(std::bit_width(x)) - 1` guarantees portable `-1` on `$x = 0$` across both standards and guards against accidental unsigned subtraction.
- **`[R1-2]` Exact Contiguous Subarray/Substring Count (Sec. 2.5 Pattern 4 & Ex. 4.2):**
  - Replace `$\binom{N}{2}$` with `$\binom{N+1}{2} = N(N+1)/2$` where counting all non-empty contiguous subarrays/substrings `$[L, R]$` (`$0 \le L \le R < N$`, including all `$N$` single-element ranges `$L = R$`).
- **`[R1-3]` Non-Negative Precondition & AND/OR Verification on Pairwise Bitwise Sums (Sec. 2.6 Ledger Pattern 2):**
  - Explicitly state the precondition *"for non-negative `$B$`-bit integers `$A[i] \in [0, 2^B - 1]$`"* at the opening of Ledger Pattern 2 (since negative two's complement bit `$B-1$` carries weight `$-2^{B-1}$`).
  - Gloss `$\frac{c_1(c_1 - 1)}{2} = \binom{c_1}{2}$` in plain English and add a crisp quick verification of Pairwise AND and Pairwise OR sums on `[1, 3, 5]` alongside the XOR check.
- **`[R1-4]` Bit-Migration `$d$` Definition, Explicit Square Expansion & Zero Raw `iff` (Sec. 2.6 & Whole File):**
  - In Sec. 2.6 Ledger Pattern 3, define `$d > 0$` explicitly as the total weight of columns where `$v$` has `$1$` and `$u$` has `$0$` (so `$(u \mid v, u \mathbin{\&} v) = (u + d, v - d)$` is crystal clear), and write out the intermediate square expansion `$(u^2 + 2ud + d^2) + (v^2 - 2vd + d^2) - (u^2 + v^2) = 2d(u - v + d)$`.
  - Search the entire `.tex` file and replace every standalone raw `iff` (e.g., Sec. 2.4, Sec. 2.6, Solutions) with plain-English `if and only if`.

---

## Pedagogical Depth & Whiteboard Walkthroughs (`post-human` Veto Gate)

- **`[R1-5]` Column Ledger Mod-`$K$` Mini-Trace (Sec. 2.6) + New Negative Mod-`$3$` Worked Example (Sec. 4):**
  - Inside Sec. 2.6 Ledger Pattern 1, add a concrete numeric mini-trace (e.g., 4-bit column counts mod 3) showing how bit-by-bit `% 3` isolates the unique element.
  - Add a dedicated **Worked Example in Section 4** (making 8 worked examples total) for **Column Ledger Mod-`$3$` with Negative 32-Bit Integers** (e.g., `[-4, 5, -4, -4]` or `[6, -5, 6, 6]`), tracing bit 31 (`sign bit`) and unsigned assembly + `std::bit_cast<std::int32_t>` step by step so Practice Sheet `ex10` is fully prepared.
- **`[R1-6]` Subarray XOR Equals `$K$` Concrete Trace & Orphan Guard (Sec. 2.5 Pattern 4, Page 14):**
  - Add `\Needspace*{6\baselineskip}` immediately before `\textbf{Pattern 4: Count Subarrays with XOR Equal to $K$ (Prefix XOR + Hash Map).}` to eliminate the 1-line orphan at the bottom of Page 14.
  - Replace the flat *"Suppose you must count..."* opener with an engaging hook and walk through a concrete 4-element trace (`$A = [4, 2, 2, 6], K = 6$`, verifying every `pref`, `pref ^ K`, and `freq` update step by step, and highlighting `freq[0] = 1` + query-before-increment for `$K = 0$`).
- **`[R1-7]` Range Bitwise AND No-Overshoot Proof (Sec. 2.3):**
  - Add 2 crisp sentences invoking the Dominance Law: at the highest differing bit `$p$` (`$L$` has `$0$`, `$R$` has `$1$`), `$R > L$` holds while bit `$p$` stays ON, and the exact step clearing bit `$p$` lands on `$[\text{common prefix}]\,0\dots 0 \le L$`, halting the loop immediately before any shared-prefix bit can be touched.
- **`[R1-8]` Bitwise Log-Trick Adjacency Proof, Suffix AND Mirror & Non-Monotonic XOR Counterexample (Sec. 2.7):**
  - Add a short paragraph proving why nested-subset monotonicity (`$x \subseteq (v_1 \mid x) \subseteq \dots$`) keeps equal suffix OR values strictly adjacent in the compressed vector (bridging directly to Listing 5.3's `next.back().first == combined` without a hash map).
  - Give suffix bitwise AND a crisp 2-sentence mirror note (`$1 \to 0$` only, at most `$B + 1$` distinct values).
  - Add a `\breaksbeat` explaining why bitwise XOR is non-monotonic (bits toggle back and forth, allowing `$N$` distinct suffix values and collapsing to `$O(N^2)$`).
- **`[R1-9]` SOS DP Disguised Cold-Problem Hook & In-Place Safety Proof (Sec. 3.5):**
  - Replace the abstract *"Suppose you are given an array `$f[0 \dots 2^N - 1]$`..."* opener with a vivid disguised cold problem (e.g., counting pairs `$(x, y)$` with `$(x \mathbin{\&} y) == 0$` by storing `$f[x] = \text{freq}[x]$` and querying `$F[\text{full\_mask} \oplus x]$`—all subsets of `$x$`'s complement!).
  - Add 2 crisp sentences explaining why in-place `f[mask] += f[mask ^ (1 << bit)]` never corrupts values still needed in the same pass: every read accesses a mask with bit `bit` `$= 0$`, and every write updates a mask with bit `bit` `$= 1$`—two strictly disjoint halves!
  - Enrich the concrete trace (e.g., show the `$N = 2$` `$2 \times 2$` grid mapping explicitly or step through an `$N = 3$` cube example cleanly).
- **`[R1-10]` `std::bitset<N>` Bitstring Shift Trace, 0/1 Guarantee & Split Table 5 Complexity Row (Sec. 3.6 & Sec. 7):**
  - Show the explicit binary bitstring shift progression (`$00000000001_2 \to 00000000101_2 \to \dots$`) for `[2, 3, 5]` in Sec. 3.6.
  - Add 2 sentences explaining why `dp |= (dp << w)` reads the pre-update snapshot of `dp` before writing back, automatically enforcing 0/1 (at most one copy of each item) rather than unbounded reuse.
  - Clarify dense graph triangle counting cost: intersecting `adj[u] & adj[v]` across edges costs `$O(E \cdot N / 64) \le O(N^3 / 64)$` time and `$O(N^2 / 64)$` space.
  - In Sec. 7 (`tab:m12_complexity_reference`), split the combined `std::bitset` row into two exact rows: `std::bitset<M> 0/1 Subset Sum` (`$O(N \cdot M / 64)$` time, `$O(M / 64)$` space) and `std::bitset<N> Graph Intersections` (`$O(N / 64)$` per pair / `$O(N^3 / 64)$` triangles, `$O(N^2 / 64)$` space).

---

## Visual, Layout & `SKILL.md` Hygiene (`post-tech-visual`)

- **`[R1-11]` Two Inline `\texttt` Right-Margin Overflows (Pages 11 & 22):**
  - Sec. 2.3 (Page 11): Place `while (m != 0) { int i = std::countr_zero(m); ... m &= m - 1; }` on its own centered/indented code line (matching Sec. 3.2's loop line) so it never bleeds past the right margin.
  - Sec. 3.2 (Page 22): Split the long inline `\texttt{weights[lsb] > capacity - sub\_sum[prev]}` into `\texttt{weights[lsb]} $>$ \texttt{capacity - sub\_sum[prev]}` so LaTeX wraps cleanly inside `\textwidth`.
- **`[R1-12]` Figure 8 (`fig:m12_tsp_bitmask_dp`) Vertical Clearance (Page 26):**
  - Shift `Path A` label up to `y = 3.26` (stage headers to `3.80`, outer frame top to `4.72`) and shift `Path B` label down to `y = -1.04` (bottom callout bar to `[-2.90, -1.60]`, outer frame bottom to `-3.16`) so `Path B` sits with clean breathing room below `dp[0101][2]` and `dp[0111][1]`.
- **`[R1-13]` Sec. 7 `xltabular` Gray-Shaded Caption Band (Page 50):**
  - Place `\hiderowcolors` immediately before `\begin{xltabular}` and `\showrowcolors` immediately after `\endhead` (keeping `\rowcolor{primaryblue!10}` on the header row), so Table 5's caption renders cleanly on crisp white while body rows keep alternating zebra striping.
- **`[R1-14]` Singular `\idxterm` Taxonomy & Exercise 14 Title Clearance (Page 55):**
  - Change `\idxterm{Prefix Sums!XOR}` -> `\idxterm{Prefix Sum!XOR}`.
  - Shorten Exercise 14's title from `Why Bit Migration Never Shrinks Sum of Squares ($A, B \ge 0$)` to `Bit-Migration Sum-of-Squares Gain ($A, B \ge 0$)` for comfortable horizontal clearance before `Answer: p. XX` (safe even on 3-digit book page numbers).
