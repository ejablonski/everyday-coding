# Revision Brief — Module 04 (`m04`): `learning_materials/04.sequences_and_series.tex`

- **Deliverable:** `E2.3`
- **Target File:** `learning_materials/04.sequences_and_series.tex` (baseline: 34 pages)
- **C++ Work Needed:** `YES` (Stage 3A `cpp-engineer`)
- **Diagram Work Needed:** `YES` (Stage 3A `diagram-artist`)
- **Governing Standard:** `.agents/skills/learning-materials/SKILL.md` + Editorial Charter (uncapped depth, 4–5 rendered PDF line paragraphs, Rule 5 Clean-Slate Rewrite, Prose-to-Code Parity, print-native zero interactivity, platform-agnostic).

---

## Clean-Slate Rewrite Scope (Rule 5 — Scrap Weak Prose Freely)

Preserve the canonical visual shell (`tcolorbox` hierarchy, color palette, Front Matter + Sections 1–9 + 3 Back-Matter Sections, verified diagrams, `\modlink`/`\idxterm`/label conventions, and immutable Version History rows except removing the verbatim duplicate `2026-11-29` row). **Scrap legacy prose and rewrite fresh from a blank whiteboard** for:
- **Section 1 (Foundations):** Eliminate verbatim duplication with `prereqbox`; hook with a vivid $O(N)$ loop at $N = 10^9$ vs.\ collapsing structure in $O(1)$.
- **Section 2.1 (Arithmetic Progressions):** Replace flat \$5 subscription opener and trivial $a_{100}$ plug-in with a fencepost/discrete-line puzzle, clean AP membership test, and disguised cold example.
- **Section 2.3 (Sums of Squares & Cubes):** Replace unmotivated $(k+1)^3 - k^3$ pull-out-of-a-hat and unproven cubes table with a clear whiteboard derivation, inductive + visual proof of Nicomachus's Theorem (`fig:m04_nicomachus_tiling`), and a non-trivial worked example (counting all squares in an $n \times n$ grid or linear combination).
- **Section 2.4 (Geometric Series):** Hook with the chessboard-and-wheat legend ($2^{64}-1$), narrate the self-similarity move behind Shift-and-Subtract, and promote **Infinite Geometric Series & Convergence** (with $a \neq 0$ precondition and alternating $r < 0$ bounce trace) to its own breathing subsection.
- **Section 3.3 (Telescoping Sums):** Teach the human *recognition reflex* across partial fractions (including forward discovery recipe for gap $d$), square-root conjugates ($\sqrt{k+1}-\sqrt{k}$), factorial differences ($k \cdot k! = (k+1)! - k!$), and stride-$2$ cancellation.
- **Section 4 (Worked Examples):** Scrap mechanical 4-step arithmetic recipes; rewrite as **cold-problem walkthroughs** narrating the solver's messy first thought, why brute force breaks, the structural pivot, and clean execution (replace filler Example 4.5 with a Prefix Sum + HashMap cold problem; retitle Example 4.3 neutrally without platform branding in the example title).

---

## Triaged & Numbered Checklist

### Blockers (`[B#]`)
- **`[B1]` Systemic Formulaic Cadence & Box Fatigue (Human B1, Visual M5):** Break the assembly-line repetition across Sections 2–3 (`notationbox -> pain -> aha -> example -> formula -> watchout -> 3-line example -> tryit`). Vary how topics open and unfold, eliminate triple-stacked boxes (`formulabox -> calloutbox -> watchoutbox` / `tryitbox`) with warm 1–2 sentence narrative bridges, and let explanations breathe.
- **`[B2]` Missing Prefix Sum + HashMap Pattern (Programmer B1, Human E1, Scholar E4):** `00.problem_solving_guide.tex` routes to `m04` in 3 places (L481, L580/591, L723) for *"count subarrays with exact sum $K$ (any sign)"*. Add a dedicated Section 3 subsection, diagram (`fig:m04_prefix_hashmap`), worked example, standalone C++23 listing, and `Debug`/`Twist` drills covering $P[r+1] - P[l] = K \iff P[l] = P[r+1] - K$, seeding `freq[0] = 1`, querying *before* incrementing ($K = 0$ trap), why negatives break sliding window (`\modlink{m13}{Module~13}`), mod-$M$ divisibility with negative-remainder fix `((pref % M) + M) % M`, and `0 -> -1` balance + earliest-index map for longest subarray.
- **`[B3]` Prose-to-Code Disconnect on `geometric_sum` (Naive B1, Scholar M5, Programmer M1):** Section 2.4 never mentions binary exponentiation or divide-and-conquer doubling, while Section 5.1 jumps into bit-shifting AND suffers premature signed overflow UB (`geometric_sum(1, 2, 62)` overflows at $2^{63}$, `geometric_sum(1, 10, 18)` overflows at $10^{19}$). Fix `geometric_sum` via $O(\log(n+1))$ divide-and-conquer doubling (never overshoots the final answer, works for any $r$ including negatives and modular arithmetic) AND teach/trace that exact doubling idea with a tiny concrete bridge before Section 5.1 (referencing `\modlink{m02}{Module~02}` for binary exponentiation).
- **`[B4]` Section 4 Worked Examples Lack Cold-Problem Inner Monologue (Human B2, Naive M9):** Clean-slate rewrite Section 4 as 6–7 high-value cold-problem walkthroughs narrating the initial naive idea, the bottleneck, the structural pivot, and exact execution (covering staircase inversion + binary search comparison, 2D matrix sum, multiples of 3 or 5 below 1,000, Prefix Sum + HashMap with negatives/balance, non-zero base Difference Array / Sparse Event Sweep, and a telescoping or 2D Difference Array puzzle).

### Majors (`[M#]`)
- **`[M1]` Clean-Slate Section 1 & Remove `prereqbox` Duplication (Human M1, Scholar M9, Naive Minor 1):** Keep `prereqbox` strictly prerequisite algebra; rewrite Section 1 with a vivid opening hook; annotate Section 1.2 table (`Closed-form formula`: `$O(1)$ (or $O(\log n)$ for powers)`, Max Safe $N \sim 10^{18}$ `(mod M / big-int)`).
- **`[M2]` Clean-Slate Section 2.1 & Fix AP Membership Sign Rule (Human M2, Naive M8, Scholar M1):** Rewrite AP opener and membership test unambiguously: for $d \neq 0$, $x$ appears iff $d \mid (x - a_1)$ and $\frac{x - a_1}{d} \ge 0$ (so $n = \frac{x - a_1}{d} + 1 \ge 1$); for $d = 0$, iff $x = a_1$.
- **`[M3]` Elevate Section 2.2 Gauss Story, Odd-Squares Intuition & Triangular Numbers Gloss (Human M3, Naive M3, Scholar Minor 3):** Lead with young Gauss's story, pair odd-numbers sum $1 + 3 + \dots + (2n-1) = n^2$ with the nested L-shaped squares picture, define *triangular numbers* in plain English on first use, and note $n \ge 1$ for $\frac{n}{2}(a_1 + a_n)$ (with $S_0 = 0$).
- **`[M4]` Clean-Slate Section 2.3: Motivate $(k+1)^3 - k^3$ & Prove Nicomachus's Identity (Human M4, Naive M1–M2, Scholar M2):** Show the 1-line expansion $(k+1)^3 = k^3 + 3k^2 + 3k + 1$, cancel middle terms on $n = 3$ with a forward pointer to Section 3.3, prove $\sum_{i=1}^{n} i^3 = \bigl(\frac{n(n+1)}{2}\bigr)^2$ both inductively (4-line algebra) and visually (`fig:m04_nicomachus_tiling`), and replace trivial $n = 5$ cube plug-in with a real problem (e.g., counting all squares in an $n \times n$ grid or $\sum (2i^2 + 3i)$).
- **`[M5]` Clean-Slate Section 2.4: Geometric Series, Convergence Precondition & Notation Collision (Human M5, Scholar M3–M4, Scholar Minor 1 & 4):** Hook with chessboard-and-wheat, promote Infinite Geometric Series & Convergence (with $a \neq 0$ precondition, $0^0 = 1$ series convention, and alternating $r = -1/2$ bounce trace) to its own subsection, resolve the $S_n$ ($n$ terms) vs.\ $G_n$ ($\sum_{i=0}^{n} ar^i$, $n+1$ terms) notation collision, and define common ratio via $a_{i+1} = r \cdot a_i$ (noting $a_i \neq 0$ for $r = a_{i+1}/a_i$).
- **`[M6]` Upgrade Section 3.1 (1D Prefix Sums) + Invertibility / Prefix XOR & Prefix-Suffix Split (Human M6 & E6, Programmer M4, Naive M4):** Hook with a vivid mile-marker/waveform story; define **Loop Invariant** in plain English on first use; add a dedicated subsection contrasting invertible operators (`+`, `^` Prefix XOR) against non-invertible ones (`*` with zeros, `min`, `max`, `gcd`) solved via Prefix + Suffix splits.
- **`[M7]` Upgrade Section 3.2 (2D Prefix Sums) — Row-by-Row Motivation, `notationbox`, Preconditions & Figure 3 Fixes (Human M7, Naive E1, Scholar M6, Visual M2 & E1–E2 & Minor 2):** Start with naive row-by-row 1D prefix sums ($O(R)$ per query) before collapsing the second dimension; add a local `notationbox` and explicit base cases $P[0][c] = P[r][0] = 0$ + query preconditions $0 \le r_1 \le r_2 < R, 0 \le c_1 \le c_2 < C$; fix Figure 3's caption ("0-based padded prefix-table indices") and right-panel line wrap.
- **`[M8]` Clean-Slate Section 3.3 (Telescoping Sums) + Forward Partial-Fraction Recipe (Human M8, Naive M6, Human Minor 2):** Teach the forward discovery recipe $\frac{1}{k(k+d)} = \frac{1}{d}(\frac{1}{k} - \frac{1}{k+d})$ plus conjugates ($\sqrt{k+1}-\sqrt{k}$), factorial differences, and stride-$2$ cancellation. Move the unifying *"Step Changes vs.\ Running Totals"* `calloutbox` to the end of Section 3.4 as a discrete-calculus capstone.
- **`[M9]` Upgrade Section 3.4 (Difference Arrays) + Sparse Event-Sweep & 2D Difference Arrays (Human M9 & E3, Programmer M2–M3, Scholar M7 & E3, Visual M1 & Minor 4):** Hook with passengers boarding/deplaning; clarify non-zero base initialization $D[0]=A_0[0]$, $D[i]=A_0[i]-A_0[i-1]$ ($1 \le i \le N-1$), $D[N]=0$ and domain $0 \le L \le R < N$ in prose below the box; fix Figure 4's middle banner margin bleed; add dedicated subsections for **Sparse / Event-Sweep Difference Array** ($O(Q \log Q)$ for coordinates up to $10^{18}$) and **2D Difference Arrays** (`fig:m04_diff_array_2d`).
- **`[M10]` Modular Closed-Form Bridge for $N \le 10^{18}$ & C++23 Safety/Parity (Programmer M5 & Minor 1–2, Human M10, Naive M5 & E2–E3, Visual M6):** Add a crisp consumer bridge + `\modlink{m02}{Module~02}` for modular closed-form sums ($N \le 10^{18}$); remove unexplained `$\equiv$` and $\gcd(2,3)=1$ jargon in Section 5.1 prose; justify exact integer division of $(r^{n+1}-1)/(r-1)$ and $r=2$ bit-shift (`n < 62` signed vs.\ `n <= 62` unsigned); unify Section 5 container inputs (`std::span<const std::int64_t>` or `std::integral` template) so `PrefixSum1D(diff.reconstruct())` composes; document exact `int64_t` safe ceilings.
- **`[M11]` Upgrade Section 6 (Disguised Pattern Decoding & Product Threshold) + Practice Sheet Drills (Human M11 & Minor 5, Programmer M6, Scholar M8):** Fix "$N \le 10^6$ and $Q \ge 10^5$" $\to$ "$N \cdot Q > 10^8$"; add a short "Decoding Disguised Problems" coaching walkthrough; upgrade Practice Sheet Exercise 9 (`Triage`) with false-friend traps (negatives $\to$ Prefix + HashMap, live mutations $\to$ `\modlink{m16}{Module~16}`, huge $10^9$ timestamps $\to$ Sparse Sweep), replace duplicate Exercise 12 with a Prefix + HashMap `0 -> -1` / Difference+Prefix chaining `Twist`, and add a `Debug` drill targeting `freq[0] = 1` / $K = 0$ update order.
- **`[M12]` `SKILL.md` & Compendium Hygiene (Visual M2–M4, M6–M7, Minor 1 & 3; Programmer Minor 3 & 5):**
  - Sync preamble with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, package load order, `\subsectionbreak` `11\baselineskip`, `notationbox` `\Needspace*{7\baselineskip}`, `\providecommand{\modlink}[2]{#2}`).
  - Prefix all figure labels with `m04_` (`fig:m04_gauss_pairing`, `fig:m04_prefix_sum_1d`, `fig:m04_prefix_sum_2d`, `fig:m04_diff_array`, plus new figures).
  - Convert all plain-text `Module XX` references to `\modlink{mXX}{Module~XX}`.
  - Expand `\idxterm` from 6 to 14–18 singular Title Case entries (fixing plural `Prefix Sums!1D`, `Prefix Sums!2D`, `Telescoping Sums` $\to$ singular).
  - Complete Section 8 Glossary with all introduced terms (`Arithmetic Series`, `Geometric Series`, `Divergent Series`, `Harmonic Series`, `Partial Fraction Decomposition`, `Prefix Sum + Hash Map`, `Sparse Difference Array`, `2D Difference Array`, `Offline vs. Online Updates`, `Loop Invariant`, `Triangular Number`) and symbols ($Q, G_n, S_\infty, H_n, \gcd, \operatorname{lcm}, \oplus$).
  - Remove the verbatim duplicate `2026-11-29` Version History row before appending the new `2026-12-13` row.

### Accepted Expansions (`[E#]`)
- **`[E1]` Harmonic Series $H_n = \Theta(\log n)$ (Scholar E1):** Dedicated concise subsection in Section 2 with the power-of-two grouping proof ($\frac{k}{2} + 1 \le H_{2^k} \le k + 1$) explaining why divisor/sieve/expected-cost loops run in $O(N \log N)$.
- **`[E2]` Arithmetico-Geometric Series & The Perturbation Move (Human E5, Scholar E2):** Dedicated concise subsection in Section 2 connecting Shift-and-Subtract to $\sum_{i=1}^{n} i r^i$ and its convergent limit $\frac{r}{(1-r)^2}$ ($|r| < 1$, including $\sum_{i=1}^{\infty} i/2^i = 2$ for bottom-up heap build).
- **`[E3]` Inverting Closed-Form Sums (Human E4, Naive M7):** In Example 4.1 (Staircase), clearly explain keeping only the $+$ root, demonstrate $\lfloor \cdot \rfloor$ on $N = 17$, and compare the quadratic formula (floating-point precision risk at $N \sim 10^{18}$) against overflow-safe integer Binary Search (`\modlink{m08}{Module~08}`).
- **`[E4]` Chaining Difference Array + Prefix Sum & Prefix Sum + Binary Search (Programmer E1–E2):** Add concise high-leverage pattern callouts in Section 3 for two-phase update-then-query (two prefix scans on $D$) and monotonic prefix search (`std::ranges::lower_bound` on non-negative $A$ via `\modlink{m08}{Module~08}`).
- *Deferred (Very Soft Scoping):* Second-Order Difference Arrays (Programmer E3) — mention in a 2-sentence "Going Further" pointer in Section 3.4 / Further Reading rather than a full implementation so Section 3.4 stays focused on 1D dense, 1D sparse, and 2D difference arrays.

---

## Stage 3A — C++23 Worklist (`cpp-engineer`)

Write verified, standalone `#include`-complete C++23 listings to `.agents/scratch/m04/stage3/sec5_code.tex` and compile/runtime test report to `.agents/scratch/m04/stage3/cpp_test_report.md`:
1. **Listing 5.1 — Closed-Form Series (`sum_first_n`, `sum_ap`, `sum_squares`, `sum_cubes`, `geometric_sum`, `sum_squares_mod`):**
   - Exact `std::int64_t` ceilings documented in comments.
   - `geometric_sum(a, r, n)` using $O(\log(n+1))$ **divide-and-conquer / iterative doubling** `(sum, pow_r)` so `geometric_sum(1, 2, 62) == INT64_MAX` and `geometric_sum(1, 10, 18) == 1'111'111'111'111'111'111` pass with ZERO signed UB! (Test `r = -2, -1, 0, 1, 2, 10`, `n = -1, 0, 1, 62`, `a = 0, -3, 5`.)
   - `sum_squares_mod(n, mod)` dividing factors of 2 and 3 before reducing `% mod` (works for any modulus `mod >= 1`, using `__int128` or safe multiplication for $n \le 10^{18}$).
2. **Listing 5.2 — `PrefixSum1D` (accepting `std::span<const std::int64_t>`), `PrefixXor1D`, and `product_except_self` (Prefix + Suffix Split handling zeros without division).**
3. **Listing 5.3 — Prefix Sum + HashMap Suite:**
   - `count_subarrays_with_sum(nums, target)` (seeding `freq[0] = 1`, querying before incrementing so `target == 0` works).
   - `count_subarrays_divisible_by(nums, k)` (with negative-safe `((pref % k) + k) % k`).
   - `longest_equal_zero_one(bits)` (`0 -> -1` + first-seen index map seeded with `first[0] = 0`).
4. **Listing 5.4 — `PrefixSum2D` (0-based padded table, wrap-safe bounds checks).**
5. **Listing 5.5 — Difference Array Suite:**
   - `DifferenceArray` (1D dense, constructors for zero-base `n` and `std::span<const std::int64_t> base`, composable with `PrefixSum1D(diff.reconstruct())`).
   - `max_overlap_sparse(updates)` (1D Sparse Event-Sweep in $O(Q \log Q)$ for coordinates up to $10^{18}$).
   - `DifferenceArray2D` (4-corner impulse update in $O(1)$, $O(R \cdot C)$ 2D prefix sweep readout).

---

## Stage 3A — Diagram Worklist (`diagram-artist`)

Write visually verified TikZ figures to `.agents/scratch/m04/stage3/diagrams.tex` and inspection report to `.agents/scratch/m04/stage3/diagram_report.md` (using ONLY active `complete_study_guide.tex` TikZ libraries `arrows.meta,positioning,decorations.pathreplacing`):
1. **Fix `fig:m04_prefix_sum_2d` (replaces `fig:prefix-sum-2d`):** Update annotation to *"Grid lines show 0-based padded prefix-table indices in $P$"* and fix right-panel wrap on `P[r+1][c+1] = Grid[r][c] + P[r][c+1] + P[r+1][c] - P[r][c]`.
2. **Fix `fig:m04_diff_array` (replaces `fig:diff-array`):** Replace the overflowing middle banner rectangle with a cleanly padded wrapped node (`text width=14.4cm`) so `Prefix` and `Pass` never bleed past the border.
3. **New `fig:m04_nicomachus_tiling`:** Visual proof of Nicomachus's Theorem ($1^3 + 2^3 + 3^3 + 4^3 = (1+2+3+4)^2 = 10^2$) showing nested L-shaped bands of $k$ copies of $k \times k$ squares tiling a $10 \times 10$ grid using canonical muted palette.
4. **New `fig:m04_prefix_hashmap`:** Visual trace of Prefix Sum + HashMap on `A = [3, -2, 2, 1, -1, 3]` with target $K = 3$, showing `P[j]`, lookup `P[j] - K`, seeded `freq[0] = 1`, and highlighted matching subarrays.
5. **New `fig:m04_diff_array_2d`:** Visual 4-corner impulse diagram for 2D Difference Arrays showing $+v$ at $(r_1, c_1)$ and $(r_2+1, c_2+1)$, $-v$ at $(r_1, c_2+1)$ and $(r_2+1, c_1)$, and the resulting swept $+v$ rectangle.

---

## Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

1. Execute all Clean-Slate Rewrites above + integrate `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim for 100% Prose-to-Code & Diagram Parity.
2. Rename kept Figures 1 & 2 labels to `fig:m04_gauss_pairing` and `fig:m04_prefix_sum_1d` and update all `\ref{...}` calls.
3. Enforce 4–5 rendered PDF line (~60–80 word) paragraph rhythm everywhere (splitting long blocks like the infinite series paragraph and Section 5.1 intro), warm conversational voice, and zero box-stacking fatigue.
4. Resolve all `[B1]`–`[B4]`, `[M1]`–`[M12]`, `[E1]`–`[E4]` items, update Section 7 Complexity Reference and Section 8 Glossary, audit `\idxterm{...}` (14–18 singular Title Case entries), remove duplicate `2026-11-29` Version History row, and append one concise print-native `2026-12-13` Version History row.
5. Emit exact `00.problem_solving_guide.tex` Sync Queue bullets in `.agents/scratch/m04/stage3/writer_handoff.md` (covering Prefix Sum + HashMap mod-$K$/`0 -> -1`, Sparse Event-Sweep Diff Array, 2D Diff Array, Prefix XOR & Prefix/Suffix Split, and Harmonic Series).
