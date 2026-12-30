# Stage 3B Writer Handoff — Module 17 (`m17`, Deliverable E4.5)

- **Target File Updated:** `learning_materials/17.computational_geometry.tex` (3,356 lines, 248,567 bytes, 100% pure ASCII)
- **Date:** 2026-12-30
- **Verbatim Embedding Verified:**
  - All **9 TikZ `figure` environments** from `.agents/scratch/m17/stage3/diagrams.tex` embedded **byte-for-byte verbatim** (`fig:m17_barycentric`, `fig:m17_perspective_interp`, `fig:m17_topleft_rule`, `fig:m17_segment_and_ray`, `fig:m17_clipping`, `fig:m17_convex_fan_bs`, `fig:m17_convex_hull`, `fig:m17_sat_shadows`, `fig:m17_sweep_line`).
  - All **7 standalone C++23 `lstlisting` blocks** from `.agents/scratch/m17/stage3/sec5_code.tex` embedded **byte-for-byte verbatim** (`lst:m17_primitives` through `lst:m17_sweep_line`).
- **Automated Hygiene Verification (Pre-Compile):** 0 non-ASCII bytes, 0 raw Markdown (`**`, backticks, `*(...)*`, `*...*`), 0 unescaped `#` in body, 0 platform names / `"competitive geometry"` / `"Contest Design"`, 0 interactivity substrings (including `"click"` / `"mouse clicks"`), 0 stacked framed boxes/figures outside Practice Sheet, 9 numbered + 3 unnumbered sections, 19 `makeindex`-safe `\idxterm{...}` entries, 58 labels (all non-`sol:*` prefixed `m17_`), 38 `\ref{...}` targets verified, 14 exercise/solution pairs (`ex1`–`ex14`) matched 1-to-1, 5 Further Reading `\url{https://...}` links, 0 algorithm-name spoilers in Practice Sheet, and 2 immutable Version History rows (`2026-11-29`, `2026-12-01`) preserved verbatim + 1 new `2026-12-30` row.

---

## 1. Clean-Slate Rewritten Scope (Rule 5)
Freshly rewritten from a clean whiteboard (retaining canonical LaTeX shell, verified figures/code, and immutable Version History rows):
- **Front Matter:** Restored canonical banner padding, normal-font `overviewbox`, canonical `\small\tableofcontents`, `\Needspace*{10\baselineskip}` before `prereqbox`, trimmed `prereqbox` Item 5 to a brief teaser, replaced `"competitive geometry"` with `"algorithmic geometry"`, added all cross-module links (`m00b`, `m03`, `m08`, `m11`, `m13`, `m15`, `m16`).
- **Section 1 (`sec:m17_foundations`):** Freshly rewritten `1.1` (non-axis-aligned bounding-box cross-product proof, 3D cyclic shadow areas, FOV cones, vector reflection, clamped point-to-segment projection) and `1.2` (slope-clearing discovery of `orient`, tight $4M^2$ vs. $8M^2$ overflow proof, exact Two-Half-Plane `polar_less` with $120^\circ$ cycle counterexample).
- **Section 2 (`sec:m17_graphics_core`):** Freshly rewritten `2.1` (height-ratio/balance-plate barycentric proof + promoted Perspective-Correct $1/z_{\text{view}}$ story and 3-line plane-division proof), `2.2` (infinitesimal nudge proof for shared edges & multi-triangle vertices, Y-down verification, incremental additive Pineda deltas, sign-bit OR explanation), `2.3` (dedicated 2D Segment Intersection + parametric hit + Circle primitives), `2.4` (dedicated M\"oller--Trumbore carpet derivation + $\det$ front/back sign + shadow acne/`NaN` guards + Kay--Kajiya Ray--AABB slab test), and `2.5` (Sutherland--Hodgman scissors walk, $O(P(V+P))$ / 9-vertex frustum, $A\cap B$, and $f(V)=0$ duplicate/`[V,V,V]` guard).
- **Section 3 (`sec:m17_polygons_hulls_sweep`):** Freshly rewritten `3.1` (shifted Shoelace cancellation + criss-cross layout + `__int128` overflow & bowtie trap + Pick's Theorem + dedicated Dan Sunday Winding Number with string-tied-to-runner and exact 3-case vertex invariance), `3.2` (dedicated $O(\log N)$ Convex Fan Binary Search + collinear closing-edge false-positive trap), `3.3` (polar-angle hook, bottom bowl + top roof mental model, full upper-hull pop trace, `keep_collinear` guard, and Rotating Calipers $O(H)$ diameter), `3.4` (dedicated 2D SAT with flashlight shadows, slide-until-kiss proof, unnormalized integer scaling, concave & 3D caveats), and `3.5` (general Sweep-Line paradigm, 1D warm-up, exact $O(N\log N + K_X)$ SAP proof + vertical-stack $\Theta(N^2)$ trap, $O(N\log N)$ Closest Pair sweep-line with 8-sub-square packing proof, and Rectangle Union vertical-strip lens).
- **Section 4 (`sec:m17_worked_examples`):** 6 paper-reproducible worked examples (`4.1`–`4.6`), replacing ALL 4 recycled examples (old WE 2, 4, 5, 6) with completely fresh inputs and mentor inner monologue.
- **Section 6 (`sec:m17_patterns_rec`), Section 7 (`sec:m17_summary`), Section 8 (`sec:m17_glossary`), Section 9 (`sec:m17_further_reading`), Practice Sheet, and Solutions:** Consolidated redundant tables, added 3 disguised "Thinking Out Loud on a Blank Page" vignettes, fixed Section 7 footnote margin bleed (`\par\smallskip\noindent`), completed Glossary, wrapped all 5 Further Reading resources in `\url{https://...}`, and upgraded Exercises/Solutions (`ex1`–`ex14`) with zero Practice Sheet spoilers.

---

## 2. Revision Brief Checklist Mapping (`[B1]`–`[B9]`, `[M1]`–`[M10]`, `[E1]`–`[E6]`)

| ID | Status | Implementation Location & Verification |
| :---: | :---: | :--- |
| `[B1]` | Done | Canonical 9+3 structure (`sec:m17_foundations`..`sec:m17_further_reading` + Practice Sheet, Solutions, Version History); preamble synced verbatim with `canonical_preamble.tex` (`hyperref` after `tikz`, `\whybeat`, canonical `\titlespacing` & `\lstset`, canonical banner/TOC + `\Needspace*{10\baselineskip}` before `prereqbox`). |
| `[B2]` | Done | Full prose, traces, diagrams, and verbatim C++23 implementations for Dan Sunday Winding Number (`3.1`, `lst:m17_polygons_sat`), $O(\log N)$ Convex Fan Binary Search (`3.2`, `fig:m17_convex_fan_bs`, `lst:m17_polygons_sat`), and exact integer 2D SAT (`3.4`, `fig:m17_sat_shadows`, `lst:m17_polygons_sat`). |
| `[B3]` | Done | `3.2` + `ex10` + `lst:m17_polygons_sat`: requires strict convexity ($N \ge 3$, no 3 consecutive collinear vertices), explicitly guards boundary rays `P0->P1` and `P0->P_{N-1}` via `on_segment`, traces the `[(0,0),(4,0),(4,4),(0,4),(0,2)]` / $Q=(0,6)$ false-positive trap, and notes `>= 0` treats boundary as inside. |
| `[B4]` | Done | `2.5` + WE `4.4` + `lst:m17_clipping`: guards `n < 3`, suppresses `lerp` on `fs == 0.0` (IN$\to$OUT) and `fe == 0.0` (OUT$\to$IN) preventing `[V,V,V]` and boundary duplicates, returns `{}` if `out.size() < 3`, and notes linear attribute clipping holds in pre-projection 3D view / 4D clip space. |
| `[B5]` | Done | `1.2` + `3.1` + `lst:m17_primitives` + `lst:m17_polygons_sat`: explains tight $4M^2$ triangle `orient` bound vs. $8M^2$ arbitrary vector bound, `__int128` `orient_128`/`orient_sign` for $M = 2\times 10^9$, `__int128`-accumulated `polygon_area2_128` preventing mid-loop `int64_t` UB, and self-intersecting bowtie $2A = 0$ counterexample. |
| `[B6]` | Done | `3.5` + `ex14(2)` + Sec. 7 + `lst:m17_sweep_line`: states and proves exact $O(N\log N + K_X)$ runtime, proves amortized $O(N + K_X)$ cost of `std::erase_if`, shows vertical-stack $\Theta(N^2)$ degeneracy with $K = 0$, notes axis-variance / insertion sort / Segment Tree on $Y$ (`\modlink{m16}{Module~16}`), and filters `NaN`/inverted boxes before sorting. |
| `[B7]` | Done | `fig:m17_topleft_rule` + `2.2` match exact counts (Panel (a) 25 naive pixels with 5 double-drawn red diagonal pixels; Panel (b) $3+3=6$ strictly interior pixels with 5-px crack; Panel (c) $6+10=16$ Top-Left pixels). `1.1` explicitly separates unsigned $\theta \in [0^\circ, 180^\circ]$ from signed CCW $\theta_{\text{ccw}} \in (-180^\circ, 180^\circ]$ for non-zero vectors. |
| `[B8]` | Done | `\par\smallskip\noindent` placed directly after `\end{tabularx}\endgroup` in Section 7; `\idxterm{Moller--Trumbore Ray--Triangle Intersection@M\"oller--Trumbore Ray--Triangle Intersection}` + 19 Title Case singular `makeindex`-safe `\idxterm` entries; all non-`sol:` labels prefixed `m17_`. |
| `[B9]` | Done | Curiosity hooks lead every major topic before `notationbox`; zero stacked boxes; dedicated flagship subsections for 2D Segments, M\"oller--Trumbore, $1/z_{\text{view}}$ Interpolation, Dan Sunday Winding, $O(\log N)$ Fan BS, and 2D SAT; all 4 recycled Worked Examples replaced with fresh scenarios (`4.2`–`4.6`). |
| `[M1]` | Done | `1.1` proves 2D cross via bounding-box subtraction on $(3,1)$ and $(1,2)$, teaches 3D cyclic shadow areas + right-hand thumb cue; `1.2` derives `orient` by clearing denominators in naive slope comparison. |
| `[M2]` | Done | `2.1` teaches height-ratio/balance-plate model (`> 0` strict interior, Y-down note), embeds `fig:m17_perspective_interp`, gives 3-line plane-division proof ($aX+bY+cZ=d \implies 1/Z$ linear), and distinguishes $z_{\text{view}}$ / $w_{\text{clip}} > 0$ from $z_{\text{ndc}}$. |
| `[M3]` | Done | `2.2` teaches infinitesimal nudge $P + (\varepsilon, -\varepsilon^2)$ for edges & shared vertices, traces Y-down $((0,0),(4,0),(4,4))$ ($\operatorname{orient}=+16 > 0$ visually CW), derives incremental Pineda deltas ($\Delta_x = a_y - b_y, \Delta_y = b_x - a_x$), explains fixed-point `-1` ULP bias, `(e_ab | e_bc | e_ca) >= 0` sign-bit OR, and streaming $O(1)$ vs. collected $O(B_w B_h)$ space. |
| `[M4]` | Done | `2.4` bridges $(\alpha,\beta,\gamma) \leftrightarrow (1-u-v, u, v)$ (disambiguating texture UVs), shows scalar triple product swaps, explains $\det = -\vec{D}\cdot(\vec{E}_1\times\vec{E}_2)$ front/back sign, `cull_backface`, `t_min > 0` shadow acne, area/$|\vec{D}|$ scaling, $\pm\varepsilon$ seam slack, and `NaN`-rejecting `!(...)` guards. |
| `[M5]` | Done | `2.5` teaches scissors-yard walk, derives $O(V)$ / $O(P(V+P))$ / 9-vertex frustum, defines triangle fan $(Q_0, Q_i, Q_{i+1})$, covers $O(NM)$ convex intersection $A\cap B$ and canonical edge order $\min(S,E)\to\max(S,E)$. |
| `[M6]` | Done | `3.1` traces shifted $3\times 2$ rectangle showing negative wedge cancellation, links $P_i\times P_{i+1} = \operatorname{orient}(O,P_i,P_{i+1})$ + criss-cross shoelace table; gives exact 3-case Dan Sunday vertex invariance, rightward ray, string-tied-to-runner model, CW $\text{wn}=-1 \ne 0$, and integer-scaled L-shape trace. |
| `[M7]` | Done | `3.3` adds polar-angle headache hook, bottom-bowl + top-roof model, upper-hull left-turn analogy + full upper-hull pop trace, accurate `lower.size() == pts.size()` note; `3.4` scopes SAT to 2D compact convex polygons with 3D edge-edge caveat, concave counterexample, unnormalized integer scaling, `<` vs. `<=`, and $O((N+M)^2)$. |
| `[M8]` | Done | All 7 Section 5 listings embedded verbatim from Stage 3A (`Vec2i`/`Vec2d`/`Vec3`, `#include <compare>`, `in_segment_bbox` vs. `on_segment`, `std::span`, `label=lst:m17_*`, clean formatting). |
| `[M9]` | Done | Upgraded all inline & Practice Sheet exercises: zero Practice Sheet algorithm spoilers; Ex. 3 adds $1/z_{\text{view}}$ depth; Ex. 4 uses fresh tilted triangle pair + short title; Ex. 9 derives Pineda stepping deltas; Ex. 10 debugs Fan BS closing-edge trap; Ex. 12 adds concave L-shape SAT counterexample; Ex. 13 traces valley-grazing winding; Ex. 14 covers 4 disguised cold tasks incl. SAP vertical-stack trap; Sol. 5 uses `"3D raycast picking"`; plain English replaces `L[:-1] + U[:-1]`. |
| `[M10]` | Done | Canonical preamble synced; all 9 repaired/new TikZ figures embedded verbatim; zero stacked boxes; jargon glossed (`branch cut`, `$z$-buffer`, `UV`, `TLE`, `fixed-point snapping`); complete Sec. 8 Glossary; all 5 Further Reading links wrapped in `\url{https://...}`. |
| `[E1]` | Done | `1.1` + `ex1(b)` + `lst:m17_primitives`: Point-to-Line $d_\perp$, Clamped Point-to-Segment projection ($t\in[0,1]$, $A=B$ guard, exact $d^2$), Stealth FOV cone, and Mirror/Billiard reflection. |
| `[E2]` | Done | `1.2` + `ex2(b)` + Sec. 6 Vignette 2 + `lst:m17_primitives`: Exact Two-Half-Plane `polar_less` with $120^\circ$ non-transitive cycle proof and `(0,0)` guard. |
| `[E3]` | Done | `2.3` (2D parametric hit $t = ((C-A)\times\vec{u})/(\vec{r}\times\vec{u})$ + squared-distance Circle primitives) and `2.4` + WE `4.3` + `ex5(c)` + `lst:m17_intersections` (Kay--Kajiya 3D Ray--AABB slab test with `0 * inf = NaN` guard). |
| `[E4]` | Done | `3.1` + WE `4.5` + `lst:m17_polygons_sat`: Pick's Theorem ($|2A| = 2I + B - 2$, $B = \sum\gcd(|\Delta x_i|,|\Delta y_i|)$ via `\modlink{m03}{Module~03}`). |
| `[E5]` | Done | `3.3` + WE `4.6` + `ex7(a)` + `lst:m17_hull_calipers`: Rotating Calipers $O(H)$ diameter ("two parallel wooden boards" + two-pointer sweep via `\modlink{m13}{Module~13}`). |
| `[E6]` | Done | `3.5` + `ex14(3)` + `lst:m17_sweep_line`: $O(N\log N)$ Closest Pair Sweep-Line (`std::set` $Y$-window + 8-sub-square packing bound) + Rectangle Union vertical-strip lens (`\modlink{m16}{Module~16}`). |

---

## 3. Inventory of All Numerical Calculations, Traces, Examples & Exercises (For Stage-4 Python Audit)

1. **Sec. 1.1:**
   - 2D cross bounding-box proof: $\vec{a}=(3,1), \vec{b}=(1,2) \implies 12 - 3 - 2 - 2 = +5$; swapped $\vec{b}\times\vec{a}=-5$.
   - 3D cross: $(2,1,0) \times (0,3,1) = (1, -2, 6)$, dot checks $= 0, 0$.
   - Stealth FOV ($G=(0,0), \vec{f}=(1,0), \cos^2 45^\circ=\frac{1}{2}$): $P_1=(3,2)$ ($9 \ge 6.5$, in), $P_2=(2,3)$ ($4 < 6.5$, out), $P_3=(-3,1)$ ($\vec{d}\cdot\vec{f}=-3 \le 0$, out).
   - Reflection: $\vec{v}=(1,-7), \hat{n}=(\frac{3}{5},\frac{4}{5}) \implies \vec{v}\cdot\hat{n}=-5, \vec{r}=(7,1), |\vec{v}|^2=|\vec{r}|^2=50$.
   - Clamped projection on $A=(0,0), B=(4,0)$: $P_1=(1,3) \implies t=0.25, Q=(1,0), d^2=9$; $P_2=(6,3) \implies t=1.5\to 1, Q=(4,0), d^2=13$.
2. **Sec. 1.2:**
   - `orient` on $A=(1,1), B=(5,2)$: $C_1=(3,4)\to +10$, $C_2=(9,3)\to 0$, $C_3=(4,0)\to -7$.
   - Polar $120^\circ$ cycle: $\vec{v}_1=(1,0), \vec{v}_2=(-1,2), \vec{v}_3=(-1,-2) \implies \vec{v}_1\times\vec{v}_2=+2, \vec{v}_2\times\vec{v}_3=+4, \vec{v}_3\times\vec{v}_1=+2$.
3. **Sec. 2.1 (`fig:m17_barycentric`, `fig:m17_perspective_interp`):**
   - $A(0,0), B(6,0), C(0,6), P(2,1) \implies 2\Delta=36, E_{BC}=18, E_{CA}=12, E_{AB}=6, (\alpha,\beta,\gamma)=(\frac{1}{2},\frac{1}{3},\frac{1}{6})$.
   - Pinhole floor $y=-2, z\in[2,8]$, screen $z=1$, $y_s\in\{-1,-0.75,-0.5,-0.25\} \implies z\in\{2,\frac{8}{3},4,8\}$, gaps $\{0.67, 1.33, 4.00\}$, $1/z\in\{\frac{4}{8},\frac{3}{8},\frac{2}{8},\frac{1}{8}\}$, linear guess at $t=\frac{2}{3}$ is $z=6$ vs. true $4$.
4. **Sec. 2.2 (`fig:m17_topleft_rule`):**
   - $T_1=((0,0),(4,0),(4,4))$, $T_2=((0,0),(4,4),(0,4))$ on $\{0..4\}^2$: Naive $E\ge 0 \to 25$ (5 double-drawn); Strict $E>0 \to 3+3=6$; Top-Left $\to 6+10=16$ covering $\{0..3\}\times\{1..4\}$.
   - Y-down check on $((0,0),(4,0),(4,4))$: $\operatorname{orient}=+16 > 0$.
5. **Sec. 2.3 & 2.4 (`fig:m17_segment_and_ray`):**
   - 2D hit: $(0,0)\text{--}(4,4)$ vs. $(0,4)\text{--}(4,0) \implies t=\frac{-16}{-32}=\frac{1}{2}, P_{\text{hit}}=(2,2)$.
   - Inline M\"oller--Trumbore: $V_0(0,0,4), V_1(2,0,4), V_2(0,2,4)$, $O(0.5,0.5,8), \vec{D}(0,0,-1) \implies \vec{P}=(2,0,0), \det=+4, u=\frac{1}{4}, \vec{Q}=(0,8,-1), v=\frac{1}{4}, t=4$.
   - Inline Ray--AABB: box $[2,6]\times[1,5]\times[0,4]$, $O=(0,0,2), \vec{D}=(1,1,0) \implies X=[2,6], Y=[1,5], Z\text{ pass} \implies [2,5]$.
6. **Sec. 2.5 (`fig:m17_clipping`):**
   - $V_0(-1,0,-1), V_1(3,2,3), V_2(-3,4,3)$ vs. $z\ge 1 \implies I_1=(1,1,1), I_2=(-2,2,1)$.
7. **Sec. 3.1:**
   - Shifted rectangle $(2,1)\to(5,1)\to(5,3)\to(2,3)$: terms $[-3, +10, +9, -4] \implies 2A=+12, A=6$; Pick: $B=10, I=2$.
   - L-shape $(0,0)\to(8,0)\to(8,2)\to(2,2)\to(2,8)\to(0,8)$: $P(1,1) \implies \text{wn}=+1$ (CW: $-1$), $Q(4,2) \implies \text{wn}=0$.
8. **Sec. 3.2 (`fig:m17_convex_fan_bs`):**
   - 6-gon $P_0(0,2), P_1(2,0), P_2(6,1), P_3(7,4), P_4(4,6), P_5(1,5)$, $Q(5,2)$: spokes $[+10, +5, -10, -20, -15]$, final $\operatorname{orient}(P_2,P_3,Q)=+4$.
   - Trap: `[(0,0),(4,0),(4,4),(0,4),(0,2)]`, $Q(0,6) \implies$ spokes $[+24, +24, 0, 0]$, $\operatorname{orient}(P_3,P_4,Q)=0$.
9. **Sec. 3.3 (`fig:m17_convex_hull`):**
   - 7 points $(0,2),(2,1),(3,3),(4,0),(4,5),(5,2),(7,2)$: $L=[(0,2),(4,0),(7,2)]$, $U=[(7,2),(4,5),(0,2)]$, full upper-hull pop signs $(-6, +15, -5, +9, 0, -10)$.
   - Rotating Calipers on 4-hull $[(0,2),(4,0),(7,2),(4,5)]$: $\text{diam}^2 = 49$.
10. **Sec. 3.4 (`fig:m17_sat_shadows`):**
    - $A=[(2.6,3.2),(4.0,6.0),(2.2,6.2),(1.2,4.4)]$, $B=[(3.1,2.1),(5.7,2.1),(6.4,3.9),(4.6,4.9)]$, $\vec{n}_\perp=(2,-1) \implies A\to[-2.0,+2.0], B\to[+4.1,+9.3]$.
11. **Sec. 3.5 (`fig:m17_sweep_line`):**
    - Closest Pair 5 points $(0,0),(2,3),(4,1),(5,2),(9,0) \implies \text{best}^2 = 2$.
12. **Sec. 4 Worked Examples (All 6):**
    - **WE 4.1:** $A(1,1,10), B(7,2,4), C(3,6,16), P(4,3) \implies 2\Delta=28, (\frac{8}{28},\frac{11}{28},\frac{9}{28}), z_{\text{lin}}=\frac{67}{7}\approx 9.5714, z_{\text{persp}}=\frac{320}{47}\approx 6.8085$.
    - **WE 4.2 (NEW):** $T_1((1,1),(5,1),(3,5))$ ($\operatorname{orient}=+16$, biases $(-1,-1,0)$, 6 px) & $T_2((1,1),(3,5),(0,4))$ ($\operatorname{orient}=+10$, biases $(-1,0,0)$, 5 px), disjoint; Pineda steps $AB(0,+4), BC(-4,-2), CA(+4,-2)$, start $(1,1)\to(-1,15,0)$, row $y=3$ across $x=1..5$: $(7,11,-4),(7,7,0),(7,3,4),(7,-1,8),(7,-5,12)$.
    - **WE 4.3 (NEW):** 2D $(1,1)\text{--}(7,4)$ vs. $(2,5)\text{--}(6,1) \implies$ orients $(+21,-15,-20,+16), t=\frac{5}{9}, P_{\text{hit}}=(\frac{13}{3},\frac{8}{3})$. 3D AABB $[1,5]\times[0,4]\times[2,6]$ with $O(0,1,-1), \vec{D}(1,0,2) \implies [1.5,3.5]$; M\"oller--Trumbore vs. $V_0(1,0,2), V_1(5,0,6), V_2(1,4,2) \implies \vec{P}=(-8,0,4), \det=-16, u=\frac{1}{4}, \vec{Q}=(4,-8,-4), v=\frac{1}{4}, t=2$, hit $(2,1,3)$.
    - **WE 4.4 (NEW):** $A(0,0,-1,0), B(4,0,3,1), C(0,4,1,1)$ clipped by $z\ge 1 \implies [(2,0,1,\frac{1}{2}), (4,0,3,1), (0,4,1,1)]$, then clipped by $x\le 3 \implies [(3,0,2,\frac{3}{4}), (3,1,\frac{5}{2},1), (0,4,1,1), (2,0,1,\frac{1}{2})]$.
    - **WE 4.5 (NEW):** Crown $(0,0),(6,0),(6,4),(4,2),(2,4),(0,2) \implies 2A=36, B=18, I=10$, $\text{wn}(1,2)=+1, \text{wn}(1,4)=0$. 5-gon $(0,0),(5,0),(6,3),(3,6),(0,4)$ (turns $[15,12,15,12,20]$): $Q_1(3,3) \implies$ spokes $[15,9,-9,-12], \operatorname{orient}(P_2,P_3,Q_1)=+9$ (IN); $Q_2(0,5) \implies o_{\text{last}}=0$, `on_segment` returns `false`.
    - **WE 4.6 (NEW):** 7 pts $\to \mathcal{H}=[(1,1),(5,1),(6,4),(2,5)]$, Calipers $\text{diam}^2=34$, SAT vs. $B=[(5,0),(8,0),(8,3)]$ along $\vec{n}_\perp=(3,-1) \implies \mathcal{H}\to[1,14], B\to[15,24]$ (disjoint).
13. **Exercises 1–14 (`sol:ex1`–`sol:ex14`):**
    - `ex1`: $\vec{u}\cdot\vec{v}=-5$ (obtuse), $\vec{u}\times\vec{v}=+14$ (CCW, area $7$); $Q=(4,0), d^2=10$.
    - `ex2`: $50000^2 = 2.5\times 10^9 \to -1{,}794{,}967{,}296$ (32-bit wrap); polar cycle $(1,0),(-1,2),(-1,-2)$.
    - `ex3`: $2\Delta=16, (\frac{1}{2},\frac{1}{4},\frac{1}{4}), z_{\text{lin}}=5, z_{\text{persp}}=\frac{60}{19}\approx 3.158$.
    - `ex4` (NEW): $T_1((0,0),(4,2),(2,4))$, $T_2((0,0),(2,4),(0,4))$: $(1,2)\to T_1$, $(2,1)\to$ neither, $(0,2)\to T_2$, $(0,4)\to T_2$.
    - `ex5`: collinear disjoint/overlap; backward ray $t=-5$; slab `0 * inf = NaN`.
    - `ex6`: quad $[(3,1.5,1,0.5),(6,3,4,1),(0,6,2,1),(0,4.5,1,0.75)]$.
    - `ex7`: strict 4-gon ($\text{diam}^2=32$), non-strict 5-gon, all-collinear guard.
    - `ex8`: SAP pairs $(B_1,B_3),(B_2,B_3),(B_2,B_4)$.
    - `ex9` (NEW): $\Delta_x = a_y - b_y, \Delta_y = b_x - a_x$; $A(1,2), B(5,0) \implies \Delta_x=+2, \Delta_y=+4, E(0,0)=-10, E(1,0)=-8, E(0,1)=-6$.
    - `ex10` (NEW): `[(0,0),(4,0),(4,4),(0,4),(0,2)]`, $Q(0,6) \implies$ false positive from collinear closing edge.
    - `ex11`: $\vec{P}=(-6,0,0), \det=-36, u=\frac{1}{3}, \vec{Q}=(0,-36,-6), v=\frac{1}{6}, t=6$, hit $(2,1,6)$.
    - `ex12`: $(1,1)$ gives $[0,6]$ vs. $[7,11]$; concave L-shape + inner square counterexample.
    - `ex13` (NEW): pentagon $(0,0),(4,0),(4,4),(2,2),(0,4)$, $P(1,2)\to\text{wn}=+1$, $Q(2,3)\to\text{wn}=0$.
    - `ex14` (NEW): 4 disguised triage scenarios (Fan BS, SAP $K_X$ vertical-stack trap, Closest Pair + Hull/Calipers, Near-Plane Clipping + $1/z_{\text{view}}$).

---

## 4. Pending `00.problem_solving_guide.tex` Sync Queue Rows (For Coordinator)

Append these exact rows to the `00.problem_solving_guide.tex` Sync Queue (Phase E5.2) when updating `learning_materials/00.problem_solving_guide.tex`:

| Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
| :--- | :--- | :--- | :---: |
| ``sort $N$ points $360^\circ$ around a pivot without floats'' | Split into upper/lower $180^\circ$ half-planes, compare via exact 128-bit `cross > 0`, guard `(0,0)` | Exact Two-Half-Plane Polar Sort (`polar_less`) | `\modlink{m17}{Module~17}` |
| ``closest point on a wall/segment'', ``FOV cone'', ``mirror bounce'' | Clamped dot projection $t \in [0, 1]$, squared dot inequality, $\vec{v} - 2(\vec{v}\cdot\hat{n})\hat{n}$ | Clamped Point-to-Segment Projection / Dot-Cross | `\modlink{m17}{Module~17}` |
| ``fast 3D bounding-box ray test'' (BVH internal nodes) | Intersect 3 axis-aligned 1D slab time intervals with explicit $d = 0$ `NaN` guard | Kay--Kajiya Ray--AABB Slab Test | `\modlink{m17}{Module~17}` |
| ``count integer grid points strictly inside a simple polygon'' | Combine exact Shoelace $|2A|$ with boundary $\sum \gcd(|\Delta x_i|, |\Delta y_i|)$ | Pick's Theorem ($2A = 2I + B - 2$) | `\modlink{m17}{Module~17}` |
| ``farthest pair of $N \le 10^5$ points (diameter)'' | Build strict CCW convex hull, then sweep antipodal two-pointer pair in $O(H)$ | Andrew's Monotone Chain + Rotating Calipers | `\modlink{m17}{Module~17}` |
| ``closest pair of $N \le 10^5$ points in 2D'' | Sort by $X$, maintain `std::set` $Y$-window of width $d \times 2d$ ($\le 8$ candidates/pt) | Closest Pair Sweep-Line ($O(N \log N)$) | `\modlink{m17}{Module~17}` |
| *(Refinement)* Existing Sweep-and-Prune row | Clarify exact complexity as $O(N \log N + K_X)$ ($X$-overlapping pairs, noting vertical-stack $\Theta(N^2)$ trap & axis-variance / Segment Tree $Y$ fix) | Sweep-and-Prune (SAP) | `\modlink{m17}{Module~17}` |
