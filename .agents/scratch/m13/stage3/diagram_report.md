# Stage-3A Visual Pedagogy & Verification Report — `m13`

**Source Output:** `.agents/scratch/m13/stage3/diagrams.tex`  
**Target Module:** `learning_materials/13.two_pointers_and_sliding_window.tex` (untouched by Stage-3A)  
**Preamble Compatibility:** Compiled verbatim against `.agents/skills/learning-materials/references/canonical_preamble.tex` using **only** active compendium TikZ libraries (`arrows.meta`, `positioning`, `decorations.pathreplacing`) and canonical `\tikzset` styles/colors.  
**Build & Render Audit:** 2-pass `pdflatex -interaction=nonstopmode` $\to$ **0 errors, 0 warnings, 0 overfull/underfull `\hbox`, 0 missing-character messages**; all 7 figures rendered at 150 DPI via `pdftoppm` and visually inspected end-to-end.

---

## 1. Summary Table of All 7 Verified Figures

| # | Label | Status | Verified Numerical Data (Python-Checked) | Placement Guidance for `prose-writer` |
|---|---|---|---|---|
| 1 | `fig:m13_converging_grid` | Upgraded (`fig:converging_grid`) | $A = [1, 3, 4, 6, 8, 11]$, $T = 10$; 5-step staircase $(0,5){=}12 \to (0,4){=}9 \to (1,4){=}11 \to (1,3){=}9 \to (2,3){=}10$; caption glosses *(only $i < j$ cells above the diagonal)*. | **Section 2.1** (Sorted Pair Sum), immediately after the Sorted Pair Elimination Rule `formulabox`. Cite as `Figure~\ref{fig:m13_converging_grid}`. |
| 2 | `fig:m13_trapping_rainwater` | **NEW** (`[E2]`) | $h = [4, 2, 0, 3, 2, 5]$; snapshot $L = 2, R = 5$ with $\text{left\_max} = 4 \le \text{right\_max} = 5$ pinning $w(2) = 4 - 0 = 4$; per-column water $w = [0, 2, 4, 1, 2, 0]$, total $= \mathbf{9}$ units. | **Section 2.3** (Container With Most Water \& Trapping Rain Water), right after the running-extremum dominance proof. Cite as `Figure~\ref{fig:m13_trapping_rainwater}`. |
| 3 | `fig:m13_dutch_flag` | **NEW** (`[M6]`) | 4 half-open regions (`high` starts at $N$, `while (mid < high)`) + 2-step snapshot on $[2, 0, 2, 1, 1, 0]$: Step 1 swaps `mid=0` (`2`) $\leftrightarrow$ `--high=5` (`0`) $\to [0,0,2,1,1,2]$ with `mid` frozen; Step 2 swaps `A[mid]=0` with `low`, advancing both `low, mid: 0 -> 1` (and noting the `low < mid` guarantee `A[low] = 1`). | **Section 2.5** (Dutch National Flag), right after the 4-region half-open loop invariant. Cite as `Figure~\ref{fig:m13_dutch_flag}`. |
| 4 | `fig:m13_floyd_cycle` | Upgraded (`fig:floyd_cycle`) | Rho graph $0 \to 1 \to 2 \to 3 \to 4 \to 5 \to 2$ ($\mu = 2, \lambda = 4$); unified `$d = 2$` and `$t = 4$`; Phase 1 meets at node $4$, Phase 2 steps $p_1: 0\to 1\to 2$ and $p_2: 4\to 5\to 2$, Phase 3 steps $3\to 4\to 5\to 2 \Rightarrow \lambda = 4$. | **Section 2.7** (Floyd's Tortoise and Hare), right after the Cycle-Entry Distance Algebra `formulabox`. Cite as `Figure~\ref{fig:m13_floyd_cycle}`. |
| 5 | `fig:m13_fixed_window` | **SPLIT + Expanded** (old Fig. 3 top, `[M4]`/`[E4]`) | Panel 1: $K = 3$ on $[2, 1, 5, 1, 3, 2]$, $[0..2] = 8 \to [1..3] = 8 - 2 + 1 = 7$. Panel 2: Complementary duality on $[2, 1, 5, 1, 3, 2]$ ($\text{Total} = 14$), outer $K = 2$ ($A[0]+A[5] = 4$) $\Leftrightarrow$ inner $N - K = 4$ ($[1..4] = 10$); optimal max outer $= 14 - 9 = 5$. | **Section 3.1** (Fixed-Size, Anagrams \& Complementary Windows), after introducing Complementary Window duality. Cite as `Figure~\ref{fig:m13_fixed_window}`. |
| 6 | `fig:m13_variable_window` | **SPLIT + Upgraded** (old Fig. 3 bottom, `[M4]`/`[M8]`) | Template B on $A = [2, 3, 1, 2, 4, 3]$, sum $\ge 7$: $R=3$ ($[0..3]=8$, len 4, post-loop $L=1=L^*(3)+1$, sum 6); $R=4$ ($[1..4]=10, [2..4]=7$, len 3, post-loop $L=3=L^*(4)+1$, sum 6); $R=5$ ($[3..5]=9, [4..5]=7$, **Best len 2**, post-loop $L=5=L^*(5)+1$, sum 3). | **Section 3.2** (Variable-Size Sliding Windows), right after Template B's post-loop invariant $L = L^*(R) + 1$. Cite as `Figure~\ref{fig:m13_variable_window}`. |
| 7 | `fig:m13_atmost_exact_trick` | **FIXED** (`fig:atmost_exact_trick`, `[M4]`) | $A = [1, 2, 1, 2, 3]$, $K = 2$, fixed $R = 3$: $\text{atMost}(2) = 4$ suffixes (`[0..3]..[3..3]`), $\text{atMost}(1) = 1$ suffix (`[3..3]`), net contribution $= 4 - 1 = \mathbf{3}$. | **Section 3.4** (Exact-$K$ Subtraction Trick), right after the Exact-$K$ Subarray Decomposition `formulabox`. Cite as `Figure~\ref{fig:m13_atmost_exact_trick}`. |

---

## 2. Visual Inspection Checklist (150 DPI PNG Audit)

All 7 figures passed visual verification after iterative fixes:

- **Zero Spatial Collisions or Clipping:**
  - *Caught & fixed in Pass 1 $\to$ 2:*
    - `fig:m13_trapping_rainwater`: Shortened Panel 1 heading so it clears Panel 2's heading by `> 1.5 cm`; narrowed `right_max = 5` dashed guide strictly over column 5 and raised `unit_h` to `0.66 cm` so `unseen interior` sits cleanly below height 5 with zero line crossing; replaced TeX primitive loop variable `\ht` with `\barH` and removed inline display math `$$...$$`, eliminating all `nullfont` warnings.
    - `fig:m13_dutch_flag`: Added clear gap between cell 5 and the dashed half-open `6` boundary line; aligned Panel 2B subtitle within card width; increased vertical margin between swap arrow and bottom result cards.
    - `fig:m13_fixed_window`: Raised `Left pick` / `Right pick` labels and arrows so arrowheads clear cell index labels `0` and `5`; tightened Panel 2 heading to match the right margin of both summary cards.
    - `fig:m13_variable_window`: Eliminated a 3rd-line orphan wrap (`A[4]`) on Row 3 so all three trace rows share uniform 2-line vertical rhythm above the invariant card.
    - `fig:m13_atmost_exact_trick`: Re-anchored the teal `Net Contribution` card at `anchor=north west` (`y = 0.34`), upgrading the former `0.3 mm` descender collision below `y = 1.04` to `~5.5 mm` of clean whitespace.
- **Native Page-Wide Fit (`0..15.6 cm`) & Zero Double-Scaling:** Every figure uses native TikZ coordinates with zero `\resizebox` and zero `scale=`.
- **Canonical Palette & Red Discipline:** All colors strictly match `canonical_preamble.tex` (`primaryblue`, `accentteal`, `accentamber`, `codegreen`, `codebg`, `codeframe`, `codegray`, `codeink`, `red!70!black`). Red is reserved exclusively for pruned matrix cells, evicted window elements, subtracted `atMost(1)` suffix, and the Panel 2A "Why `mid` MUST Freeze" hazard card.
- **Print-Native & Platform-Agnostic Captions:** Zero interactivity wording and zero platform names across all 7 captions and node labels.

---

## 3. Integration Notes for `prose-writer`

1. Paste all 7 `figure` blocks verbatim from `.agents/scratch/m13/stage3/diagrams.tex` into their indicated subsections so every figure stays anchored inside its teaching subsection without bisecting a later subsection.
2. Reference every figure explicitly in adjacent prose using `Figure~\ref{fig:m13_...}` (matching all 7 module-prefixed labels).
3. Ensure Section 2.5 prose and Section 5.2 `dutch_national_flag` both use the exact half-open boundary convention (`high = N`, `while (mid < high)`, `std::swap(a[mid], a[--high])`) depicted in `fig:m13_dutch_flag`.
4. Ensure Section 2.7 prose uses unified `$d$` and `$t$` (matching `fig:m13_floyd_cycle`) and Section 3.2 prose uses $L = L^*(R) + 1$ for Template B's post-loop invariant (matching `fig:m13_variable_window`).
5. Temporary build/render folder `/tmp/m13_diagrams` has been deleted completely; zero PNGs or aux files exist inside `.agents/scratch/` or `learning_materials/`.
