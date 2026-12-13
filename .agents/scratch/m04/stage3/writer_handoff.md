# Stage 3B Writer Handoff — Module 04 (`m04`): `learning_materials/04.sequences_and_series.tex`

- **Updated Source:** `learning_materials/04.sequences_and_series.tex`
- **Build / `00.problem_solving_guide.tex` Status:** Not compiled or edited in Stage 3B (deferred to Stage 4 and Coordinator Sync Queue per instructions).
- **Stage 3A Artifacts Embedded Verbatim:**
  - All 5 C++23 listings from `.agents/scratch/m04/stage3/sec5_code.tex` embedded verbatim in Section~5.
  - All 5 TikZ figures (`fig:m04_prefix_sum_2d`, `fig:m04_diff_array`, `fig:m04_nicomachus_tiling`, `fig:m04_prefix_hashmap`, `fig:m04_diff_array_2d`) from `.agents/scratch/m04/stage3/diagrams.tex` embedded verbatim (one non-ASCII em-dash in a TikZ comment inside `fig:m04_diff_array` normalized to ASCII `---`).
  - Kept Figures 1 & 2 labels renamed to `fig:m04_gauss_pairing` and `fig:m04_prefix_sum_1d`, with all `\ref{...}` updated (zero dangling references).

---

## Clean-Slate Rewritten Sections (Rule 5)
- **Front Matter (`overviewbox`):** Rewritten in warm, curious mentor voice.
- **Section 1 (Foundations):** Clean-slate rewrite around the $N = 10^9$ / $10^{12}$ loop vs.\ $O(1)$ collapse hook; eliminated `prereqbox` duplication.
- **Section 2.1 (Arithmetic Progressions):** Clean-slate rewrite around the milepost fencepost puzzle, unambiguous AP membership sign rule ($d = 0$ vs.\ $d \neq 0$), and disguised health-check scheduling example.
- **Section 2.3 (Sums of Squares & Cubes):** Clean-slate rewrite around the $8 \times 8$ chessboard squares puzzle, motivated $(k+1)^3 - k^3$ derivation, 4-line inductive + visual (`fig:m04_nicomachus_tiling`) proof of Nicomachus's Theorem, and $\sum_{i=1}^{10}(2i^2+3i)$ linear combination walkthrough.
- **Section 2.4 (Finite Geometric Series) + New Section 2.5 (Infinite Geometric Series & Convergence):** Clean-slate rewrite hooking with the chessboard-and-wheat fable, self-similarity intuition, iterative-doubling bridge matching Listing~5.1, promoted Infinite Geometric Series subsection with $a \neq 0$ / $|r| < 1$ preconditions and alternating $r = -1/2$ bounce trace.
- **Section 3.5 (Telescoping Sums):** Clean-slate rewrite teaching the recognition reflex across forward partial fractions (gap $d$), stride-$2$ cancellation, square-root conjugates, and factorial differences.
- **Section 4 (Worked Examples):** Clean-slate rewrite of all 6 worked examples as cold-problem walkthroughs narrating the naive bottleneck, structural pivot, and step-by-step execution.

---

## Checklist Mapping (`[B1]`--`[B4]`, `[M1]`--`[M12]`, `[E1]`--`[E4]`)

### Blockers
- **`[B1]` Formulaic Cadence & Box Fatigue:** Varied openings (milepost puzzle, Gauss story, chessboard squares, wheat fable, divisor-loop mystery, highway mile markers, shuttle bus), broke triple-stacked boxes with warm narrative bridges, and kept paragraphs to 4--5 rendered lines.
- **`[B2]` Prefix Sum + HashMap Pattern:** Added dedicated Section~3.3 with `fig:m04_prefix_hashmap`, `freq[0] = 1` + query-before-increment invariants, negative-safe mod-$k$ variant `((pref % k) + k) % k`, `0 -> -1` earliest-index longest-subarray variant, Example~4.4, Listing~5.3, and inline `Debug` Exercise~6 + Practice Sheet `Twist` Exercise~12.
- **`[B3]` Prose-to-Code Parity on `geometric_sum`:** Taught and hand-traced the exact $O(\log(n+1))$ iterative-doubling `(step_sum, step_pow)` recurrence on $a=1, r=3, n=4$ (`count = 5 = 101_2`) in Section~2.4 before embedding Listing~5.1 (`geometric_sum(1, 2, 62) == INT64_MAX`, `geometric_sum(1, 10, 18) == 1'111'111'111'111'111'111`).
- **`[B4]` Section 4 Cold-Problem Inner Monologue:** Rewrote all 6 worked examples with cold-problem thought -> bottleneck -> pivot -> execution; replaced filler Example~4.5 with Prefix Sum + Hash Map (Example~4.4); retitled Example~4.3 neutrally (*"Sum of Multiples of 3 or 5 Below 1,000"*).

### Majors
- **`[M1]` Section 1 & Table Annotation:** Removed `prereqbox` duplication; annotated Section~1.2 table (`$O(1)$ (or $O(\log n)$ for powers)`, `$\sim 10^{18}$ (mod $M$ / big-int)`).
- **`[M2]` AP Membership Sign Rule:** Explicit $d = 0$ ($x = a_1$) and $d \neq 0$ ($d \mid (x - a_1)$ and $\frac{x - a_1}{d} \ge 0$, $n = \frac{x - a_1}{d} + 1 \ge 1$) rules with increasing and decreasing traces.
- **`[M3]` Gauss Story, Odd-Squares & Triangular Numbers:** Opened Section~2.2 with full Gauss story, defined triangular numbers $T_n$, noted $n \ge 1$ ($S_0 = 0$), and paired $1 + 3 + \dots + (2n-1) = n^2$ with the nested L-shaped borders picture.
- **`[M4]` Sums of Squares & Nicomachus Proof:** Motivated $(k+1)^3 - k^3$, showed $n = 3$ cancellation with forward pointer to Section~3.5, proved Nicomachus's Theorem both inductively (4 lines) and visually (`fig:m04_nicomachus_tiling`), and traced $\sum_{i=1}^{10}(2i^2+3i) = 935$.
- **`[M5]` Geometric Series, Convergence & Notation Collision:** Resolved $S_n$ vs.\ $G_n = \sum_{i=0}^{n} ar^i$, defined $a_{i+1} = r \cdot a_i$ (noting $a_i \neq 0$ for ratio and $0^0 = 1$ convention), promoted Section~2.5 with $a \neq 0$ precondition and $r = -1/2$ bounce trace.
- **`[M6]` 1D Prefix Sums, Loop Invariant, Prefix XOR & Prefix-Suffix Split:** Highway mile-marker hook, plain-English definition of *Loop Invariant*, and dedicated Section~3.2 covering invertibility, `PrefixXor1D`, and division-free `product_except_self`.
- **`[M7]` 2D Prefix Sums & Figure Fixes:** Added row-by-row 1D prefix motivation ($O(R)$ per query), local `notationbox` with base cases $P[0][c] = P[r][0] = 0$ and query bounds, and embedded fixed `fig:m04_prefix_sum_2d`.
- **`[M8]` Telescoping Sums & Capstone Placement:** Forward partial-fraction recipe $\frac{1}{k(k+d)} = \frac{1}{d}(\frac{1}{k} - \frac{1}{k+d})$, stride-$2$, conjugates, factorial differences; moved *"Step Changes vs.\ Running Totals"* `calloutbox` to end of Section~3.6.
- **`[M9]` Difference Arrays (Dense, Sparse, 2D) & Figure Fixes:** Shuttle-bus hook, explicit prose non-zero base initialization trace + domain $0 \le L \le R < N$, fixed `fig:m04_diff_array`, Sparse Event-Sweep ($O(Q \log Q)$ with same-coordinate grouping), 2D Difference Arrays with `fig:m04_diff_array_2d`, and 2-sentence Going Further pointer on Second-Order Difference Arrays.
- **`[M10]` Modular Bridge & C++23 Safety/Parity:** Explained mod-$3$ divisibility in plain English without `$\equiv$`/`\gcd` jargon, documented exact `int64_t` ceilings, bridged `sum_squares_mod` + `\modlink{m02}{Module~02}`, noted $r = 2$ bit-shift ceilings (`n < 62` signed vs.\ `n <= 62` unsigned), and unified `std::span<const std::int64_t>` composition across Section~5.
- **`[M11]` Section 6 & Practice Sheet Upgrades:** Fixed `$N \cdot Q > 10^8$` threshold, added *"Decoding Disguised Problems"* coaching subsection, upgraded Exercise~9 (`Triage`) with false-friend traps, added inline `Debug` Exercise~6 (Prefix + Hash Map `freq[0]=1` / $K=0$), replaced redundant Exercise~10/12 with 2D Difference Array `Trace` (Exercise~11) and `0 -> -1` + two-phase chaining `Twist` (Exercise~12).
- **`[M12]` `SKILL.md` & Compendium Hygiene:** Synced preamble with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `hyperref` last, `\subsectionbreak` `11\baselineskip`, `notationbox` `\Needspace*{7\baselineskip}`, `\whybeat`, `\modlink`, synced `\lstset`), prefixed all 7 figure labels with `m04_`, converted all `Module XX` references to `\modlink{mXX}{Module~XX}`, expanded `\idxterm` to 18 singular Title Case entries, completed Section~7 (`xltabular`) and Section~8 Glossary, removed duplicate `2026-11-29` Version History row, and appended `2026-12-13` row.

### Accepted Expansions
- **`[E1]` Harmonic Series:** Added Section~2.7 with power-of-two grouping proof ($\frac{k}{2}+1 \le H_{2^k} \le k+1$) and divisor/sieve $O(N \log N)$ explanation.
- **`[E2]` Arithmetico-Geometric Series & Perturbation Move:** Added Section~2.6 deriving $\sum_{i=1}^{n} i r^i$, sanity check ($n=3, r=2 \implies 34$), and $\sum_{i=1}^{\infty} i/2^i = 2$ for bottom-up heap build.
- **`[E3]` Inverting Closed-Form Sums:** Expanded Example~4.1 with $+$ root justification, non-exact $N = 17 \implies k = 5$, and IEEE-754 `double` vs.\ integer Binary Search (`\modlink{m08}{Module~08}`) comparison.
- **`[E4]` Pattern Chaining:** Added Prefix Sum + Binary Search `calloutbox` in Section~3.1 and Difference Array + Prefix Sum chaining in Section~3.6 + Exercise~12(2).

---

## Newly Added / Modified Calculations & Exercises for Stage-4 Python Audit
1. **Sec 2.1 Health-Check Example:** $a_1 = 12, d = 7, x = 250 \implies (250-12)/7 = 34 \implies n = 35$; decreasing AP $a_1 = 20, d = -3$: $x = 2 \implies n = 7$, $x = 23 \implies -1$ (not in AP).
2. **Sec 2.3 Chessboard & Linear Combination:** $\sum_{i=1}^{8} i^2 = 204$; $\sum_{i=1}^{10} (2i^2 + 3i) = 2(385) + 3(55) = 935$; Nicomachus $1^3+2^3+3^3+4^3 = 100 = 10^2$.
3. **Sec 2.4 Iterative Doubling Trace:** $a = 1, r = 3, n = 4$ (`count = 5`) $\implies 1 + 3 + 9 + 27 + 81 = 121$; `step_sum` progression $1 \to 4 \to 40$, `step_pow` $3 \to 9 \to 81$, `res_sum` $0 \to 1 \to 121$.
4. **Sec 2.5 Alternating Infinite Trace:** $8 - 4 + 2 - 1 + 0.5 - 0.25 + \dots$: partial sums $8, 4, 6, 5, 5.5, 5.25, 5.375 \to 16/3$.
5. **Sec 2.6 Arithmetico-Geometric Check:** $\sum_{i=1}^{3} i \cdot 2^i = 34$; $\sum_{i=1}^{\infty} i/2^i = 2$.
6. **Sec 3.2 Prefix XOR & Product Except Self:** $A = [3, 5, 2, 7] \implies P_\oplus = [0, 3, 6, 4, 3]$, query $[1, 3] = 0$; `product_except_self({2, 0, 4}) = {0, 8, 0}`.
7. **Sec 3.3 Prefix + HashMap Figure Trace:** $A = [3, -2, 2, 1, -1, 3], K = 3 \implies 7$ subarrays.
8. **Sec 3.5 Telescoping Examples:** $\sum_{k=1}^{99} \frac{1}{\sqrt{k}+\sqrt{k+1}} = 9$; $\sum_{k=1}^{3} k \cdot k! = 23 = 4! - 1$.
9. **Example 4.1:** $N = 15 \implies k = 5$; $N = 17 \implies \lfloor(\sqrt{137}-1)/2\rfloor = 5$.
10. **Example 4.4:** $A = [2, -2, 3, -1, -2, 2], K = 0 \implies 6$ zero-sum subarrays, max length $5$.
11. **Exercise 6 (`ex6`):** Smallest breaking inputs `a = [3], target = 3` and `a = [5], target = 0`.
12. **Exercise 11 (`ex11`):** $3 \times 3$ 2D Difference Array with $+2$ on $[0..1]\times[0..1]$ and $+3$ on $[1..2]\times[1..2]$ $\implies$ final grid `[[2,2,0],[2,5,3],[0,3,3]]`.
13. **Exercise 12 (`ex12`):** $B = [1, 0, 1, 1, 0, 0, 1]$ $\implies$ longest balanced `0/1` subarray length $= 6$.

---

## Pending `00.problem_solving_guide.tex` Sync Queue Items
Append these signals/routing entries for `m04` during Phase E5.2:
1. **Prefix Sum + Hash Map (Mod-$k$ & Equal $0/1$ Balance):** Add signal rows for *"count subarrays whose sum is divisible by $k$ (with negative numbers)"* and *"longest contiguous subarray with equal $0$s and $1$s (or two balanced symbol types)"* $\to$ Prefix Sum + Hash Map (`((pref % k) + k) % k` / `0 -> -1` + earliest-index map) $\to$ `\modlink{m04}{Module~04}`.
2. **Sparse Event-Sweep Difference Array:** Add signal row for *"maximum concurrent intervals / peak load over huge coordinates or timestamps up to $10^{18}$"* $\to$ Sparse Event-Sweep Difference Array ($O(Q \log Q)$, group equal coordinates) $\to$ `\modlink{m04}{Module~04}`.
3. **2D Difference Array:** Add signal row for *"batch add $+v$ to many submatrices $[r_1..r_2] \times [c_1..c_2]$ on a static grid, then read final grid"* $\to$ 2D Difference Array (4-corner $O(1)$ update + $O(R \cdot C)$ 2D prefix sweep) $\to$ `\modlink{m04}{Module~04}`.
4. **Prefix XOR & Prefix-Suffix Split:** Add signal rows for *"static range bitwise-XOR queries $[L, R]$"* $\to$ Prefix XOR ($O(1)$) and *"product / $\gcd$ / aggregate of all elements except index $i$ without division"* $\to$ Prefix-Suffix Split ($O(N)$) $\to$ `\modlink{m04}{Module~04}`.
5. **Harmonic Series Complexity Bound:** Note in the Constraint Sieve / Complexity Reference that nested divisor/multiple loops $\sum_{d=1}^{N} \lfloor N/d \rfloor = N \cdot H_N$ run in $O(N \log N)$ (see `\modlink{m04}{Module~04}`).
