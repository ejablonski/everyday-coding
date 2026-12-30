# Stage 3A Diagram Artist Report — Module 17 (`m17`, Deliverable E4.5)

- **Output Artifact:** `.agents/scratch/m17/stage3/diagrams.tex` (9 standalone `\begin{figure}[htbp]...\end{figure}` environments ready for verbatim embedding in `learning_materials/17.computational_geometry.tex`)
- **Preamble & Compendium Compliance:** Verified verbatim against `.agents/skills/learning-materials/references/canonical_preamble.tex` (`\usepackage{tikz}`, `\usetikzlibrary{arrows.meta,positioning,decorations.pathreplacing}`, canonical colors and `lm*` styles only — zero custom macros or extra libraries).
- **Compile & Hygiene Gate:**
  - 2-pass `pdflatex -interaction=nonstopmode`: **exit code 0, 0 errors, 0 warnings, 0 Overfull `\hbox`, 0 Underfull `\hbox`**.
  - Pure ASCII check: **0 non-ASCII characters**.
  - Zero double-scaling (`\resizebox` absent; all 9 figures authored natively in cm within A4 `0.85in`-margin `\textwidth` $\approx 16.68\text{ cm}$).
  - Zero interactivity wording; red (`red!70!black`) strictly reserved for pruned/error/conflict states; all 9 labels prefixed `fig:m17_*`.
  - All 9 figures rendered at 150 DPI via `pdftoppm -png -r 150` and visually inspected via `view_file` across two refinement iterations until 100% spotless; temporary render folder deleted cleanly before exit (`learning_materials/` untouched).

---

## Verified Figure Inventory & Exact Mathematical Data

| # | Label | Section | Status | Exact Verified Coordinates / Values & Visual Inspection Notes |
| :-: | :--- | :---: | :---: | :--- |
| 1 | `fig:m17_barycentric` | 2.1 | REPAIRED | Logical $A(0,0), B(6,0), C(0,6), P(2,1)$ with $2\Delta = 36$, $E_{BC}=18, E_{CA}=12, E_{AB}=6$, $(\alpha,\beta,\gamma)=(\frac{1}{2}, \frac{1}{3}, \frac{1}{6})$. Repositioned $\alpha$ (`2.85, 2.06`), $\beta$ (`0.84, 1.54`), and $\gamma$ (`2.92, 0.29`) strictly inside open shaded interiors with zero edge/divider brushes; right card tightened to `7.1cm` at `x=7.35` (0pt overfull). |
| 2 | `fig:m17_perspective_interp` | 2.1 | NEW | Side-view pinhole camera with eye $O(0,0)$, screen plane $z=1$, and receding 3D floor $y=-2$ for $z \in [2, 8]$. Three equal screen steps $y_s \in \{-1.00, -0.75, -0.50, -0.25\}$ ($\Delta y_s = 0.25$) project onto exact floor hits $z \in \{2, \frac{8}{3}, 4, 8\}$ with unequal gaps $\Delta z \in \{0.67, 1.33, 4.00\}$ ($6\times$ widening), while $1/z_{\text{view}} \in \{\frac{4}{8}, \frac{3}{8}, \frac{2}{8}, \frac{1}{8}\}$ steps uniformly by $-\frac{1}{8}$. Highlights naive linear-$z$ error ($z=6$ vs. true $z=4$ at $t=\frac{2}{3}$) cleanly above rays. |
| 3 | `fig:m17_topleft_rule` | 2.2 | REPAIRED (`[B7]`) | Y-up CCW triangles $T_1=((0,0),(4,0),(4,4))$ and $T_2=((0,0),(4,4),(0,4))$ across all 25 lattice samples $\{0..4\}^2$: **(a) Naive $E \ge 0$** plots all **25** drawn samples ($10$ $T_1$-only + $10$ $T_2$-only + **5** red double-drawn diagonal samples $(0,0)..(4,4)$); **(b) Strict $E > 0$** plots the exact mathematically verified **$3 + 3 = 6$** strictly interior samples (`(2,1),(3,1),(3,2)` and `(1,2),(1,3),(2,3)`), leaving a **5-pixel** diagonal crack and 14 dropped outer-edge samples (note: corrects the casual "6+6" note in the brief to the exact $3+3=6$ lattice count); **(c) Top-Left Fill Rule** plots the exact **$6 + 10 = 16$** disjoint samples covering $\{0,1,2,3\} \times \{1,2,3,4\}$ with zero cracks and zero overdraw. Axis ticks offset `4.5pt` clear of the `(0,0)` red ring. |
| 4 | `fig:m17_segment_and_ray` | 2.3/2.4 | NEW | Two-panel figure: **(a)** $2\times 2$ grid of 2D segment intersection cases (`1. Proper Crossing (HIT)`, `2. T-Endpoint Touch (HIT)`, `3. Collinear Overlap (HIT)`, `4. Single Straddle (MISS)` proving both straddles are required); **(b)** 3D M\"oller--Trumbore triangle carpet $(V_0, \vec{E}_1, \vec{E}_2)$ pierced by ray $O + t\vec{D}$ at barycentric $(u, v) = (0.28, 0.28)$ with dashed continuation behind carpet and bottom hit-condition bar. All ray/edge/vector labels (`O+tD`, `E_1`, `E_2`, `uE_1`, `vE_2`, `Hit P(u,v)`) sit in wide open space with zero line crossings. |
| 5 | `fig:m17_clipping` | 2.5 | REPAIRED | Native-scale Sutherland--Hodgman near-plane clip ($z=1$ at $y=1.95$); $V_0=(3.10,0.52)$, $V_1=(5.45,4.05)$, $V_2=(0.85,4.05)$, exact $t=0.4051 \implies I_1=(4.05,1.95), I_2=(2.19,1.95)$. `Tri 2` centered at `(2.68, 2.34)` strictly inside the open teal interior of $\triangle I_1 V_2 I_2$ with generous clearance from $V_2 \to I_2$, $I_2 \to I_1$, and the dashed teal diagonal. |
| 6 | `fig:m17_convex_fan_bs` | 3.2 | NEW | Strictly convex 6-vertex CCW polygon $P_0(0,2), P_1(2,0), P_2(6,1), P_3(7,4), P_4(4,6), P_5(1,5)$ (all 6 corner turns strictly positive: $+10,+11,+11,+9,+8,+8$) and query $Q(5,2)$. Exact spoke turns $\operatorname{orient}(P_0, P_i, Q)$ for $i=1..5$: $[+10, +5, -10, -20, -15]$ (`T, T, F, F` monotonic prefix), winning shaded wedge $\triangle P_0 P_2 P_3$, and final edge check $\operatorname{orient}(P_2, P_3, Q) = +4 \ge 0$ (INSIDE). Compact 2-row trace table inside right card fits cleanly with zero overflow. |
| 7 | `fig:m17_convex_hull` | 3.3 | REPAIRED | Andrew's Monotone Chain on 7 sorted points $(0,2),(2,1),(3,3),(4,0),(4,5),(5,2),(7,2)$ scaled natively at `0.90cm/unit` with prefixed label `fig:m17_convex_hull`, canonical palette, dashed red pop cascade at $(4,0)$, and spotless non-overlapping vertex labels and legend card. |
| 8 | `fig:m17_sat_shadows` | 3.4 | NEW | Two strictly convex rotated quads $A=[(2.6,3.2),(4.0,6.0),(2.2,6.2),(1.2,4.4)]$ and $B=[(3.1,2.1),(5.7,2.1),(6.4,3.9),(4.6,4.9)]$ whose dashed upright AABBs visibly overlap on $[3.1,4.0]\times[3.2,4.9]$ (amber region), yet projecting onto unnormalized edge normal $\vec{n}_\perp = (2,-1)$ of $A$'s highlighted edge $(1.4, 2.8)$ yields disjoint 1D shadow intervals $[-2.0, +2.0]$ and $[+4.1, +9.3]$ with a highlighted `0.94cm` green `GAP!` and perpendicular dashed green separating line ($2x-y=3.05$). |
| 9 | `fig:m17_sweep_line` | 3.5 | REPAIRED | Sweep-and-Prune at $x = 6$ on boxes $A..E$ with prefixed label `fig:m17_sweep_line`. Native `0.77cm/unit` horizontal scale and widened right status card (`text width=5.55cm` at `x=9.90`) place all five bullets (`removed.`, `HIT!`, `miss.`, `skipped.`) cleanly on single lines with zero orphan wraps. |

---

## Visual Inspection Iterations Summary

1. **Pass 1 (Initial 9-Page 150 DPI Inspection):**
   - Figs. 5 and 7 passed immediately with zero defects.
   - Caught and fixed: 1.89pt overfull in Fig. 1; title/axis/ray overlaps in Fig. 2; slight `0`-tick brush against `(0,0)` ring in Fig. 3; Card 4 title overflow + `O+tD`/`Hit P(u,v)` edge brushes in Fig. 4; 77pt `tabular` overflow + badge crowding in Fig. 6; `AABBs overlap!` / `\vec{n}_\perp` crowding in Fig. 8; and bullet 4 `miss.` wrap in Fig. 9.
2. **Pass 2 (Full Re-inspection):**
   - Recompiled with **0 errors, 0 warnings, 0 Overfull/Underfull `\hbox`**.
   - Figs. 1, 3, 5, 6, 7, and 9 verified 100% spotless.
   - Applied three final surgical nudges: Fig. 2 `z=2` left of near ray, Fig. 4 `\vec{E}_1`/`\vec{E}_2` clear of ray crossings, and Fig. 8 `AABBs overlap!` drawn after Polygon $B$ centered in the open gap.
3. **Pass 3 (Final Verification on Pages 2, 4, 8):**
   - All 9 figures confirmed 100% collision-free, crisp, balanced, and publication-ready.
