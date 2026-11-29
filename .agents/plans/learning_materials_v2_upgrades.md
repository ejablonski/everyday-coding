# Learning Materials V2 Upgrades Plan (Compendium UX, Computational Geometry & Catch2 Katas)

> **Purpose:** Master checkpoint tracker and agent handoff plan for the second wave of learning-materials upgrades in this repository. Execute phases strictly in order:
> 1. **Phase 1:** Unified Compendium UX Upgrades (`complete_study_guide.tex` & `00.problem_solving_guide.tex`)
> 2. **Phase 2:** New Module `17. Computational Geometry` (Algorithmic + Game Engine / Custom Rasterizer Focus)
> 3. **Phase 3:** Catch2 v3 Blank-Skeleton Katas (`Katas/` Directory)
>
> **Governing Standards:**
> - Always read `.agents/skills/learning-materials/SKILL.md` before modifying any file in `learning_materials/`.
> - Always read `.agents/skills/test-cases/SKILL.md` before writing Catch2 v3 test suites in Phase 3.
> - Historical V1 overhaul (Phases 0--7, Modules `00`--`16`) is archived as complete in `.agents/plans/learning_materials_overhaul.md`.

---

## Agent Handoff Protocol

Before starting any checkpoint from this plan:

1. **Confirm git branch:** Ensure you are working on the active feature branch off `master` (never commit unfinished work directly to `master`). Check the **Progress Matrix** at the bottom of this file for the next unchecked item.
2. **Keep existing 18 standalone modules self-contained:** Never break standalone compilation of individual `learning_materials/XX.<topic>.tex` files when enhancing `complete_study_guide.tex`.
3. **Mandatory Verification Gate before checking `[x]`:**
   - **LaTeX / C++23 / Hygiene Gate (Phases 1 & 2):** Run `python3 learning_materials/verify_learning_materials.py --strict-dir` with `--cpp --pdf` on edited modules and `--book` on `complete_study_guide.tex`. Confirm **0 errors, 0 warnings, and 0 unresolved `??` references**.
   - **Visual Inspection Gate (Pass 4 of `SKILL.md`):** Render newly added/edited pages (Roadmap DAG, clickable `00A` links, Index pages, and all Module 17 diagrams/cards) to an external scratch directory via `pdftoppm`, inspect the PNGs directly for collisions/bleeds/layout harmony, and delete temporary PNGs immediately.
   - **Math Audit Gate (Phase 2):** Independently verify every formula, worked trace, edge case, diagram annotation, and exercise solution in Python (zero shortcuts, following Phase 6 rigor from `learning_materials_overhaul.md`).
   - **Kata Quality Gate (Phase 3):** Verify that (a) blank stubs compile cleanly under C++23 with `-Wall -Wextra` and `clang-tidy` (0 warnings), (b) default repo `ctest` remains 100% green while blank katas are unselected, and (c) every kata's Catch2 suite passes 100% when temporarily verified against a reference solution in scratch/local before restoring clean blank stubs.
   - **Version History:** Append a single concise `YYYY-MM-DD` row to every edited `XX.<topic>.tex` file.
4. **Update this plan:** Check off completed `[x]` boxes, record completion dates in the **Progress Matrix**, and commit cleanly in logical per-phase or per-batch commits.

---

## Phase 1: Unified Compendium UX Upgrades (`complete_study_guide.tex` & `00.problem_solving_guide.tex`)

Make `learning_materials/complete_study_guide.pdf` feel like an interactive digital handbook while keeping print output identical and clean.

- [ ] **1.1 Clickable `Answer: p. XX` Links on Screen (Print-Identical):**
  - [ ] In `learning_materials/complete_study_guide.tex`, change `\pageref*{\lmmodprefix:sol:#3}` inside `tryitbox` to `{\hypersetup{linkcolor=codegray}\pageref{\lmmodprefix:sol:#3}}` so printed pages still show muted gray `Answer: p. 518` while digital PDF viewers jump straight to the solution on click (and return via `Alt+Left` / viewer Back).
  - [ ] Verify all 232+ exercise cards link to the exact solution item across all modules (0 unresolved `??` references, 0 duplicate `hyperref` destinations).

- [ ] **1.2 Clickable Module Jumps from Decision Guide (`00A`) to Chapters:**
  - [ ] In `learning_materials/00.problem_solving_guide.tex`, define a standalone-safe helper `\providecommand{\modlink}[2]{#2}` (renders plain text `#2` in standalone builds with zero warnings).
  - [ ] In `learning_materials/complete_study_guide.tex`, add `\label{mod:#1}` right after `\phantomsection` inside `\includemodule`, and define `\newcommand{\modlink}[2]{\hyperref[mod:#1]{#2}}` before importing modules.
  - [ ] Wrap module references (`Module~01` .. `Module~16`, plus `00. C++ Reference`) inside `00.problem_solving_guide.tex`'s **Module Registry**, **Unified Problem Signal Index** subsection headers/cross-refs, and **Triage Practice Solutions** with `\modlink{mXX}{...}`.
  - [ ] Confirm both standalone `00.problem_solving_guide.pdf` and unified `complete_study_guide.pdf` compile with 0 errors/warnings and clicking any row in `00A` jumps straight to that module's opener page in the compendium.

- [ ] **1.3 1-Page Visual Study Roadmap (TikZ Prerequisite DAG):**
  - [ ] Add a clean, full-page TikZ dependency roadmap inside `learning_materials/complete_study_guide.tex` placed right after the Cover Page and before the Master Table of Contents (with its own PDF bookmark `Study Roadmap`).
  - [ ] Group modules cleanly into 3 horizontal or vertical tracks using the canonical palette (`primaryblue`, `accentteal`, `codegreen`, `codebg`, `codeframe`):
    - **Track 1 — Foundations:** `00A Decision Guide`, `00B C++23 Ref`, `01 Combinatorics`, `02 Modular Arithmetic`, `03 Number Theory`, `04 Sequences & Series`.
    - **Track 2 — Core Algorithmic Patterns:** `05 Recursion & Backtracking` $\to$ `06 Dynamic Programming`; `07 Graph Algorithms`; `08 Binary Search` $\to$ `10 Greedy` & `13 Two Pointers/Window`; `09 String Algorithms`; `11 Monotonic Stacks/Queues`.
    - **Track 3 — Advanced Structures & Geometry:** `12 Bitmasks` + `04 Prefix Sums` + `15 Trees & BSTs` $\to$ `16 Fenwick & Segment Trees`; `14 Heaps & Priority Queues`; `17 Computational Geometry` *(mark as planned/coming in Phase 1, then activate clickable node in Phase 2)*.
  - [ ] Keep node labels crisp and make each module box clickable via `\hyperref[mod:mXX]{...}` in the PDF!

- [ ] **1.4 Back-of-Book Alphabetical Concept Index (`imakeidx`):**
  - [ ] Check `kpsewhich imakeidx.sty` and `which makeindex` in the environment.
  - [ ] Update `AUX_EXTS` in `learning_materials/verify_learning_materials.py` to clean `.idx`, `.ilg`, `.ind` auxiliary files cleanly, and ensure `build_pdf_and_render` runs `makeindex` (or lets `imakeidx` run it cleanly) when building `complete_study_guide.tex`.
  - [ ] Add `\usepackage[columns=2, intoc]{imakeidx}` + `\makeindex[title=Alphabetical Concept Index, intoc]` in `complete_study_guide.tex` and `\printindex` at the end of the book.
  - [ ] Populate ~60--80 high-value index entries cleanly (e.g., *Strict Weak Ordering*, *Euler Tour*, *Gosper's Hack*, *Floyd's Cycle*, *KMP*, *Manacher*, *Two-BIT*, *Lazy Propagation*, *Exchange Argument*, *Catalan Reflection*, *CRT*, *Binary Lifting*, *Sieve of Eratosthenes*, *Dijkstra*, *DSU*, *Monotonic Deque*, *Top-Left Fill Rule*, etc.) using a standalone-safe `\providecommand{\idxterm}[1]{}` (no-op in standalone, `\index{#1}` in `complete_study_guide.tex`) so standalone modules remain 100% unaffected.

- [ ] **1.5 Phase 1 Verification & Visual Pass:**
  - [ ] Run `python3 learning_materials/verify_learning_materials.py learning_materials/00.problem_solving_guide.tex --strict-dir --pdf` and `--book --strict-dir`.
  - [ ] Visually inspect rendered PNGs of the Cover, Study Roadmap, `00A` Module Registry, sample `Answer: p. XX` cards, and the Alphabetical Index pages.
  - [ ] Append Version History entry to `00.problem_solving_guide.tex` and update Progress Matrix below.

---

## Phase 2: New Module `17. Computational Geometry` (`learning_materials/17.computational_geometry.tex`)

Author a canonical print-first monograph following `.agents/skills/learning-materials/SKILL.md` in full, designed to pay off directly in **both** classic algorithmic problem solving and **custom game engines / software rasterizers**.

### Scope & Required Structure (All 10 Sections + Practice Sheet + Solutions + Version History)

- [ ] **2.1 Foundations & Vector Algebra (Sections 1--2):**
  - [ ] **1.1 2D/3D Vectors, Dot Product & 2D Cross (Wedge) Product:** Plain-English geometry of $\vec{a} \cdot \vec{b}$ (projection, acute/right/obtuse test) and $\vec{a} \times \vec{b} = a_x b_y - a_y b_x$ (signed parallelogram area, left/right turn sign).
  - [ ] **1.2 Orientation Predicate & Numerical Robustness:** Why exact integer predicates (`int64_t` / `__int128` cross products) eliminate floating-point cracks; when floating-point $\varepsilon$ comparisons are unavoidable and why `std::abs(a - b) <= eps` breaks transitivity.
  - [ ] **2.1 Triangle Edge Functions, Backface Culling & Barycentric Coordinates:** Pineda half-space triangle rasterization using 3 signed cross products; backface culling sign; normalizing sub-triangle signed areas to get $(\alpha, \beta, \gamma)$ for depth ($z$-buffer), UV, color, and normal interpolation.
  - [ ] **2.2 Top-Left Fill Rule & Shared-Edge Tie-Breaking:** Why naive $\ge 0$ double-draws shared edges (breaking alpha blending) and strict $> 0$ leaves hairline seam cracks; exact top-left edge bias in fixed-point/integer subpixel rasterization.
  - [ ] **2.3 Segment Intersection & Ray--Triangle Intersection:** Bounding-box overlap + straddling orientation test (all collinear/endpoint edge cases); parametric ray--plane intersection and Möller--Trumbore ray--triangle intersection for picking/raycasting.
  - [ ] **2.4 Half-Plane & Convex Polygon Clipping (Sutherland--Hodgman):** Clipping a triangle against $z = z_{\text{near}}$ (preventing perspective divide-by-zero / inverted projection) and screen/frustum edges, turning a straddling triangle into 1 or 2 output triangles.
  - [ ] **2.5 Polygon Area (Shoelace Formula) & Point-in-Polygon:** Signed Shoelace formula ($2A = \sum (x_i y_{i+1} - y_i x_{i+1})$), Winding Number vs. Ray Casting (and why vertex/horizontal-edge hits break naive ray casting), plus $O(\log N)$ point-in-convex-polygon fan binary search.
  - [ ] **2.6 Convex Hull (Andrew's Monotone Chain) & SAT Collision Intuition:** $O(N \log N)$ lexicographic sort + lower/upper hull stack, strict vs. non-strict collinear boundary pops ($\le 0$ vs. $< 0$), and Separating Axis Theorem (SAT) projection intuition for 2D convex colliders.
  - [ ] **2.7 Sweep Line & Broad-Phase Spatial Queries:** Event-driven sweep line ($O(N \log N)$), Sweep-and-Prune AABB interval overlap for broad-phase physics collision detection, and conceptual bridge to BVH / Quadtrees (connecting Modules 15 & 16).

- [ ] **2.2 Native TikZ Diagrams (5 Visually Verified Figures, Canonical Palette, Zero `sloped` Transforms):**
  - [ ] `fig:geo_barycentric`: Triangle $(A, B, C)$ with interior point $P$, three colored sub-triangles showing $\alpha = \text{Area}(PBC)/\text{Area}(ABC)$, edge-function sign test, and CCW orientation.
  - [ ] `fig:geo_topleft_rule`: Two adjacent triangles sharing a diagonal edge on a pixel grid, contrasting double-draw ($\ge 0$), hairline crack ($> 0$), and exact Top-Left Fill Rule ownership.
  - [ ] `fig:geo_clipping`: Sutherland--Hodgman clipping of a triangle crossing the near plane $z = z_{\text{near}}$, showing discarded outside vertex, 2 interpolated clip vertices, and resulting convex quad split into 2 triangles.
  - [ ] `fig:geo_convex_hull`: Andrew's Monotone Chain step-by-step lower hull showing a clockwise right-turn pop cascade (`lmpruned` dashed edge) and final closed hull.
  - [ ] `fig:geo_sweep_line`: Sweep-and-Prune 2D AABBs projected onto the X-axis with vertical sweep line $x = t$, active interval set, and candidate overlap pair.

- [ ] **2.3 Worked Examples (5--6 Python-Verified Traces) & Standalone C++23 Implementations:**
  - [ ] Worked numerical traces: Barycentric coordinates + depth interpolation on a concrete screen-space triangle; Top-Left Rule pixel ownership on a shared edge; Segment intersection (proper crossing vs. collinear overlap); Sutherland--Hodgman clip against $z \ge 1$; Shoelace area + Andrew's Monotone Chain hull on 7 points; Sweep-and-Prune AABB overlap trace.
  - [ ] Standalone C++23 listings (0 warnings under `g++ -std=c++23 -Wall -Wextra`):
    1. `Vec2`/`Vec3`, exact `int64_t` `orient`, and `barycentric` (returning `std::optional` for degenerate zero-area triangles).
    2. `is_top_left_edge` + integer edge-function rasterizer pixel test.
    3. `segments_intersect` (handling all collinear/endpoint edge cases) and `ray_triangle_intersect` (Möller--Trumbore returning `std::optional<Hit>`).
    4. `clip_polygon_halfplane` (Sutherland--Hodgman returning clipped vertex list).
    5. `convex_hull` (Andrew's Monotone Chain handling $N \le 2$ and all-collinear inputs) and `sweep_and_prune_aabb` ($O(N \log N + K)$).

- [ ] **2.4 Pen-and-Paper Suite (14 Drills Across All 6 Modes) & Merciless Math Audit:**
  - [ ] 8 compact inline `tryitbox` drills + 6 mixed cold-start Practice Sheet drills spanning `Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, and `Derive`, plus complete Solutions with 1-line `\trapnote{...}` diagnostics.
  - [ ] Run full Phase 6 adversarial math audit via Python script in scratch dir: independently recompute every cross product, barycentric weight, Shoelace sum, clip intersection coordinate, hull vertex sequence, sweep-line overlap set, and every exercise answer; test degenerate triangles, collinear point sets, $N = 0, 1, 2$, parallel rays, and `int64_t` overflow limits.

- [ ] **2.5 Full Library Integration & Verification:**
  - [ ] Sync Module `17. Computational Geometry` into:
    - `learning_materials/00.problem_solving_guide.tex` (Unified Signal Index subsection, Module Registry row, Master Complexity Table rows, Glossary symbols, and clickable `\modlink{m17}{...}`).
    - `learning_materials/complete_study_guide.tex` (add `\includemodule{m17}{...}`, activate node `17` in the Study Roadmap DAG, and index key geometry terms).
    - `.agents/skills/learning-materials/SKILL.md` (add `17.computational_geometry.tex` to the Module Registry list).
  - [ ] Run `python3 learning_materials/verify_learning_materials.py learning_materials/17.computational_geometry.tex --strict-dir --cpp --pdf --render-diagrams <scratch>`, visually inspect all 5 diagrams + key boxes, then rebuild `00.problem_solving_guide.pdf` and `--book` (`complete_study_guide.pdf`).

---

## Phase 3: Catch2 v3 Blank-Skeleton Katas (`Katas/` Directory)

Build an active-recall coding drill suite paired 1-to-1 with the learning materials, wired cleanly into the existing CMake + Catch2 v3 + `clang-tidy` build.

### Architectural Rules (Must Hold Across Every Kata)

1. **Zero interference with existing `ctest`:**
   - Tag every kata test case with `[.][kata][modXX]` (Catch2's hidden dot tag `[.]`) so running plain `ctest` or `LeetCode` / `ProjectEuler` tests stays 100% green while kata stubs are still blank!
   - Provide clean targeted runs: `./build/Katas/katas_tests "[mod08]"` (runs only Module 08 katas) or `./build/Katas/katas_tests "[kata]"` (runs all katas).
2. **Zero compiler or `clang-tidy` warnings on blank stubs:**
   - Mark unused parameters in blank stubs with `[[maybe_unused]]` and return a safe default value (or empty container / `std::nullopt`) so the entire `Katas/` target compiles cleanly out of the box under `-std=c++23 -Wall -Wextra` + `clang-tidy`.
3. **Zero solution spoilers in headers:**
   - Each `Katas/<XX>_<topic>/<XX>_<topic>_kata.hpp` contains **only** namespace `KataXX`, clear contract docstrings (inputs, outputs, preconditions, target time/space complexity), and empty function/class stubs.
4. **3-Tier Brutal Catch2 v3 Test Suite (`<XX>_<topic>_kata_tests.cpp`):**
   - **Tier 1 (Book Sanity):** Replicates exact mini-examples and worked examples from Module `XX`.
   - **Tier 2 (Trap & Edge-Case Killers):** Directly tests every `watchoutbox` and `\trapnote` from Module `XX` (`empty`, `$N = 1$`, duplicates, negatives, `INT64_MIN`/`INT64_MAX`, zero-weight items, degenerate geometry, lazy assign `0`, etc.).
   - **Tier 3 (Differential Stress Tests):** Uses deterministic seeded `std::mt19937_64{42}` to run 300--500 random instances against a simple brute-force reference oracle written inside the test `.cpp` file (without revealing optimal algorithm structure in the header).
5. **Spaced-Repetition Reset Workflow:**
   - Document in `Katas/README.md` how to reset any module cold for spaced repetition: `git checkout -- Katas/<XX>_<topic>/<XX>_<topic>_kata.hpp`.
6. **Mandatory Reference Validation Before Committing Each Kata:**
   - For every kata batch, temporarily plug in a reference implementation locally, run `./build/Katas/katas_tests "[modXX]"` to prove all 3 tiers (including randomized stress tests) pass 100% with zero bugs in the test suite itself, then restore the clean blank stub `.hpp` and verify clean compilation!

### Execution Batches (1--3 Modules per Session)

- [ ] **3.1 Batch 3A — Infrastructure + Pilot Katas (`08` & `13`):**
  - [ ] Create `Katas/CMakeLists.txt`, `Katas/README.md`, and wire `add_subdirectory(./Katas)` into root `CMakeLists.txt`.
  - [ ] Create `Katas/08_binary_search/` (`lower_bound_idx`, `upper_bound_idx`, `first_true`, `search_rotated`, `integer_sqrt`) + 3-tier Catch2 suite.
  - [ ] Create `Katas/13_two_pointers_sliding_window/` (`two_sum_sorted`, `max_water_container`, `dedup_at_most_k`, `min_subarray_len`, `count_exact_k_distinct`) + 3-tier Catch2 suite.
  - [ ] Validate pilot end-to-end (CMake configure, `clang-tidy`, plain `ctest` green, reference pass on `[mod08]`/`[mod13]`, revert to clean blank stubs).

- [ ] **3.2 Batch 3B — Math & Number Theory Katas (`01`--`04`):**
  - [ ] `Katas/01_combinatorics/`: `ModComb` (precomputed `nCr`/`nPr`), `derangements`, `catalan_mod`, `kth_permutation`.
  - [ ] `Katas/02_modular_arithmetic/`: `safe_mod`, `mod_pow`, `ext_gcd`, `mod_inverse`, `solve_crt`.
  - [ ] `Katas/03_number_theory/`: `is_prime`, `get_divisors`, `prime_factorize`, `sieve_primes`, `SpfFactorizer`, `segmented_sieve`, `totient_sieve`.
  - [ ] `Katas/04_sequences_and_series/`: `PrefixSum1D`, `PrefixSum2D`, `DifferenceArray`.

- [ ] **3.3 Batch 3C — Recursion, DP, Graphs & Strings Katas (`05`, `06`, `07`, `09`):**
  - [ ] `Katas/05_recursion_backtracking/`: `subsets_unique`, `permutations_unique`, `generate_parentheses`, `solve_n_queens_count`.
  - [ ] `Katas/06_dynamic_programming/`: `coin_change_min`, `coin_change_ways`, `knapsack_01`, `edit_distance`, `lis_length`, `tsp_bitmask`.
  - [ ] `Katas/07_graph_algorithms/`: `bfs_shortest_paths`, `dijkstra`, `bellman_ford`, `kahn_topo_sort`, `is_bipartite`, `DSU` + `kruskal_mst`.
  - [ ] `Katas/09_string_algorithms/`: `DoubleRollingHash`, `compute_pi` + `kmp_search`, `z_function`, `manacher_longest_palindrome`, `Trie`.

- [ ] **3.4 Batch 3D — Greedy, Monotonic, Bits & Heaps Katas (`10`, `11`, `12`, `14`):**
  - [ ] `Katas/10_greedy/`: `max_non_overlapping_intervals`, `min_meeting_rooms`, `fractional_knapsack`, `min_rope_merge_cost`, `min_jumps`.
  - [ ] `Katas/11_monotonic_stacks_queues/`: `next_greater_elements`, `largest_rectangle_histogram`, `sum_subarray_mins`, `sliding_window_max`, `remove_k_digits`.
  - [ ] `Katas/12_bit_manipulation/`: `lowest_set_bit`, `single_two_numbers`, `PrefixXor`, `enumerate_submasks`, `gosper_k_subsets`.
  - [ ] `Katas/14_heaps_priority_queues/`: `BinaryMinHeap` (with `O(N)` Floyd heapify), `top_k_largest`, `merge_k_sorted`, `MedianStream`, `sliding_window_median`.

- [ ] **3.5 Batch 3E — Trees, Fenwick/Segment Trees & Computational Geometry Katas (`15`, `16`, `17`):**
  - [ ] `Katas/15_trees_bsts/`: `EulerTour` (ancestor + subtree sum), `tree_diameter`, `BinaryLiftingLCA`, `is_valid_bst`, `bst_delete`.
  - [ ] `Katas/16_fenwick_segment_trees/`: `FenwickTree` (linear build, point add, range sum, `lower_bound` binary lifting), `TwoBitRangeSum`, `IterSegTree` (non-commutative monoid + max subarray node), `LazySegTree` (range add + range assign with `std::optional`).
  - [ ] `Katas/17_computational_geometry/`: `orient`, `barycentric`, `is_top_left_edge`, `segments_intersect`, `ray_triangle_intersect`, `clip_polygon_halfplane`, `polygon_area2`, `convex_hull`, `sweep_and_prune_aabb`.

---

## Progress Matrix (Live Agent Tracker)

Update a cell to `DONE (YYYY-MM-DD)` only after passing the **Mandatory Verification Gate** above.

| Workstream / Deliverable | Implementation | Math / Reference Verification | Visual / Build Pass | Status |
|---|---|---|---|---|
| **Ph 1.1:** Clickable `Answer: p. XX` (`complete_study_guide.tex`) | `[ ]` | N/A | `[ ]` | `[ ]` |
| **Ph 1.2:** Clickable `00A` $\to$ Module links (`\modlink`) | `[ ]` | N/A | `[ ]` | `[ ]` |
| **Ph 1.3:** 1-Page Visual Study Roadmap (TikZ DAG) | `[ ]` | N/A | `[ ]` | `[ ]` |
| **Ph 1.4:** Back-of-Book Alphabetical Index (`imakeidx`) | `[ ]` | N/A | `[ ]` | `[ ]` |
| **Ph 2.1--2.4:** `17.computational_geometry.tex` (Full Monograph + 5 TikZ Diagrams + 14 Drills) | `[ ]` | `[ ]` (Python Math Audit) | `[ ]` (C++23 + PDF) | `[ ]` |
| **Ph 2.5:** Sync Module 17 into `00A`, `complete_study_guide.tex`, `SKILL.md` | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 3.1:** `Katas/` CMake + Pilot (`08`, `13`) | `[ ]` | `[ ]` (Oracle Stress Pass) | `[ ]` (`clang-tidy` + `ctest`) | `[ ]` |
| **Ph 3.2:** Katas Batch 3B (`01`--`04`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 3.3:** Katas Batch 3C (`05`, `06`, `07`, `09`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 3.4:** Katas Batch 3D (`10`, `11`, `12`, `14`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 3.5:** Katas Batch 3E (`15`, `16`, `17`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
