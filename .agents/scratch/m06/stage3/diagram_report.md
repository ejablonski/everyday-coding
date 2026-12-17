# Stage 3A Diagram Report — Module 06: Dynamic Programming (`m06`)

**Output File:** `.agents/scratch/m06/stage3/diagrams.tex`  
**TikZ Libraries Used:** `arrows.meta, positioning, decorations.pathreplacing` (100% synced with `canonical_preamble.tex` and `complete_study_guide.tex`; zero custom macros or extra libraries).  
**Build & Visual Inspection:** Compiled cleanly with `pdflatex` (2 passes, 0 errors, 0 warnings, 0 overfull hboxes) inside an external scratch harness and visually inspected at 150 DPI (`pdftoppm -png -r 150`) across all 6 figures; external scratch directory deleted after final verification.

---

## Figure Inventory & Placement Guidance for `prose-writer`

| # | Status | Label | Placement in `06.dynamic_programming.tex` | Key Changes / Visual Role |
|---|---|---|---|---|
| 1 | **Fixed** (was Fig. 2) | `fig:m06_dp_coin_loop_order` | Section 2.3a (Coin Change — Counting Ways) | Added explicit loop body (`dp[a] += dp[a - c];` on left, `if (a >= c) dp[a] += dp[a - c];` on right), prefixed label, added `\raggedright` + `\mbox{Order \textbf{matters}!}` to eliminate awkward `Or-der` hyphenation. |
| 2 | **Fixed** (was Fig. 4) | `fig:m06_dp_lcs_matrix` | Section 2.6a (Longest Common Subsequence) | Prefixed label, reduced right-panel `text width` by `0.25cm` (`6.95cm -> 6.70cm`) with `\raggedright`, and extended panel height by `0.30cm` so the footer divider sits cleanly below bullet 3. |
| 3 | **Fixed** (was Fig. 5) | `fig:m06_dp_knapsack_reverse` | Section 2.7 (The Knapsack Family) | Prefixed label, shifted 2D lattice cells left (`x = 5.30`) so `Skip i: dp[i-1][w]` has generous right padding, added explicit `w >= w_i` guard in both the take arrow label and recurrence, and reduced right-panel `text width` by `0.25cm` (`6.90cm -> 6.65cm`) with `\raggedright`. |
| 4 | **NEW** | `fig:m06_state_machine` | Section 2 (State-Machine DP — `[B2b]`) | 3-node finite-state diagram (`Rest`, `Hold`, `Sold`) with all 5 directed transitions (`Buy (-p)`, `Hold (0)`, `Sell (+p)`, `Cooldown (0)`, `Rest (0)`), red cooldown constraint note (`No Sold -> Hold`), and right-panel $O(1)$-space daily transitions (`next_hold`, `next_sold`, `next_rest`) matching `max_profit_cooldown`. |
| 5 | **NEW** | `fig:m06_interval_diag` | Section 2.8 (Interval DP — `[M7]`) | $4 \times 4$ upper-triangular matrix colored by diagonal wave (`len = 1 -> 2 -> 3 -> 4`), dashed unused lower triangle ($L > R$), dependency arrows entering `[0,3]` from left (`[0,1]`) and below (`[2,3]`), and right-panel explanation of why row-major loops fail alongside the canonical `len`-outer loop. |
| 6 | **NEW** | `fig:m06_rolling_stencil` | Section 2.9 (Space Optimization / Rolling Arrays) | 3-panel visual rule card ("The Dependency-Arrow Test"): (1) Grid DP (`Top + Left` $\to$ 1D forward), (2) 0/1 Knapsack (`Top + Top-Left` $\to$ 1D backward), and (3) LCS / Edit Distance (`Top + Left + Top-Left` $\to$ 2 rolling rows or 1 row + `prev_diag`). |

*(Reminder for `prose-writer`: Existing unchanged Figs. 1, 3, and 6 still need their labels renamed from `fig:dp-*` to `fig:m06_dp_*` and all `\ref{...}` updated accordingly.)*

---

## Visual Inspection Checklist (150 DPI PNGs)

- [x] **Spatial collisions / overlaps:** Zero collisions across all 6 figures (fixed LCS footer divider collision, Interval DP bottom legend overflow & code-line wrap, State-Machine footer line wrap, and Rolling Stencil Panel 2 header overhang & arrow-label overlap during iterative PNG inspection).
- [x] **Arrow routing & subscripts:** Clean arrow heads, legible math subscripts (`w - w_i`, `S_1[i-1]`, `[k+1, R]`), and clear white-backed labels where arrows cross grid gaps.
- [x] **Page-wide proportions & zero double-scaling:** All 6 figures use native `0.0 .. 15.4cm` outer cards fitting comfortably inside A4 `0.85in`-margin `\textwidth` ($\approx 16.7\text{cm}$) with zero `\resizebox` or `scale=` stacking.
- [x] **Canonical color harmony:** Uses strictly `canonical_preamble.tex` palette (`primaryblue`, `accentteal`, `codegreen`, `accentamber`, `codebg`, `codeframe`, `codegray`, `codeink`); muted red (`red!70!black`) reserved strictly for invalid/bug/forbidden-transition warnings.
- [x] **Print-first & platform-agnostic:** Zero reader-facing interactivity wording; zero platform names.
- [x] **External scratch cleanup:** Temporary render folder deleted completely; zero PNGs in `.agents/scratch/`.
