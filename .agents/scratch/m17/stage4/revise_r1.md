# Stage 4 Round-1 Consolidated Revision List: `m17` (`17.computational_geometry.tex`)

- **Date:** `2026-12-30`
- **Round-1 Verdicts:** `post-human: REVISE` (1 BLOCKER, 3 MAJOR; **0 `THIN-OR-DRY`**) | `post-scholar: REVISE` (5 MAJOR math/precondition items) | `post-tech-visual: REVISE` (4 MAJOR layout/notation items)
- **Standalone Build (`m17`):** `[PASS]`, `68` pages, `cpp_checked=7`, `0` errors, `0` warnings, `44/44` Python checks passed, `0` interactivity grep hits.
- **Phase E4 Boundary `--book` Gate (`complete_study_guide.tex`):** `[PASS]` (`1030` pages, `0` errors, `1` pre-existing warning: `Duplicate hyperref destination: name{table.14.5}` originating from `12.bit_manipulation_and_bitmasks.tex` L2679 `xltabular` `\caption`; `m17` itself emitted `0` errors and `0` warnings in the compendium).

## Locked Artifacts (Do NOT Re-Run Stage 3A)
- **C++23 Logic (`sec5_code.tex` / Listings 5.1–5.7):** **LOCKED** — `0` UB/overflow/`NaN`/header/logic defects across all 7 listings. Only one complexity comment on Line `2544` (`[R1-5]`) is updated (no executable code changes; `--cpp` will re-verify in Round 2). Do NOT spawn `cpp-engineer`.
- **TikZ Figures (`fig:m17_*`, 9 figures):** **LOCKED** — `0` layout/geometry/overlap defects across all 9 figures. Only one text label inside Fig. 4(b) on Line `1062` (`[R1-11]`) is updated (will visually verify Page 15 in Round 2). Do NOT spawn `diagram-artist`.
- **Version History:** **LOCKED** — keep the 2 immutable historical rows + single `2026-12-30` row untouched.

## Surgical Fixes for Stage 4-Revise / Round 2 (`[R1-1]`–`[R1-13]`)

### `[BLOCKER]`
- **`[R1-1]` (Post-Human | Lines 1349–1352, Subsec. 3.1 Dan Sunday Winding Number trace):**
  - **Defect:** On L-shape $(0,0)\to(8,0)\to(8,2)\to(2,2)\to(2,8)\to(0,8)$, the trace calls $Q=(4,2)$ "in the concave cutout" and concludes $\text{wn}=0\implies\textbf{outside}$, but $(4,2)$ lies directly on boundary edge $(8,2)\to(2,2)$—contradicting Line 1347 and Listing 5.5 (`point_in_polygon_winding`, L2684), which catches it via `on_segment` and returns `on_boundary = true`.
  - **Fix:** Replace $Q=(4,2)$ with $Q=(-1,2)$ (an exterior point aligned with the horizontal edge $(8,2)\to(2,2)$): it crosses downward edge $(0,8)\to(0,0)$ for $-1$, skips horizontal $(8,2)\to(2,2)$ and the excluded top endpoint of $(8,0)\to(8,2)$, and crosses upward edge $(2,2)\to(2,8)$ for $+1$, cancelling to $\text{wn} = -1 + 1 = 0 \implies \textbf{outside}$ (verify all 6 edges of $Q=(-1,2)$ in Round-2 Python audit).

### `[MAJOR]` — Arithmetic, Clarity & Mathematical Preconditions
- **`[R1-2]` (Post-Human | Line 1916, Worked Example 4.5 Part A):**
  - **Defect:** For downward edge $(6,4)\to(4,2)$ and $P=(1,2)$, the trace writes $\operatorname{orient}=(-2)(0)-(-2)(-5)=-10<0$, dropping $p_y - a_y = 2 - 4 = -2$ to $0$.
  - **Fix:** Correct to $(-2)(-2) - (-2)(-5) = 4 - 10 = -6 < 0$.
- **`[R1-3]` (Post-Human | Lines 432–435, Subsec. 1.1 Clamped Point-to-Segment Projection):**
  - **Defect:** Jumps straight to $t = \operatorname{clamp}(((P-A)\cdot\vec{ab})/(\vec{ab}\cdot\vec{ab}), 0, 1)$ without explaining why the denominator is squared length $|\vec{ab}|^2$ instead of $|\vec{ab}|$.
  - **Fix:** Add one bridging sentence showing that $(P-A)\cdot\vec{ab} = |\vec{ab}|\,|\overrightarrow{AP}|\cos\theta$, so dividing once by $|\vec{ab}|$ gives the shadow length and dividing a second time by $|\vec{ab}|$ normalizes it into the $[0,1]$ fraction $t$.
- **`[R1-4]` (Post-Human + Post-Scholar | Lines 378–385, Subsec. 1.1 Non-Axis-Aligned Cross Product Proof):**
  - **Defect:** Line 378 calls the two $1\times 1$ scraps "corner squares" without explaining why their dimensions generalize to $b_x \times a_y$ ($-2a_y b_x$ on Line 382), and Lines 380–385 omit the precondition that $\vec{b}$ lies counterclockwise from $\vec{a}$ ($a_x b_y \ge a_y b_x$).
  - **Fix:** Describe the scraps on Line 378 as "two small $b_x \times a_y$ ($1 \times 1$) corner rectangles" and add the explicit precondition "with $\vec{b}$ counterclockwise from $\vec{a}$ ($a_x b_y \ge a_y b_x$)" before expanding the geometric subtraction.
- **`[R1-5]` (Post-Scholar | Lines 1245, 2544, 3106, Sutherland–Hodgman Convex Precondition & Complexity):**
  - **Defect:** Line 1245 omits the **convex** precondition when claiming a half-plane clip adds $\le 1$ vertex (concave $V$-gons can gain $\lfloor V/2 \rfloor$ vertices in one pass), and Lines 1245, 2544, and 3106 claim `clip_convex_polygons` runs in $O(NM)$ even though clipping an $N$-gon against $M$ edges takes $O(M(N+M))$ (e.g., $N=3$ enclosing an $M$-gon does $\Theta(M^2)$ work).
  - **Fix:** Specify "a **convex** $V$-vertex polygon" on Line 1245, and update Lines 1245, 2544 (comment only), and 3106 to state $O(M(N+M))$ for clipping $A$ ($N$ verts) against $B$ ($M$ edges), noting that swapping two convex inputs so $M \le N$ yields $O(\min(N,M)(N+M)) = O(NM)$.
- **`[R1-6]` (Post-Scholar | Lines 1784–1790, Closest Pair 8-Square Packing Proof):**
  - **Defect:** Uses integer ceiling $d = \lceil \sqrt{\text{best}} \rceil$ inside the sub-square diagonal inequality $d/\sqrt{2} < d$ instead of comparing against the true minimum separation $\delta = \sqrt{\text{best}}$ (at $\text{best}=2$, $\delta=\sqrt{2}, d=2$, so $d/\sqrt{2} = \sqrt{2} = \delta$, breaking strict inequality).
  - **Fix:** Run the 8-square pigeonhole proof on the exact $\delta \times 2\delta$ box ($\delta/\sqrt{2} < \delta \implies \le 8$ points), then note that integer ceiling $d = \lceil \delta \rceil < \delta + 1$ widens the strip by $< 1$ unit and still holds only $O(1)$ candidates ($\le 8$ on $\mathbb{Z}^2$ even at $\text{best}=2$).
- **`[R1-7]` (Post-Scholar | Lines 415–418, Stealth-Guard FOV Cone Precondition):**
  - **Defect:** Gates on $\vec{d}\cdot\vec{f} > 0$ and squares $\frac{\vec{d}\cdot\vec{f}}{|\vec{d}||\vec{f}|} \ge \cos\phi$ without stating the acute half-angle precondition $\phi \in (0^\circ, 90^\circ)$ ($\cos\phi > 0$) and $\vec{d} \ne \vec{0}$.
  - **Fix:** Explicitly state "with acute half-angle $\phi \in (0^\circ, 90^\circ)$ (so $\cos\phi > 0$) and $\vec{d} \ne \vec{0}$" before the $\vec{d}\cdot\vec{f} > 0$ guard and squaring step.
- **`[R1-8]` (Post-Scholar | Lines 648–653, Perspective-Correct $1/z_{\text{view}}$ Plane Proof):**
  - **Defect:** Divides by $d$ to obtain $\frac{1}{Z} = \frac{a}{d}x_s + \frac{b}{d}y_s + \frac{c}{d}$ without stating $d \ne 0$.
  - **Fix:** Add the one-clause justification: "$d \ne 0$ for any non-edge-on triangle (if $d = 0$, the plane passes through the camera eye $O$ and projects to a degenerate $2\Delta = 0$ segment, already culled)."

### `[MAJOR]` — Visual Layout, Notation & `SKILL.md` Hygiene
- **`[R1-9]` (Post-Tech-Visual | Line 1372, Page 23 Margin Bleed):**
  - **Defect:** Single unbreakable inline math list `$P_0(0,2),\; P_1(2,0),\; P_2(6,1),\; P_3(7,4),\; P_4(4,6),\; P_5(1,5)$` bleeds ~1 cm past the right margin.
  - **Fix:** Split into breakable inline math spans: `$P_0(0,2)$, $P_1(2,0)$, $P_2(6,1)$, $P_3(7,4)$, $P_4(4,6)$, $P_5(1,5)$`.
- **`[R1-10]` (Post-Tech-Visual | Line 1367 Page 23 & Line 3305 Solution 10):**
  - **Defect:** `\texttt{on\_segment(P\_0, P\_\{N-1\}, Q)}` renders literal monospace curly braces.
  - **Fix:** Replace both (and adjacent `P_0, P_1, Q` calls) with `\texttt{on\_segment}$(P_0, P_1, Q)$` and `\texttt{on\_segment}$(P_0, P_{N-1}, Q)$`.
- **`[R1-11]` (Post-Tech-Visual | Line 1062 Page 15 Fig. 4b & Line 1842):**
  - **Defect:** Fig. 4(b)'s invariant bar states `Hit iff:` with strict `$t > t_{\min}$` (contradicting Sec. 2.4 L1116, Glossary L3164, and Listing 3 L2406 `t >= t_min`) and uses disallowed `iff` shorthand (also present on Line 1842).
  - **Fix:** Change Line 1062 to `\textbf{\color{primaryblue}Hit when:}\; $u \ge 0,\; v \ge 0,\; u + v \le 1,\; t \ge t_{\min}$`, replace `iff` with `if and only if` on Line 1842, and grep for any other standalone `iff` in `17.computational_geometry.tex`.
- **`[R1-12]` (Post-Tech-Visual | Line 1256 Page 18 & Line 1446 Page 23):**
  - **Defect:** Two colon-ending lead-in sentences sit stranded at the bottom of Pages 18 and 23 while their introduced boxes (`tryitbox` ex6 and `watchoutbox`) jump to the next page.
  - **Fix:** Insert `\Needspace*{11\baselineskip}` before Line 1256 and `\Needspace*{12\baselineskip}` before Line 1446.

### `[BOOK-WARN]` — Phase E4 Compendium Zero-Warning Polish
- **`[R1-13]` (Compendium `--book` Gate | `learning_materials/12.bit_manipulation_and_bitmasks.tex` Lines 2675 & 2679):**
  - **Defect:** Pre-existing `WARN: [PDF] Duplicate hyperref destination: name{table.14.5}` caused by `\caption` inside `xltabular` in Module 12 Section 7.
  - **Fix:** Remove the `\caption` line on Line 2679 of `12.bit_manipulation_and_bitmasks.tex` (matching Modules 15/16/17's clean `xltabular` format), update Line 2675 from `Table~\ref{tab:m12_complexity_reference}` to `The master summary table below`, verify `12.bit_manipulation_and_bitmasks.tex --strict-dir --pdf`, and re-run `--book --strict-dir` in Round 2 to confirm **0 errors, 0 warnings** across the entire compendium.
