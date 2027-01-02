# Stage 3A Diagram Report — `00.problem_solving_guide.tex` (`m00a`)

- **Deliverable:** `.agents/scratch/m00a/stage3/diagrams.tex` (4 drop-in `\begin{figure}[!htbp]...\end{figure}` environments)
- **Active TikZ Libraries Used:** `arrows.meta`, `positioning`, `decorations.pathreplacing` (100% synced with `canonical_preamble.tex` and `complete_study_guide.tex`; zero custom preamble macros added)
- **LaTeX Compile Status (`pdflatex` 2-pass standalone verification):** **0 errors, 0 `Overfull \hbox`, 0 `Underfull \hbox`, 0 font/reference warnings**
- **Print-First & Typography Audit:** **0 interactivity hits** (`click`, `clickable`, `tap`, `hover`, `scroll`, `sidebar`, `jump straight to`, `interactive`), **0 `\tiny` nodes** (minimum `\fontsize{6.8}{8.0}\selectfont` on `YES`/`NO` arrow tags; `\fontsize{7.0}{8.3}\selectfont` on router pills; `\scriptsize` on all questions, cues, and leaves), **0 double-scaling / `\resizebox` / `scale=` hacks**, total diagram width `16.15 cm` ($\le 16.2\text{ cm}$ inside A4 `0.85in`-margin `\textwidth` $\approx 16.68\text{ cm}$), `\raggedright\hyphenpenalty=10000\exhyphenpenalty=50` on all multi-line boxes (0 mid-word hyphenation).
- **Cleanup:** Temporary standalone build and 150 DPI PNG inspection folder `/tmp/m00a_diag/` deleted; `learning_materials/` untouched.

---

## 1. Figure Inventory & Placement Guidance for `prose-writer`

| # | Label | Dimensions (W $\times$ H) | Recommended Placement in `00.problem_solving_guide.tex` |
|---|---|---|---|
| 1 | `fig:m00a_input_router` | `16.15 cm` $\times$ `13.8 cm` | **Section 1.1 (`sec:m00a_step1`):** Immediately after the Step 1 intro & "X-Raying the Story" coaching paragraphs (fits on 1 page with heading + intro + caption). |
| 2 | `fig:m00a_goal_opt` | `16.15 cm` $\times$ `16.8 cm` | **Section 1.2 (`sec:m00a_step2`):** Dedicated spacious page for Goal A (`A1`–`A6` + Fallback). Place right after the Step 2 lead-in paragraph (use `\clearpage` before Subsection 1.2 if needed so Goal A opens cleanly). |
| 3 | `fig:m00a_goal_feas` | `16.15 cm` $\times$ `11.2 cm` | **Section 1.2 (`sec:m00a_step2`):** Place after the whiteboard gut-check coaching prose between Goal A and Goal B (swap checks, `FFFTTT`/`TTTFFF` monotonicity, invertible `+`/`XOR` vs. `min`). Fits comfortably alongside prose on a single page. |
| 4 | `fig:m00a_goal_count_query` | `16.15 cm` $\times$ `20.3 cm` | **Section 1.2 (`sec:m00a_step2`):** Dedicated spacious page for Goals C & D (`C1`–`C4` + Fallback and `D1`–`D3` + Fallback), followed by the "Two Golden Rules" callout box. |

**Cross-Reference Reminder for `prose-writer`:** Update all prose references from legacy `fig:input_router`, `fig:goal_opt_feas`, and `fig:goal_count_query` to `Figure~\ref{fig:m00a_input_router}` and `Figures~\ref{fig:m00a_goal_opt}--\ref{fig:m00a_goal_count_query}`.

---

## 2. 17-Module Reachability Verification Matrix (`m01`–`m17`)

Verified programmatically via Python regex audit over `.agents/scratch/m00a/stage3/diagrams.tex`: **17/17 modules** appear in `fig:m00a_input_router` AND **17/17 modules** appear across `fig:m00a_goal_opt`–`fig:m00a_goal_count_query`.

| Module | `fig:m00a_input_router` (Step 1) | `fig:m00a_goal_opt` (Goal A) | `fig:m00a_goal_feas` (Goal B) | `fig:m00a_goal_count_query` (Goals C & D) |
|---|---|---|---|---|
| `m01` | Row 2 | — | — | C4 |
| `m02` | Rows 1, 2 | — | B1 | C4 |
| `m03` | Row 2 | — | B1 | C2 (Primes & Pick's) |
| `m04` | Rows 4, 5 | A3 (Negatives `sum >= S`) | — | C3, D1 |
| `m05` | Row 5 | A-Fallback | B-Fallback | C1 |
| `m06` | Rows 1, 3, 5, 6 | A1 (Grid DP), A5 | — | C-Fallback |
| `m07` | Row 5 | A1 (BFS/0-1/Dijk./Topo/BF/Layered) | B3 | — |
| `m08` | Rows 4, 8 | A2 (BS + Unimodal/Ternary) | B2 | — |
| `m09` | Row 1 | A6 (Bitwise Trie) | B1 | D1 |
| `m10` | Rows 3, 7, 8 | A4 (Plain & Regret Greedy) | — | — |
| `m11` | Rows 3, 7 | A3 (Mono Stack/Deque + Neg. Deque) | — | D1 (Walls / Window Max) |
| `m12` | Rows 2, 4 | A5 (Bitmask/SOS), A6 (XOR Basis) | — | C1, C3 (Exact XOR $K$), D1 |
| `m13` | Rows 1, 3, 7 | A3 (Sliding Window) | B3 (Floyd) | C3 |
| `m14` | Row 7 | A4 (Regret-Heap Greedy) | — | D1 (Window Median), D2 |
| `m15` | Row 6 (Tree DP / Rerooting) | A5 (Tree / Rerooting DP) | — | D1 (LCA/Subtrees/Path Diffs), D3, D-Fallback |
| `m16` | Rows 4 (Static RMQ), 6 | — | — | D1 (Static RMQ / Sweep BIT), D3 (BIT), D-Fallback (SegTree/Lazy) |
| `m17` | Row 8 | A6 (Closest/Farthest Pair) | B4 (2D/3D Hitboxes/Rays) | C2 (Pick's), D1 |

---

## 3. Revision Brief Requirements Traceability

- **`[B1]` Zero Interactivity:** Removed `CLICKABLE` from Figure 1 column header and removed `clickable` / `jump` from all captions; preserved all `\modlink{mXX}{...}` silently.
- **`[B2]` Bidirectional Monotonicity:** Both `A2` and `B2` explicitly teach `FFFTTT` (minimization) and `TTTFFF` (maximization), plus the `T -> F -> T` period/divisor warning in `B2`.
- **`[B3]` Non-Circular Questions:** Rewrote `A4` around the observable 3-item swap / overflow-undo test and `C4` around uniform items/cells (no obstacles or custom weights).
- **`[B4]` Static RMQ / Non-Invertible Routing:** Added `Static RMQ` (`m16`) to Figure 1 Row 4 and routed `Static min/max/gcd or offline distinct ranges -> m16` in `D1`.
- **`[B5]` Fenwick BIT Predicate:** Rewrote `D3` to *"Live point updates + range queries with commutative invertible combine ($+$, XOR), or range-add + range-sum?"* (+ `m15` Euler Tour + BIT dynamic path/subtree sums), routing non-invertible, non-commutative groups, range assign, affine mods, and non-invertible live subtrees to `D-Fallback`.
- **`[B8]` Negative Subarray `sum >= S`:** Added `Negatives sum >= S / bounded length -> Mod. 04 + Mod. 11 (Prefix + Inc. Deque)` in `A3`.
- **`[B9]` Bitwise & Geometric Extrema:** Added dedicated row `A6` routing Max-XOR Subset / AND-OR Log-Trick (`m12`), Max-XOR Pair/Subarray (`m09`), and 2D Closest/Farthest Pair (`m17`).
- **`[B10]` Regret-Heap Greedy:** Split `A4` leaf cleanly into Irrevocable Local Swap (`m10`) vs. Undo Worst Past Pick on Overflow (`m10` + `m14`).
- **`[B11]` Goal D1 Window Max & Window Median:** Added `Nearest walls / window max -> m11` and `Window median -> m14` to `D1`.
- **`[M1]`, `[M4]`, `[M5]`, `[M6]`, `[M8]`:** Prefixed all 4 labels with `m00a_`; split Goal A and Goal B into two spacious standalone figures; replaced Figure 1 `\tiny` acronym soup with plain-English capability tags; added 0-1 BFS, Multi-Source BFS, General DAG Topo DP, and Layered Graph to `A1`; routed Tree DP / Rerooting consistently to `m15` (+ `m06`) across Figure 1 Row 6 and `A5`; added Tree LCA / subtrees / batch path diffs to `D1` and Euler Tour + BIT dynamic path/subtree sums to `D3`; added Pick's Theorem (`m17`+`m03`) to `C2` and Exact XOR $K$ (`m12`) to `C3`.

---

## 4. Visual Inspection Log (150 DPI PNGs Across Iterations)

### Iteration 1 Inspection Findings
1. **Figure 1 (`fig:m00a_input_router`):** Found vertical box collision between adjacent rows (`dy=1.40cm` was too tight because `\\` after `\textbf{\scriptsize...}` inherited `\normalsize` baseline skip, stretching nodes to ~`1.50cm`), plus 6 minor `LaTeX Font Warning` lines from math tokens inside `\fontsize{6.8}{7.9}`.
2. **Figure 2 (`fig:m00a_goal_opt`):** Very clean overall; noticed `al4` was ~2mm taller than `a4`, and `a6 -> af` `NO` gap was slightly tighter (~5mm) than `a1..a5` (~7mm).
3. **Figure 3 (`fig:m00a_goal_feas`):** Already spacious, balanced, and collision-free; added thin spacing around arrows in `\texttt{T}\,$\to$\,\texttt{F}\,$\to$\,\texttt{T}` inside `bl2`.
4. **Figure 4 (`fig:m00a_goal_count_query`):** Panel C `c4 -> cf` `NO` gap was tighter (~3.5mm) than `c1..c4` (~6mm), and Panel D's 6-line `dl1` leaf exceeded `d1`'s `2.12cm` height, narrowing `dl1 -> dl2` clearance to ~3mm.

### Iteration 2 Fixes & Final Verification
1. **Figure 1:** Set node-level `font=\scriptsize` on `inshape` and `font=\fontsize{7.0}{8.3}\selectfont` on `mpill4`/`mpill3` (eliminating the `\normalsize` baseline-skip jump), increased row pitch to `dy=1.64cm` (`0.26cm` crisp white gap between every row), unified pill height at `1.10cm`, and wrapped the two pill math tokens (`\phi(N)`, `$K$`) in `{\scriptsize ...}`. Result: **0 font warnings, 0 collisions, crisp alignment and print legibility across all 8 rows.**
2. **Figure 2:** Matched `minimum height` across every left/right pair (`A1` `2.15cm`, `A2` `1.40cm`, `A3` `1.65cm`, `A4` `1.62cm`, `A5` `1.60cm`, `A6` `1.65cm`) and expanded outer panel height to `16.80cm` so `A6 -> Fallback` matches all upper `NO` arrow gaps (~6–7mm).
3. **Figure 3:** Confirmed uniform matched heights, generous `NO` clearances, crisp arrow spacing in `B2`, and balanced page proportions.
4. **Figure 4:** Expanded Panel C (`10.20..20.30cm`) and Panel D (`0.00..9.70cm`), matched `D1`/`dl1` at `2.42cm`, and equalized all `NO` arrow gaps (~6mm) while fitting both panels cleanly with caption on a single A4 page.
5. **Final 150 DPI Visual Check:** All 4 rendered pages verified spotless — zero collisions, zero clipped borders, zero mid-word hyphenation, zero `Overfull \hbox`, and consistent canonical blue/teal/green/amber palette throughout.
