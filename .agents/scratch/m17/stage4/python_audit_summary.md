# Stage 4 Post-Rewrite Independent Python Math Audit — Module 17 (`m17`)

- **Date:** 2026-12-30
- **Target:** `learning_materials/17.computational_geometry.tex` (revised Stage 3B version)
- **Overall Result:** **44 / 44 checks across 11 suites PASSED** (zero arithmetic, trace, counterexample, or formula errors across all existing and newly authored content).

## Verification Matrix

| Suite | Scope | Status | Verified Identities, Traces, Counterexamples & Exercises |
| :--- | :--- | :---: | :--- |
| **1. Sec. 1.1 Vectors, Cross, FOV, Reflection & Projection** | Non-axis-aligned cross, 3D cross, FOV cone, mirror bounce, clamped projection | PASS | `(3,1)x(1,2)=12-3-2-2=+5`, swapped `-5`; `(2,1,0)x(0,3,1)=(1,-2,6)` orthogonal; FOV `(3,2)` in, `(2,3)` out, `(-3,1)` out; reflection `(1,-7)` off `(3/5,4/5)` -> `(7,1)` (`|v|^2=|r|^2=50`); clamped projection `(1,3)->t=0.25, d^2=9`, `(6,3)->t=1, d^2=13`. |
| **2. Sec. 1.2 Orientation & Polar Cycle** | Exact `orient`, $120^\circ$ non-transitive cycle, tight $4M^2$ bound | PASS | `orient((1,1),(5,2),C) = [+10, 0, -7]`; polar cycle `(1,0), (-1,2), (-1,-2)` cross signs `(+2, +4, +2)`; tight triangle `orient` max $= 4M^2$. |
| **3. Sec. 2.1 Barycentrics & Perspective $1/z$** | Fig. 1 (`m17_barycentric`) & Fig. 2 (`m17_perspective_interp`) | PASS | `A(0,0),B(6,0),C(0,6),P(2,1) -> 2Delta=36, E=(18,12,6), (1/2,1/3,1/6)`; pinhole floor `y=-2` hits `z = 2, 8/3, 4, 8` (`1/z = 4/8, 3/8, 2/8, 1/8`), naive linear at `t=2/3` is `6` vs. true `4`. |
| **4. Sec. 2.2 Top-Left Fill Rule** | Fig. 3 (`m17_topleft_rule`) across all 25 lattice points `{0..4}^2` | PASS | Naive $E \ge 0$ draws `25` pixels (`5` double-drawn red diagonal); Strict $E > 0$ draws `3 + 3 = 6` interior pixels; Top-Left draws exact disjoint `6 + 10 = 16` partition of `{0..3}x{1..4}`. |
| **5. Sec. 2.3 & 2.4 Segments, M\"oller--Trumbore & Ray--AABB** | 2D parametric hit, inline 3D hit, inline Ray--AABB | PASS | `(0,0)-(4,4)` vs `(0,4)-(4,0) -> t=1/2, (2,2)`; inline MT `P=(2,0,0), det=+4, u=1/4, Q=(0,8,-1), v=1/4, t=4`; inline AABB `[2,5]`. |
| **6. Sec. 2.5 Sutherland--Hodgman Clipping** | Fig. 5 (`m17_clipping`) & duplicate-free `f(V)=0` suppression | PASS | Near-plane `z >= 1` clip outputs `[(1,1,1),(3,2,3),(-3,4,3),(-2,2,1)]`; `f=(0,-1,-1) -> []` (zero `[V,V,V]`); `f=(0,-1,+1)` outputs 3 distinct vertices. |
| **7. Sec. 3.1 Shifted Shoelace, Pick's & Winding** | Shifted rectangle cancellation, Pick's Theorem, integer L-shape | PASS | `(2,1)->(5,1)->(5,3)->(2,3)` terms `[-3, +10, +9, -4] -> 2A=12, A=6`, Pick `B=10, I=2`; L-shape `wn(1,1)=+1` (CW `-1`), `wn(4,2)=0`. |
| **8. Sec. 3.2 $O(\log N)$ Convex Fan Binary Search** | Fig. 6 (`m17_convex_fan_bs`) 6-gon & collinear closing-edge trap | PASS | 6-gon `Q(5,2)` spokes `[+10, +5, -10, -20, -15]`, final `orient(P2,P3,Q)=+4`; collinear trap `[(0,0),(4,0),(4,4),(0,4),(0,2)]` at `(0,6)` confirmed. |
| **9. Sec. 3.3–3.5 Hull, Calipers, SAT & Closest Pair** | Fig. 7 (`m17_convex_hull`), Fig. 8 (`m17_sat_shadows`), Closest Pair | PASS | 4-hull `diam^2 = 49`; SAT normal `(2,-1)` gives `A -> [-2.0, +2.0]` vs. `B -> [+4.1, +9.3]`; Closest Pair 5 points `best^2 = 2`. |
| **10. Worked Examples 4.1–4.6** | All 6 fresh paper-reproducible worked traces | PASS | WE 4.1 `z_lin=67/7, z_persp=320/47`; WE 4.2 `T1` (`6` px) & `T2` (`5` px) disjoint, Pineda row `y=3` verified across `x=1..5`; WE 4.3 2D `t=5/9, (13/3, 8/3)`, 3D AABB `[1.5,3.5]`, MT `det=-16, u=v=1/4, t=2`; WE 4.4 2-plane clip verified; WE 4.5 crown `2A=36, B=18, I=10`, `wn=+1/0`, 5-gon Fan BS verified; WE 4.6 `diam^2=34`, SAT `[1,14]` vs `[15,24]`. |
| **11. Exercises 1–14** | All numerical, trace, debug, edge-case & derive solutions | PASS | Ex. 3 `z_lin=5, z_persp=60/19`; Ex. 4 tilted Top-Left ownership `(1,2)->T1, (2,1)->none, (0,2)/(0,4)->T2`; Ex. 9 Pineda deltas `(+2,+4)` & `(-10,-8,-6)`; Ex. 13 pentagon `wn(1,2)=+1, wn(2,3)=0`. |
