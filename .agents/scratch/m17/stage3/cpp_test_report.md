# Stage 3A C++23 Verification & Runtime Test Report — Module 17 (`m17`)

- **Date:** 2026-12-29
- **Deliverable:** `.agents/scratch/m17/stage3/sec5_code.tex` (7 unified standalone C++23 listings)
- **Compiler:** `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`
- **Standalone Syntax Command:** `g++ -std=c++23 -fsyntax-only -Wall -Wextra -Werror -Wshadow`
- **Runtime Sanitizer Command:** `g++ -std=c++23 -O2 -Wall -Wextra -Werror -Wshadow -fsanitize=address,undefined`
- **Overall Result:** **7 / 7 standalone listings compiled with 0 errors and 0 warnings**; **7 / 7 runtime unit + randomized brute-force stress suites passed with 0 ASan/UBSan findings**.

---

## 1. Hygiene & Formatting Audit (`sec5_code.tex`)

| Check | Requirement | Result |
| :--- | :--- | :---: |
| Extraction via `verify_learning_materials.py` regex | Exact 7 listings extracted (zero `[` or `]` in `lstlisting[...]` options) | **PASS (7 / 7)** |
| Pure ASCII | Zero non-ASCII bytes (`ord(ch) <= 127`) | **PASS** |
| Max C++ code line width | `<= 82` characters across all 7 listings | **PASS (max 81 chars)** |
| Headers & `#include <compare>` | Explicit headers in every listing; `<compare>` included wherever `<=>` is used | **PASS (7 / 7)** |
| `using namespace std;` | Strictly forbidden | **PASS (0 occurrences)** |
| Label prefixing | All section, subsection, and listing labels prefixed with `m17_` | **PASS (15 / 15 labels)** |
| Unified API vocabulary | Unified `Vec2i`, `Vec2d`, `Vec3`, `dot`, `cross`, `orient`, `orient_128`, `orient_sign`, `in_segment_bbox`, `on_segment`, `dist_sq_128` | **PASS** |
| Temp scratch cleanup | External test harness removed completely; `learning_materials/` untouched | **PASS** |

---

## 2. Listing-by-Listing Compilation & Runtime Test Summary

| Listing | Label | Lines / Max Width | Standalone Compile | Runtime ASan + UBSan Test Coverage | Status |
| :--- | :--- | :---: | :---: | :--- | :---: |
| **5.1** | `lst:m17_primitives` | 159 / 72 | 0 warn / 0 err | `orient_128`/`orient_sign` at $M = 2 \times 10^9$ ($4M^2 = 1.6 \times 10^{19} > \text{INT64\_MAX}$); `polar_less` full triple-wise strict weak ordering verification (irreflexivity, asymmetry, transitivity, equivalence transitivity) across 18 vectors including $120^\circ$ cycle, duplicate `(0,0)`, collinear rays, and $M = 2\times 10^9$; `closest_point_on_segment` / `dist_sq_point_segment` (interior, clamped endpoints, $A = B$ guard); `barycentric_weights` (mini-example, degenerate `nullopt`, $M = 2\times 10^9$); 3D `dot`/`cross`. | **PASS** |
| **5.2** | `lst:m17_rasterizer` | 101 / 78 | 0 warn / 0 err | Y-up and Y-down 2-triangle square partitions (exact 16 disjoint pixels, zero diagonal double-draw or crack); degenerate (`area2 == 0`), back-facing (`area2 < 0`), out-of-viewport, and zero/negative viewport guards; **100 random triangles** (50 Y-up + 50 Y-down, partial/full viewport clipping) verified pixel-for-pixel against brute-force `orient + bias`. | **PASS** |
| **5.3** | `lst:m17_intersections` | 216 / 81 | 0 warn / 0 err | `in_segment_bbox` vs. collinear-guarded `on_segment`; `segments_intersect` & `segment_intersection_point` (proper crossing, T-touch, single-endpoint collinear touch, positive-length collinear overlap -> `nullopt`, disjoint, zero-length point segments, $M = 2\times 10^9$); `ray_triangle_intersect` (WE 3 hit, `cull_backface` front/back sign, `t = 0` vs `t_min = 1e-6`, parallel ray, `NaN` in every parameter); `ray_aabb_intersect` (axis-aligned ray ON slab face with `+0.0` and `-0.0` avoiding `0 * inf = NaN`, subnormal `denorm_min` direction, ray inside/away, inverted box, `NaN` in all parameters). | **PASS** |
| **5.4** | `lst:m17_clipping` | 100 / 71 | 0 warn / 0 err | `n = 0, 1, 2` guards; killer graze `f = (0, -1, -1)` -> `{}` (zero `[V, V, V]`); killer split `f = (0, -1, +1)` and `f = (0, +1, -1)` -> 3 distinct vertices with zero duplicate `V0`; edge graze `f = (0, 0, -1)` -> `{}`; `NaN` plane evaluation -> `{}`; WE 4 `clip_near_plane` exact 4-vertex match; `clip_convex_polygons` ($A \cap B$) overlapping squares (exact area) and touching-edge empty return. | **PASS** |
| **5.5** | `lst:m17_polygons_sat` | 210 / 80 | 0 warn / 0 err | `polygon_area2_128` (`n < 3`, bowtie `0`, multi-turn simple spiral in $[-10^9, 10^9]^2$ verified to exceed `INT64_MAX` mid-loop without UB); `pick_interior_points` (unit square, `4x4`, right triangle CCW/CW, collinear `0`, $[-10^9, 10^9]^2$ exact `__int128`); `point_in_polygon_winding` (`n = 0, 1, 2`, concave U-shape/spike, CCW `+1` vs CW `-1`, explicit boundary, all 3 vertex-graze cases); `point_in_convex_polygon` (`n < 3`, exact `[B3]` counterexample `[(0,0),(4,0),(4,4),(0,4),(0,2)]` + `(0,6)` -> `false`, plus **5,000 randomized queries** across 50 strict hulls vs. Dan Sunday); `convex_polygons_intersect_sat` (closed vs. strict interior on edge/corner contacts, rotated AABB-overlapping separated polygons, $M = 2\times 10^9$, plus **100 randomized convex hull pairs** vs. exact vertex-containment + segment-intersection brute force). | **PASS** |
| **5.6** | `lst:m17_hull_calipers` | 100 / 80 | 0 warn / 0 err | `convex_hull` (`n = 0, 1, 2`, duplicates, collinear strict vs. `keep_collinear`, lower-only `[(0,1),(1,0),(2,1)]`, WE 5 7-point hull); `convex_hull_diameter_sq` ($H = 0, 1, 2$, both sheared parallelograms, $M = 2\times 10^9$ exact `__int128` $8M^2 = 3.2\times 10^{19}$, plus **200 randomized point clouds** across small/medium/$10^9$ scales vs. $O(N^2)$ brute force). | **PASS** |
| **5.7** | `lst:m17_sweep_line` | 123 / 78 | 0 warn / 0 err | `sweep_and_prune_aabb` (`NaN` in all 4 bounds and inverted X/Y boxes safely discarded before sorting, 50-box vertical stack with $K = 0$, plus **50 randomized box sets** vs. $O(N^2)$ brute force); `closest_pair_dist_sq` (`n = 0, 1` -> `nullopt`, `n = 2`, duplicates -> `0`, $M = 2\times 10^9$ exact `isqrt_ceil` in `__int128`, vertical-line stress, plus **200 randomized point clouds** vs. $O(N^2)$ brute force). | **PASS** |

---

## 3. Parity Contract Notes for Stage 3B (`prose-writer`)

Each listing in `.agents/scratch/m17/stage3/sec5_code.tex` opens with a `% PARITY SPEC:` header documenting exact function names, parameter order (notably `(a, b, p)` consistently across `orient`, `in_segment_bbox`, `on_segment`, and `closest_point_on_segment`), preconditions (e.g., strictly convex CCW hull for `point_in_convex_polygon` and `convex_hull_diameter_sq`), and return types (`std::optional`, `WindingResult`, `__int128`) so Sections 1--4 maintain 100% Prose-to-Code Parity.
