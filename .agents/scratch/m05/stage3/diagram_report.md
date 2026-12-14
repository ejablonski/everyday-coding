# Stage 3A Diagram Report — Module 05 (`m05`)

- **Artifact:** `.agents/scratch/m05/stage3/diagrams.tex`
- **Build & Render Check:** Standalone `pdflatex` (2 passes, using `canonical_preamble.tex` active libraries `arrows.meta,positioning,decorations.pathreplacing` + `forest`) produced **0 errors, 0 warnings, 0 overfull/underfull hboxes**. Every figure was rendered at 150 DPI via `pdftoppm` and visually inspected via `view_file`.
- **Compendium & Style Compliance:** All 5 figures use `fig:m05_*` labels, zero `(rendered with forest)` caption leaks, zero double-scaling, zero interactivity wording, and strictly canonical colors (red reserved exclusively for pruned/conflict branches).

---

## Visual Inspection Checklist & Placement Guidance for `prose-writer`

| # | Figure Label | Status | Visual Inspection Result (150 DPI PNG) | Placement Guidance |
|---|---|---|---|---|
| 1 | `fig:m05_parens_tree` | Fixed existing Fig. 3 | **PASS.** Levels 2–4 vertical gaps increased (`+0.30cm` / `+0.40cm`); all bracket strings rendered in monospace `\texttt{"..."}`; `lmprunedarrow` dashed red arrows have generous clearance; zero collisions; side card aligned cleanly within `\textwidth`. | **Section 2.4 (Generate Parentheses)** — replaces existing `fig:parens-tree`. Update `\ref{fig:parens-tree}` $\to$ `\ref{fig:m05_parens_tree}`. |
| 2 | `fig:m05_subsets_tree` | Upgraded existing Fig. 4 (resolves `[B1]`) | **PASS.** Side-by-side two-panel card (`15.50cm` total width): Panel A shows binary Include/Exclude recording at 4 leaves (`[]`, `[2]`, `[1]`, `[1,2]`); Panel B shows `start`-index `for`-loop recording at every node in preorder (`[]`, `[1]`, `[1,2]`, `[2]`). Balanced heights, zero overlaps, crisp green acceptance highlights. | **Section 3.1 (Subsets)** or **Section 4 (Subsets Worked Example)** — replaces existing `fig:subsets-tree` and explicitly bridges Include/Exclude vs. Section 5.3's `start`-index loop. Update `\ref{fig:subsets-tree}` $\to$ `\ref{fig:m05_subsets_tree}`. |
| 3 | `fig:m05_nqueens_tree` | Fixed existing Fig. 5 | **PASS.** `l sep=20pt`, `s sep=18pt`, `try c0` moved to `above left=2pt`, `try c1` at `left=3pt`; zero edge-label/arrow collisions; generous breathing room around all red dashed pruned nodes; `(rendered with forest)` stripped from caption. | **Section 4 (4-Queens Worked Example)** — replaces existing `fig:nqueens-tree`. Update `\ref{fig:nqueens-tree}` $\to$ `\ref{fig:m05_nqueens_tree}`. |
| 4 | `fig:m05_nqueens_diags` | New diagram | **PASS.** Side-by-side $4 \times 4$ coordinate grids (`d_1 = r - c + 3` on left with `primaryblue` stripe `d_1 = 3`; `d_2 = r + c` on right with `accentteal` stripe `d_2 = 3`). Highlighted diagonal cells drawn in a second pass so all 4 sides of each colored border stay crisp. Clear row/column headers and movement notes below. | **Section 3 (N-Queens Dedicated Subsection)** — place immediately after deriving the `r - c + n - 1` and `r + c` diagonal index formulas (`[M3]`). Reference via `Figure~\ref{fig:m05_nqueens_diags}`. |
| 5 | `fig:m05_bnb_tree` | New diagram | **PASS.** 3-worker / 3-task minimum-cost assignment tree (`W0: [4, 7, 12]`, `W1: [6, 5, 2]`, `W2: [3, 5, 5]`) with side card showing the cost matrix, row minimums (`4, 2, 3`), and pruning rule. Left branch establishes `best = 14`, then tightens `best = 11` (green); middle branch pruned via admissible bound (`7 + lb(5) = 12 >= 11`); right branch pruned directly (`cost = 12 >= 11`). Zero collisions or overfulls. | **Section 2.3 (Branch-and-Bound / Optimality Pruning)** — align Section 2.3's whiteboard trace to this exact $3 \times 3$ cost matrix (`W0: [4, 7, 12]`, `W1: [6, 5, 2]`, `W2: [3, 5, 5]`, optimum `11` via `W0->T0, W1->T2, W2->T1`) so prose and figure match 100%. Reference via `Figure~\ref{fig:m05_bnb_tree}`. |

---

## Reminder for `prose-writer` (Existing Untouched Figures)

Per Section 4 of `revision_brief.md`, existing **Figure 1** and **Figure 2** in `learning_materials/05.recursion_and_backtracking.tex` already rendered cleanly and were kept untouched here. Remember to rename their labels and `\ref`s in Stage 3B:
- `\label{fig:call-stack}` $\to$ `\label{fig:m05_call_stack}`
- `\label{fig:fib-tree}` $\to$ `\label{fig:m05_fib_tree}`
