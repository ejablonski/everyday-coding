# Module 17 (`m17`) Signals Extracted from `learning_materials/00.problem_solving_guide.tex`

## 1. Input-Shape Router (`fig:input_router`)
- **Row 8 (2D/3D Points, Polygons, Hitboxes / Geometry):** `\modlink{m17}{Mod.~17}` — `Orient/Raster/Clip/Hull/SAP` (L353)

## 2. Goal B & Goal D Ladders (`fig:goal_opt_feas`, `fig:goal_count_query`)
- **Goal B (B4):** `\modlink{m17}{Mod.~17}` (Orientation, Segment / M\"oller--Trumbore, Winding / Fan BS, SAT / Sweep-and-Prune) (L436)
- **Goal D (D1 static):** `2D PIP/hulls -> \modlink{m17}{Mod.~17}` (L499)

## 3. Symptom-First Problem Signal Index (Section `2D/3D Geometry, Rasterization, Hulls, and Collision`, L821–836)
- `"left/right turn"`, `"collinear"`, `"CCW / CW"` | Exact signed cross-product turn test without floats. | **Orientation Predicate** | `\modlink{m17}{Mod.~17}`
- `"fill triangle pixels"`, `"blend UV / depth"`, `"seams"` | Pineda edge functions, barycentrics, $0/{-}1$ tie-break. | **Barycentrics + Top-Left Rule** | `\modlink{m17}{Mod.~17}`
- `"do segments cross?"`, `"3D ray hits triangle"` | Straddling orientation (+ bbox) or $3\times 3$ ray solve. | **Segment / M\"oller--Trumbore** | `\modlink{m17}{Mod.~17}`
- `"clip behind camera ($z \le 0$)"`, `"cut by half-plane"` | Slice convex polygon edges before perspective divide. | **Sutherland--Hodgman Clip** | `\modlink{m17}{Mod.~17}`
- `"polygon area"`, `"point inside fence / convex hull"` | Exact $2A$ Shoelace; Winding Number or $O(\log N)$ BS. | **Shoelace / Winding / Fan BS** | `\modlink{m17}{Mod.~17}`
- `"tightest fence"`, `"2D convex / hitbox overlap"` | Lexicographic stack hull; SAT shadows; X-sweep AABBs. | **Monotone Chain / SAT / SAP** | `\modlink{m17}{Mod.~17}`

## 4. Module Registry, Complexity Reference, Glossary & Triage Practice
- **Module Registry (L869):** `17. Computational Geometry` — 2D/3D vectors, exact orientation, Pineda barycentrics, Top-Left fill rule, M\"oller--Trumbore, clipping, Shoelace, hulls, SAT, SAP.
- **Complexity Reference (L935–938):**
  - `Orientation / Segment / Ray` | $O(1)$ | $O(1)$ | Exact turns, 2D segment crossing, or M\"oller--Trumbore hit.
  - `Pineda Raster / Clipping` | $O(B_w B_h)$ / $O(V)$ | $O(1)$ / $O(V)$ | Barycentric + Top-Left fill or Sutherland--Hodgman plane clip.
  - `Shoelace / Winding / Convex PIP` | $O(N)$ / $O(\log N)$ | $O(1)$ | Exact polygon area ($2A$), general or convex point inclusion.
  - `Monotone Chain Hull / SAP` | $O(N \log N + K)$ | $O(N)$ | Tight 2D convex hull or broad-phase AABB overlap pairs.
- **Glossary (L963, L976):** Orientation / Barycentrics / Top-Left Rule / Convex Hull / SAP; $\vec{a}\cdot\vec{b}, \vec{a}\times\vec{b}, \operatorname{orient}(A,B,C), (\alpha,\beta,\gamma), 2A$.
- **Triage Practice P12 (L1065–1066):** Pairwise hitbox overlap $\to$ **Sweep-and-Prune (SAP)** on sorted $x$-intervals ($O(N \log N + K)$ where $K$ is output pairs).
