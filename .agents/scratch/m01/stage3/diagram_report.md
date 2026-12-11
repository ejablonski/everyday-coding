# Stage 3A Diagram Report — `m01` (`01.combinatorics_permutations.tex`)

All 5 figures were compiled against `canonical_preamble.tex` (with active book TikZ libraries `arrows.meta,positioning,decorations.pathreplacing` only), verified with **0 LaTeX errors, 0 warnings, 0 overfull/underfull hboxes**, rendered at 150 DPI via `pdftoppm`, and visually inspected via `view_file`. Temporary build files and PNGs in `/tmp/m01_diag_test/` were deleted afterward.

---

## Figure Inventory & Visual Inspection Results

| # | Label | Status | Target Placement for `prose-writer` | Visual Inspection Summary |
|---|---|---|---|---|
| 1 | `\label{fig:m01_pascal_grid_duality}` | **PASS** | Section 2 — Unified Pascal's Triangle & Manhattan Lattice Paths (right after bridging $(r, c) \to$ row $r+c$, col $r$) | Upgraded label prefix; normalized outer frame to `0..15.6cm`. Clean pyramid, green addition arrows, $2\times 2$ lattice grid, and right-panel identities with zero collisions. |
| 2 | `\label{fig:m01_stars_and_bars}` | **PASS** | Section 2 — Combinations with Repetition (Stars and Bars), right after the $n=7, k=3$ example | Upgraded label prefix. All 9 slots, `BAR` blocks, `Slot 1..9` labels, teal braces, bin labels, and bottom formula card are balanced and crisp with zero overlap. |
| 3 | `\label{fig:m01_catalan_dyck}` | **PASS** | Section 2 — Catalan Numbers (Reflection Principle proof) | Upgraded label prefix and fixed right-panel crowding: `$(2,4)$` is now anchored directly above its blue endpoint `(10.26, 3.07)`, `$y = x + 1$` sits cleanly on the upper-left with a short leader arrow to the dashed red barrier, `$(3,3)$` is cleanly right-aligned off its gray dot, and the right-hand text block sits at `x = 11.82` with generous breathing room. Red is strictly reserved for the forbidden line and bad path prefix. |
| 4 | `\label{fig:m01_factoradic_blocks}` | **PASS (after 1 polish pass)** | Section 2.5 — Factorial Number System (Factoradic), right after the $n=4$, $0$-based $k=13 \to \texttt{3142}$ trace | New page-wide diagram (`0..15.6cm`). Pass 1 caught dashed zoom lines crossing `Step 2`/`Step 3` headers; Pass 2 moved step headers into the right-hand annotation cards and added clean `accentteal!6` zoom trapezoids between tiers. Final PNG verified spotless: 4 blocks of $3!=6 \to$ Block 2 (`12..17`) $\to$ 3 sub-blocks of $2!=2 \to$ Sub-block 0 (`12..13`) $\to$ 2 leaves of $1!=1 \to$ `3142` (green), plus 4-box Factoradic decomposition summary. |
| 5 | `\label{fig:m01_stirling1_insertion}` | **PASS (after 1 polish pass)** | Section 3 — Combinatorial DP (Extremal Element Insertion / Unsigned Stirling 1st Kind) | New page-wide diagram (`0..15.6cm`). Pass 1 caught the left-panel bottom brace label overflowing slightly right and Case 1/Case 2 transition formulas touching/overflowing their card bottoms; Pass 2 wrapped the brace caption onto two clean lines, narrowed card `text width` to `5.45cm`, and expanded card heights (`2.25cm` / `2.70cm`). Final PNG verified spotless: `[2, 4, 3]` sightline, Slot 0 (`+1 vis.`, green) vs. Slots 1–3 (`+0 vis.`, amber), two disjoint transition cards, and combined recurrence strip. |

---

## Compliance Checklist

- **Active Book Libraries Only:** Uses only `arrows.meta,positioning,decorations.pathreplacing` (zero extra libraries or custom macros).
- **Zero Double-Scaling:** Native A4 `\textwidth` coordinates (`0..15.6cm`), no `\resizebox`, no `scale=`.
- **Canonical Palette Discipline:** Uses `primaryblue`, `accentteal`, `accentamber`, `codegreen`, `codebg`, `codeframe`, `codegray`, `codeink`; `red!70!black` is used **exclusively** in `fig:m01_catalan_dyck` for the forbidden barrier $y = x + 1$ and bad path prefix.
- **Print-Native Prose:** Zero interactivity wording in any node or caption.
- **Placement Notes for `prose-writer`:**
  - Replace all legacy `\ref{fig:pascal_grid_duality}`, `\ref{fig:stars_and_bars}`, `\ref{fig:catalan_dyck}` references with `\ref{fig:m01_pascal_grid_duality}`, `\ref{fig:m01_stars_and_bars}`, `\ref{fig:m01_catalan_dyck}`.
  - Cite `Figure~\ref{fig:m01_factoradic_blocks}` in the Section 2 Factoradic subsection right after tracing $k = 13 \to \texttt{3142}$ ($14^{\text{th}}$ permutation, 1-based).
  - Cite `Figure~\ref{fig:m01_stirling1_insertion}` in Section 3 (Combinatorial DP) right after introducing extremal insertion of the shortest stick `1` into an existing $(n-1)$-stick arrangement (`[2, 4, 3]`).
