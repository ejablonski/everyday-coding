# Learning Materials V2 Upgrades Plan (Compendium UX, Computational Geometry, Triage Overhaul & Catch2 Katas)

> **Purpose:** Master checkpoint tracker and agent handoff plan for the second wave of learning-materials upgrades in this repository. Execute phases strictly in order:
> 1. **Phase 1:** Unified Compendium UX Upgrades (`complete_study_guide.tex` & `00.problem_solving_guide.tex`)
> 2. **Phase 2:** New Module `17. Computational Geometry` (Algorithmic + Game Engine / Custom Rasterizer Focus, authored from day 1 under the Zero-Assumed-Math Mentoring Standard)
> 3. **Phase 3:** Ultra-Picky "Zero-Assumed-Math" Mentoring & Comprehension Audit (All Modules `00`--`17`)
> 4. **Phase 4:** Actionable Problem-Triage Overhaul (`00.problem_solving_guide.tex`) — replace the dead-end 5-bucket overview with a step-by-step routing funnel to every module
> 5. **Interlude (External Plan — Strictly Before Katas):** 5-Persona Editorial Review & "Human-to-Human" Expansion — see `.agents/plans/learning_materials_editorial_review.md`
> 6. **Phase 5:** Catch2 v3 Blank-Skeleton Katas (`Katas/` Directory) — *strictly last (only after the Editorial Review plan above is complete)*
>
> **Governing Standards:**
> - Always read `.agents/skills/learning-materials/SKILL.md` before modifying any file in `learning_materials/` (especially the **Zero-Assumed-Math Mentoring Standard** and **Pass 5 Comprehension Audit**).
> - Always read `.agents/skills/test-cases/SKILL.md` before writing Catch2 v3 test suites in Phase 5.
> - Historical V1 overhaul (Phases 0--7, Modules `00`--`16`) is archived as complete in `.agents/plans/learning_materials_overhaul.md`.

---

## Agent Handoff Protocol

Before starting any checkpoint from this plan:

1. **Confirm git branch:** Ensure you are working on the active feature branch off `master` (never commit unfinished work directly to `master`). Check the **Progress Matrix** at the bottom of this file for the next unchecked item.
2. **Keep existing 18 standalone modules self-contained:** Never break standalone compilation of individual `learning_materials/XX.<topic>.tex` files when enhancing `complete_study_guide.tex`.
3. **Mandatory Verification Gate before checking `[x]`:**
   - **LaTeX / C++23 / Hygiene Gate (Phases 1, 2 & 4):** Run `python3 learning_materials/verify_learning_materials.py --strict-dir` with `--cpp --pdf` on edited modules and `--book` on `complete_study_guide.tex`. Confirm **0 errors, 0 warnings, and 0 unresolved `??` references**.
   - **Visual Inspection Gate (Pass 4 of `SKILL.md`):** Render newly added/edited pages (Roadmap DAG, clickable `00A` links, Index pages, all Module 17 diagrams/cards, and all Phase 4 triage flowcharts/tables) to an external scratch directory via `pdftoppm`, inspect the PNGs directly for collisions/bleeds/layout harmony, and delete temporary PNGs immediately.
   - **Math Audit Gate (Phases 2 & 3):** Independently verify every formula, worked trace, edge case, diagram annotation, and exercise solution in Python (zero shortcuts, following Phase 6 rigor from `learning_materials_overhaul.md`).
   - **Mentoring & Comprehension Gate (Pass 5 of `SKILL.md`, Phases 2, 3 & 4):** Audit every single subsection through the lens of a capable programmer who does not remember ~90% of formal math. Teach real terminology cleanly (never drop alien words like *bijection*, *Stirling numbers*, *monoid*, *coprime*, or `iff` without defining them in plain English + concrete tiny example first), show intermediate algebra steps, eliminate drive-by 2-sentence subsections, and include a thorough, breakable **Before You Start: Basics & Stuff to Know** (`prereqbox`, as long as the topic genuinely needs) right after `What You'll Learn`.
   - **Kata Quality Gate (Phase 5):** Verify that (a) blank stubs compile cleanly under C++23 with `-Wall -Wextra` and `clang-tidy` (0 warnings), (b) default repo `ctest` remains 100% green while blank katas are unselected, and (c) every kata's Catch2 suite passes 100% when temporarily verified against a reference solution in scratch/local before restoring clean blank stubs.
   - **Version History:** Append a single concise `YYYY-MM-DD` row to every edited `XX.<topic>.tex` file.
4. **Update this plan:** Check off completed `[x]` boxes, record completion dates in the **Progress Matrix**, and commit cleanly in logical per-phase or per-batch commits.

---

## Phase 1: Unified Compendium UX Upgrades (`complete_study_guide.tex` & `00.problem_solving_guide.tex`)

Make `learning_materials/complete_study_guide.pdf` feel like an interactive digital handbook while keeping print output identical and clean.

- [x] **1.1 Clickable `Answer: p. XX` Links on Screen (Print-Identical):**
  - [x] In `learning_materials/complete_study_guide.tex`, change `\pageref*{\lmmodprefix:sol:#3}` inside `tryitbox` to `{\hypersetup{linkcolor=codegray}\hyperref[\lmmodprefix:sol:#3]{Answer: p.~\pageref*{\lmmodprefix:sol:#3}}}` so printed pages still show muted gray `Answer: p. 518` while digital PDF viewers jump straight to the solution on click (and return via `Alt+Left` / viewer Back).
  - [x] Verify all 232+ exercise cards link to the exact solution item across all modules (0 unresolved `??` references, 0 duplicate `hyperref` destinations).

- [x] **1.2 Clickable Module Jumps from Decision Guide (`00A`) to Chapters:**
  - [x] In `learning_materials/00.problem_solving_guide.tex`, define a standalone-safe helper `\providecommand{\modlink}[2]{#2}` (renders plain text `#2` in standalone builds with zero warnings).
  - [x] In `learning_materials/complete_study_guide.tex`, add `\lmoriglabel{mod:#1}` right after `\phantomsection` inside `\includemodule`, and define `\DeclareRobustCommand{\modlink}[2]{\texorpdfstring{\hyperref[mod:#1]{#2}}{#2}}` before importing modules.
  - [x] Wrap module references (`Module~01` .. `Module~16`, plus `00. C++ Reference`) inside `00.problem_solving_guide.tex`'s **Module Registry**, **Unified Problem Signal Index** subsection headers/cross-refs, **Master Complexity Table**, and **Triage Practice Solutions** with `\modlink{mXX}{...}`.
  - [x] Confirm both standalone `00.problem_solving_guide.pdf` and unified `complete_study_guide.pdf` compile with 0 errors/warnings and clicking any row in `00A` jumps straight to that module's opener page in the compendium.

- [x] **1.3 1-Page Visual Study Roadmap (TikZ Prerequisite DAG):**
  - [x] Add a clean, full-page TikZ dependency roadmap inside `learning_materials/complete_study_guide.tex` placed right after the Cover Page and before the Master Table of Contents (with its own PDF bookmark `Visual Study Roadmap`).
  - [x] Group modules cleanly into 3 horizontal tracks + always-open references using the canonical palette (`primaryblue`, `accentteal`, `codegreen`, `codebg`, `codeframe`) with vertical left-spine track tabs and zero crossing arrows.
  - [x] Keep node labels crisp and make each module box clickable via `\modlink{mXX}{...}` in the PDF!

- [x] **1.4 Back-of-Book Alphabetical Concept Index (`imakeidx`):**
  - [x] Check `kpsewhich imakeidx.sty` and `which makeindex` in the environment.
  - [x] Update `AUX_EXTS` in `learning_materials/verify_learning_materials.py` to clean `.idx`, `.ilg`, `.ind` auxiliary files cleanly, and ensure `build_pdf_and_render` runs `makeindex` and checks for unresolved references / duplicate destinations.
  - [x] Add `\usepackage{imakeidx}` + `\makeindex[title=Alphabetical Concept Index, columns=2, columnsep=20pt]` in `complete_study_guide.tex` and `\printindex` at the end of the book.
  - [x] Populate 111 high-value index entries cleanly across all 18 modules using standalone-safe `\providecommand{\idxterm}[1]{}` (no-op in standalone, `\index{#1}` in `complete_study_guide.tex`) so all standalone modules remain 100% unaffected.

- [x] **1.5 Phase 1 Verification & Visual Pass:**
  - [x] Run `python3 learning_materials/verify_learning_materials.py --all --book --strict-dir --pdf` (19/19 PASS, 0 errors, 0 warnings, 0 unresolved `??`).
  - [x] Visually inspect rendered PNGs of the Cover, Study Roadmap (iterated to v3), Master TOC, `00A` Signal Index & Module Registry, `Answer: p. XX` cards, and both Alphabetical Concept Index pages (`qpdf` confirmed all link annotations active).
  - [x] Append Version History entries to edited modules and update Progress Matrix below.

---

## Phase 2: New Module `17. Computational Geometry` (`learning_materials/17.computational_geometry.tex`)

Author a canonical print-first monograph following `.agents/skills/learning-materials/SKILL.md` in full, designed to pay off directly in **both** classic algorithmic problem solving and **custom game engines / software rasterizers**.

### Scope & Required Structure (All 10 Sections + Practice Sheet + Solutions + Version History)

- [x] **2.1 Onboarding (`prereqbox`) & Foundations / Vector Algebra (Sections 1--2):**
  - [x] **Before You Start: Basics & Stuff to Know (`prereqbox`, breakable, as long as needed):** Ground-up refresher on 2D/3D Cartesian coordinates, points vs. vectors, Pythagorean length, sine/cosine geometric intuition, signed area / right-hand rule intuition, and floating-point precision basics so zero prior linear algebra is assumed.
  - [x] **1.1 2D/3D Vectors, Dot Product & 2D Cross (Wedge) Product:** Plain-English geometry of $\vec{a} \cdot \vec{b}$ (projection, acute/right/obtuse test) and $\vec{a} \times \vec{b} = a_x b_y - a_y b_x$ (signed parallelogram area, left/right turn sign).
  - [x] **1.2 Orientation Predicate & Numerical Robustness:** Why exact integer predicates (`int64_t` / `__int128` cross products) eliminate floating-point cracks; when floating-point $\varepsilon$ comparisons are unavoidable and why `std::abs(a - b) <= eps` breaks transitivity.
  - [x] **2.1 Triangle Edge Functions, Backface Culling & Barycentric Coordinates:** Pineda half-space triangle rasterization using 3 signed cross products; backface culling sign; normalizing sub-triangle signed areas to get $(\alpha, \beta, \gamma)$ for depth ($z$-buffer), UV, color, and normal interpolation.
  - [x] **2.2 Top-Left Fill Rule & Shared-Edge Tie-Breaking:** Why naive $\ge 0$ double-draws shared edges (breaking alpha blending) and strict $> 0$ leaves hairline seam cracks; exact top-left edge bias in fixed-point/integer subpixel rasterization.
  - [x] **2.3 Segment Intersection & Ray--Triangle Intersection:** Bounding-box overlap + straddling orientation test (all collinear/endpoint edge cases); parametric ray--plane intersection and Möller--Trumbore ray--triangle intersection for picking/raycasting.
  - [x] **2.4 Half-Plane & Convex Polygon Clipping (Sutherland--Hodgman):** Clipping a triangle against $z = z_{\text{near}}$ (preventing perspective divide-by-zero / inverted projection) and screen/frustum edges, turning a straddling triangle into 1 or 2 output triangles.
  - [x] **2.5 Polygon Area (Shoelace Formula) & Point-in-Polygon:** Signed Shoelace formula ($2A = \sum (x_i y_{i+1} - y_i x_{i+1})$), Winding Number vs. Ray Casting (and why vertex/horizontal-edge hits break naive ray casting), plus $O(\log N)$ point-in-convex-polygon fan binary search.
  - [x] **2.6 Convex Hull (Andrew's Monotone Chain) & SAT Collision Intuition:** $O(N \log N)$ lexicographic sort + lower/upper hull stack, strict vs. non-strict collinear boundary pops ($\le 0$ vs. $< 0$), and Separating Axis Theorem (SAT) projection intuition for 2D convex colliders.
  - [x] **2.7 Sweep Line & Broad-Phase Spatial Queries:** Event-driven sweep line ($O(N \log N)$), Sweep-and-Prune AABB interval overlap for broad-phase physics collision detection, and conceptual bridge to BVH / Quadtrees (connecting Modules 15 & 16).

- [x] **2.2 Native TikZ Diagrams (5 Visually Verified Figures, Canonical Palette, Zero `sloped` Transforms):**
  - [x] `fig:geo_barycentric`: Triangle $(A, B, C)$ with interior point $P$, three colored sub-triangles showing $\alpha = \text{Area}(PBC)/\text{Area}(ABC)$, edge-function sign test, and CCW orientation.
  - [x] `fig:geo_topleft_rule`: Two adjacent triangles sharing a diagonal edge on a pixel grid, contrasting double-draw ($\ge 0$), hairline crack ($> 0$), and exact Top-Left Fill Rule ownership.
  - [x] `fig:geo_clipping`: Sutherland--Hodgman clipping of a triangle crossing the near plane $z = z_{\text{near}}$, showing discarded outside vertex, 2 interpolated clip vertices, and resulting convex quad split into 2 triangles.
  - [x] `fig:geo_convex_hull`: Andrew's Monotone Chain step-by-step lower hull showing a clockwise right-turn pop cascade (`lmpruned` dashed edge) and final closed hull.
  - [x] `fig:geo_sweep_line`: Sweep-and-Prune 2D AABBs projected onto the X-axis with vertical sweep line $x = t$, active interval set, and candidate overlap pair.

- [x] **2.3 Worked Examples (5--6 Python-Verified Traces) & Standalone C++23 Implementations:**
  - [x] Worked numerical traces: Barycentric coordinates + depth interpolation on a concrete screen-space triangle; Top-Left Rule pixel ownership on a shared edge; Segment intersection (proper crossing vs. collinear overlap); Sutherland--Hodgman clip against $z \ge 1$; Shoelace area + Andrew's Monotone Chain hull on 7 points; Sweep-and-Prune AABB overlap trace.
  - [x] Standalone C++23 listings (0 warnings under `g++ -std=c++23 -Wall -Wextra`):
    1. `Vec2`/`Vec3`, exact `int64_t` `orient`, and `barycentric` (returning `std::optional` for degenerate zero-area triangles).
    2. `is_top_left_edge` + integer edge-function rasterizer pixel test.
    3. `segments_intersect` (handling all collinear/endpoint edge cases) and `ray_triangle_intersect` (Möller--Trumbore returning `std::optional<Hit>`).
    4. `clip_polygon_halfplane` (Sutherland--Hodgman returning clipped vertex list).
    5. `convex_hull` (Andrew's Monotone Chain handling $N \le 2$ and all-collinear inputs) and `sweep_and_prune_aabb` ($O(N \log N + K)$).

- [x] **2.4 Pen-and-Paper Suite (14 Drills Across All 6 Modes) & Merciless Math Audit:**
  - [x] 8 compact inline `tryitbox` drills + 6 mixed cold-start Practice Sheet drills spanning `Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, and `Derive`, plus complete Solutions with 1-line `\trapnote{...}` diagnostics.
  - [x] Run full Phase 6 adversarial math audit via Python script in scratch dir: independently recompute every cross product, barycentric weight, Shoelace sum, clip intersection coordinate, hull vertex sequence, sweep-line overlap set, and every exercise answer; test degenerate triangles, collinear point sets, $N = 0, 1, 2$, parallel rays, and `int64_t` overflow limits.

- [x] **2.5 Full Library Integration & Verification:**
  - [x] Sync Module `17. Computational Geometry` into:
    - `learning_materials/00.problem_solving_guide.tex` (Unified Signal Index subsection, Module Registry row, Master Complexity Table rows, Glossary symbols, and clickable `\modlink{m17}{...}`).
    - `learning_materials/complete_study_guide.tex` (add `\includemodule{m17}{...}`, activate node `17` in the Study Roadmap DAG, and index key geometry terms).
    - `.agents/skills/learning-materials/SKILL.md` (add `17.computational_geometry.tex` to the Module Registry list).
  - [x] Run `python3 learning_materials/verify_learning_materials.py learning_materials/17.computational_geometry.tex --strict-dir --cpp --pdf --render-diagrams <scratch>`, visually inspect all 5 diagrams + key boxes, then rebuild `00.problem_solving_guide.pdf` and `--book` (`complete_study_guide.pdf`).

---

## Phase 3: Ultra-Picky "Zero-Assumed-Math" Mentoring & Comprehension Audit (All Modules `00`--`17`)

> **Why This Phase Exists (Non-Negotiable):** V1's Phase 6 verified that every equation is mathematically *true*, and V2's Phase 1 polished navigation—but several sections still hit a programmer who forgot ~90% of formal math like a brick wall (e.g., Module `01` dropping **Catalan numbers** with "polygon triangulations / iff / bijection" before listing the 5 tiny parentheses strings by hand, and compressing **Stirling & Bell numbers** into 2 dense sentences + a naked recurrence with zero concrete example).

Execute an **ultra-picky, high-capability mentoring rewrite & comprehension audit** across every single monograph in small, unhurried batches (2--3 modules per session; use the highest-capability model / deep reasoning and optionally pair with a naive-reader subagent review).

### Mandatory 6-Point Mentoring Audit Rubric (Apply to EVERY Module & Subsection)

1. **Add "Before You Start: Basics & Stuff to Know" (`prereqbox`, Breakable, As Long As Needed):** Right after `\tableofcontents` (so it fills the opener page in `complete_study_guide.pdf` and breaks cleanly across pages whenever a module needs deeper onboarding), build a thorough, zero-rushing refresher of every math concept, notation symbol, and prior-module dependency the chapter uses. Never cap it artificially to a few lines—give it whatever space is genuinely needed.
2. **Define Every Alien Term Clearly in Plain English (Teach the Real Vocabulary):** Keep real mathematical terms (*Catalan numbers*, *Stirling numbers*, *bijection*, *singleton*, *partition*, *coprime*, *congruent*, *monoid*, *idempotent*, *collinear*, *convex*, `iff` $\to$ "if and only if", etc.), but never drop them unexplained. Define each term clearly on first use in that subsection so the reader actually acquires the vocabulary without friction.
3. **Concrete Tiny Hand-List Before General Formulas:** Before introducing any named sequence, theorem, or recurrence, list every case on $n = 2$ or $n = 3$ with everyday objects (`Alice, Bob, Carol`, `()()()`, 3 coins, 3 pixels) so the general pattern feels obvious before symbols appear.
4. **Show Intermediate Algebra Steps ("No Magic `=`"):** Whenever a formula jumps from form A to form B (e.g., $\binom{2n}{n} - \binom{2n}{n-1} = \frac{1}{n+1}\binom{2n}{n}$, Gauss pairing, geometric series ratio, Floyd's $O(N)$ heapify sum, Two-BIT prefix identity, or Möller--Trumbore determinants), write out the 2--3 intermediate high-school algebra steps explicitly AND sanity-check on a tiny number ($n = 3$).
5. **Expand Every "Drive-By" Subsection:** Expand any bare 2-sentence definition + recurrence dump into a complete whiteboard walkthrough: (a) plain-English explanation on $n = 3$, (b) why it matters in programming, (c) step-by-step buildup of the formula/recurrence, and (d) common pitfalls.
6. **Verify Continuity & Self-Containment:** After rewriting, re-run Python math verification on every newly added numerical example, run `verify_learning_materials.py --cpp --pdf --strict-dir`, visually inspect any newly touched cards/diagrams, and append a `YYYY-MM-DD` Version History row.

### Execution Batches (Unhurried, 2--3 Modules per Pass)

- [x] **3.1 Batch M1 — Highest Math-Density Modules (`01`, `02`, `03`):**
  - [x] `01.combinatorics_permutations.tex`: Add thorough `prereqbox` (factorials, $\sum$/$\prod$ as `for`-loops, distinct vs. identical items, basic fraction cancellation) + mentoring overhaul of **Catalan Numbers** (start by hand-listing all $C_1, C_2, C_3$ parentheses strings + open/close counter failure before Reflection Principle; show exact algebra from $\binom{2n}{n}-\binom{2n}{n-1}$ to $\frac{1}{n+1}\binom{2n}{n}$; define "bijection" and "if and only if" clearly), **Stirling & Bell Numbers** (full `Alice, Bob, Carol` + `Dave` whiteboard trace for $S(3,2)=3$, $S(4,2)=7$, $B_3=5$, plain-English explanation of "unlabeled groups" & "singleton", code analogy), plus audit **Derangements**, **Factoradic**, **Stars & Bars**, **PIE**, and **Binomial Theorem** for any unexplained terms or algebra leaps.
  - [x] `02.modular_arithmetic.tex`: Audit congruence notation ($\equiv$), negative modulo intuition, **Extended Euclidean Algorithm** backward substitution trace, **Fermat's Little Theorem** vs. **Euler's Theorem**, and **CRT** (concrete clock-alignment walkthrough before general equations).
  - [x] `03.number_theory.tex`: Audit **$\tau(n)$ / $\sigma(n)$** divisor formulas (show why multiplying `(exponent + 1)` counts all combinations on $12 = 2^2 \cdot 3^1$), **Euclidean Algorithm** proof intuition, **Euler's Totient $\phi(n)$** product formula (concrete $n = 12$ cross-out before $\prod (1 - 1/p)$), and Sieve complexity intuition.

- [x] **3.2 Batch M2 — Series, Recursion & Dynamic Programming (`04`, `05`, `06`):**
  - [x] `04.sequences_and_series.tex`: Audit sigma notation ($\sum$) warm-up from a `for`-loop analogy, Gauss pairing, sum of squares/cubes (explicitly note what needs memorizing vs. deriving), geometric shift-and-subtract algebra, 2D Prefix inclusion-exclusion visual intuition, and telescoping cancellation.
  - [x] `05.recursion_and_backtracking.tex`: Audit recursion tree branching math ($2^N$ vs. $N!$), duplicate-pruning condition (`nums[i] == nums[i-1] && !used[i-1]`) whiteboard trace, and remaining-elements bound arithmetic.
  - [x] `06.dynamic_programming.tex`: Audit state-transition notation, why 0/1 Knapsack loops backward vs. Coin Change forward, LCS/Edit Distance recurrence table reasoning, Interval DP loop-by-length indexing, and Bitmask DP notation.

- [x] **3.3 Batch M3 — Graphs, Binary Search & Strings (`07`, `08`, `09`):**
  - [x] `07.graph_algorithms.tex`: Audit Handshaking Lemma ($\sum \deg(v) = 2|E|$), Dijkstra greedy proof intuition, Bellman-Ford $V-1$ bound, DSU inverse Ackermann $\alpha(V)$ plain-English intuition, and bipartite odd-cycle reasoning.
  - [x] `08.binary_search.tex`: Audit logarithm intuition ($\log_2 N$ as "how many halvings to reach 1"), half-open $[L, R)$ termination proof, `mid = L + (R - L) / 2` overflow intuition, and continuous bisection error bound ($1/2^{100}$).
  - [x] `09.string_algorithms.tex`: Audit polynomial rolling hash modular arithmetic (base $B$, prefix shift $B^{r-l}$), KMP border fallback (`j = pi[j - 1]`), Z-box $[L, R]$ mirror intuition, and Manacher's mirror formula (`2*C - i`).

- [x] **3.4 Batch M4 — Greedy, Monotonic & Bitmasks (`10`, `11`, `12`):**
  - [x] `10.greedy_algorithms.tex`: Audit Exchange Argument & Stays-Ahead proof templates (concrete visual swap before abstract inequalities), Huffman tree cost identity, and circular gas-station prefix-minimum intuition.
  - [x] `11.monotonic_stacks_and_queues.tex`: Audit amortized $O(N)$ potential/token argument ("every item is pushed once and popped at most once"), duplicate tie-breaking strict vs. non-strict asymmetry (`<` vs. `<=`), and contribution span multiplication (`left * right`).
  - [x] `12.bit_manipulation_and_bitmasks.tex`: Audit Two's Complement negative-MSB arithmetic (concrete 4-bit examples for $-x = \sim x + 1$), why $x \mathbin{\&} (-x)$ isolates LSB, why $x \mathbin{\&} (x-1)$ clears LSB, why all-submasks sums to $3^N$ via the 3-choice binomial intuition, and step-by-step bit trace of Gosper's Hack.

- [x] **3.5 Batch M5 — Two Pointers, Heaps & Trees (`13`, `14`, `15`):**
  - [x] `13.two_pointers_and_sliding_window.tex`: Audit Floyd's Tortoise & Hare cycle-entry algebra ($2(\mu + x) = \mu + x + k\lambda \implies \mu = k\lambda - x$ step by step with concrete tiny loop!) and $\text{atMost}(K) - \text{atMost}(K-1)$ telescoping intuition.
  - [x] `14.heaps_and_priority_queues.tex`: Audit $0$-based index arithmetic ($2i+1, 2i+2, (i-1)/2$) and Floyd's $O(N)$ heapify geometric-series work sum (concrete 15-node tree count before $\sum h/2^h \le 2$).
  - [x] `15.trees_and_bsts.tex`: Audit $|E| = |V| - 1$ intuition, Euler Tour $[\text{tin}, \text{tout}]$ containment equivalence, Two-BFS diameter proof, and Binary Lifting `up[v][k] = up[up[v][k-1]][k-1]` (powers-of-2 binary decomposition of jump distance $d$).

- [x] **3.6 Batch M6 — Range Trees, Geometry & Meta Guides (`16`, `17`, `00A`, `00B`) + Full Compendium Rebuild:**
  - [x] `16.fenwick_and_segment_trees.tex`: Audit "Invertible Group vs. Associative Monoid" (disarm abstract algebra names completely using `+` vs. `min` examples!), Fenwick `lowbit(i)` responsibility intervals, Two-BIT algebraic derivation (step-by-step expansion of $\sum (i \cdot d_i)$!), and Lazy Propagation `apply`/`push`/`pull` tag composition.
  - [x] `17.computational_geometry.tex`: Final Pass 5 comprehension sweep to ensure vector algebra, cross product determinants, barycentric weights, and Möller--Trumbore stay 100% approachable for a zero-assumed-math reader.
  - [x] `00.problem_solving_guide.tex` & `00.cpp_reference.tex`: Ensure Glossary definitions, complexity notation explanations, and strict weak ordering / UB explanations require zero prior formal math.
  - [x] Rebuild all standalone PDFs + `complete_study_guide.pdf` via `verify_learning_materials.py --all --book --strict-dir --cpp --pdf` (0 errors, 0 warnings).

---

## Phase 4: Actionable Problem-Triage Overhaul (`learning_materials/00.problem_solving_guide.tex`)

> **Why This Phase Exists (Real-World Usability Failure):** User testing on a fresh puzzle (AoC 2026 Day 4) exposed that Section 1 and Figure 1 (`Problem Objective Triage Framework`) fail at their one job — helping a reader go from an unfamiliar problem statement to the right module:
> - **Dead-end academic buckets:** Figure 1 stops at five abstract labels (*Optimization, Enumeration, Decision, Counting, Querying*). There is no module called "Optimization", and telling a reader *"this is Optimization"* gives zero guidance on what to check next.
> - **No module numbers or clickable links:** Figure 1 lists cryptic technique names without module numbers (`\modlink{mXX}{...}`) and omits half the library completely (Modules `02`, `03`, `09`, `13`, `14`, `15`, `16`, and `17` do not appear in Figure 1 at all!).
> - **No follow-up branching questions:** Picking a bucket gives no next diagnostic question to separate competing modules (e.g., Greedy vs. DP vs. Binary Search on Answer vs. Shortest Path vs. Sliding Window vs. Modular/Periodic checks).
> - **Backwards Step 3 lookup:** The Unified Problem Signal Index splits tables by module number (`01`..`17`), forcing a reader who does not yet know the module to linearly scan 17 separate tables.
> - **Missing input-shape entry point & false-friend checks:** Real problems first reveal their *data shape* (strings, numbers/remainders, arrays/intervals, grids/graphs, trees, streams, 2D/3D geometry) and often wear disguises (e.g., `?` wildcards + 6 colors looking like Combinatorics `01` when it is actually modular residue-class periodicity `02`/`09`).

Overhaul the entire triage experience in `learning_materials/00.problem_solving_guide.tex` so a reader facing any cold problem can walk a deterministic, step-by-step funnel from raw problem statement straight to clickable module numbers — with zero dead ends and 100% coverage of Modules `01`--`17`.

### Execution Checkpoints

- [x] **4.1 Replace Dead-End Figure 1 & Section 1 with a Step-by-Step Routing Funnel (All 17 Modules Covered):**
  - [x] Retire the passive 5-column `fig:triage_tree` diagram and replace Section 1 with a concrete, repeatable **4-Step Cold-Start Triage Procedure** where every terminal leaf names and links (`\modlink{mXX}{Mod.~XX}`) to exact module(s) and **every single module `01`--`17` is reachable**:
    1. **Step 1 — Start With What You Are Given (Input-Shape Router Diagram / Matrix):** Route immediately from the concrete data structure or domain in the prompt (*Strings / Patterns / Wildcards*, *Numbers / Primes / Remainders / Cycles*, *Arrays / Subarrays / Intervals*, *Grids / Networks / Dependencies*, *Trees / Hierarchies*, *Streams / Top-$K$ / Medians*, *2D/3D Points / Polygons / Rays*) to a short list of 2--4 clickable candidate modules.
    2. **Step 2 — Follow-Up Yes/No Decision Trees (Kill Dead-End Labels):** For each major goal (*Find Min / Max*, *Is It Possible / Find Smallest Valid $k$*, *Count Ways vs. List All*, *Answer Many Queries / Maintain Updates*), provide explicit branching **next questions** in plain English (e.g., *"Can you write a monotonic `can_do(x)` yes/no check?"* $\to$ `\modlink{m08}{Mod.~08}`; *"Does a local choice always stay ahead?"* $\to$ `\modlink{m10}{Mod.~10}`; *"Do choices overlap into repeated subproblems?"* $\to$ `\modlink{m06}{Mod.~06}`; *"Are you testing candidate periods/divisors or grouping indices mod $k$?"* $\to$ `\modlink{m02}{Mod.~02}` / `\modlink{m03}{Mod.~03}` / `\modlink{m09}{Mod.~09}`). No branch may ever stop at a bare label like "Optimization".
    3. **Step 3 — Filter by Input Size $N$ (Constraint Sieve):** Tighten Section 2 so it explicitly shows how $N$ *eliminates* candidates from Steps 1--2 (with concrete elimination examples, e.g., $N = 10^5$ knocking out $O(N^2)$ DP and Backtracking while keeping Greedy / BS / Monotonic Stack / Sliding Window / Segment Tree).
    4. **Step 4 — Break Ties Between Look-Alikes ("False Friends & Disguise Breakers"):** Add a dedicated disambiguation table contrasting high-frequency traps:
       - *Wildcards / colors asking for min period vs. counting assignments* (`02`/`09` vs. `01`),
       - *Greedy vs. DP vs. Binary Search on Answer* (`10` vs. `06` vs. `08`),
       - *Counting ways vs. Listing all configs* (`01`/`06` vs. `05`),
       - *Sliding Window vs. Prefix Sum + HashMap vs. Monotonic Deque* (`13` vs. `04` vs. `11`),
       - *Unweighted BFS vs. Dijkstra vs. Bellman-Ford vs. Grid DP* (`07` vs. `06`),
       - *Static Prefix/Euler Tour vs. Dynamic Fenwick/Segment Tree* (`04`/`15` vs. `16`),
       - *Exact KMP periodicity vs. Modular residue-class check when wildcards break borders* (`09` vs. `02`).

- [x] **4.2 Make the Signal Index Cold-Start Friendly (Symptom-First Lookup):**
  - [x] Add a compact **Quick Symptom-to-Module Matrix** (organized by problem domain/phrasing with an explicit clickable `\modlink{mXX}{Mod.~XX}` column on every row) OR reorganize Section 3 by **problem domain / symptom cluster** so a reader never has to guess which module table to open first.
  - [x] Audit all 17 modules' signal rows to add missing everyday/AoC phrasing (e.g., *"repeating pattern / shortest period / wrap-around buckets / wildcards `?`"* $\to$ `02` / `09`; *"smallest $k$ that works"* $\to$ `02` / `08`; *"cycles / repeated state transitions"* $\to$ `02` / `13`).

- [x] **4.3 Worked Cold-Start Triage Walkthroughs & Refreshed Pen-and-Paper Drills:**
  - [x] Add 2--3 step-by-step **Worked Triage Walkthroughs** tracing a raw, disguised problem statement through Steps 1 $\to$ 2 $\to$ 3 $\to$ 4 straight to the exact module(s) — explicitly including a "false-friend" walkthrough (such as a wildcard repeating-pattern puzzle that initially looks like Combinatorics `01` but routes cleanly to Modular Arithmetic `02` via residue classes).
  - [x] Refresh the **Triage Practice** exercises and solutions so every drill practices the exact 4-step routing procedure (removing ad-hoc hybrid labels like *"Querying / Structure"* from solutions) and sync Overview, Glossary, and `complete_study_guide.tex` index terms.

- [x] **4.4 Verification, Visual Inspection & Compendium Rebuild (Phase 4):**
  - [x] Run `python3 learning_materials/verify_learning_materials.py learning_materials/00.problem_solving_guide.tex --strict-dir --pdf --render-diagrams <scratch>` and `--book` on `complete_study_guide.tex` (0 errors, 0 warnings, 0 unresolved `??`, 0 duplicate destinations).
  - [x] Visually inspect every newly rendered page of `00.problem_solving_guide.pdf` (flowchart diagrams, decision trees, False-Friend table, symptom lookup, and worked walkthroughs) to verify zero overlaps, zero margin bleeds, clean typography, and working clickable `\modlink` annotations in `complete_study_guide.pdf`.
  - [x] Append a `YYYY-MM-DD` Version History entry to `00.problem_solving_guide.tex` and update the Progress Matrix below.

---

## Phase 5: Catch2 v3 Blank-Skeleton Katas (`Katas/` Directory)

> **Prerequisite Gate:** Do **not** start Phase 5 until `.agents/plans/learning_materials_editorial_review.md` (5-Persona Editorial Review & "Human-to-Human" Expansion) is complete, so all kata contracts and Tier 1/2 tests align with the finalized monographs.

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

- [ ] **5.1 Batch 5A — Infrastructure + Pilot Katas (`08` & `13`):**
  - [ ] Create `Katas/CMakeLists.txt`, `Katas/README.md`, and wire `add_subdirectory(./Katas)` into root `CMakeLists.txt`.
  - [ ] Create `Katas/08_binary_search/` (`lower_bound_idx`, `upper_bound_idx`, `first_true`, `search_rotated`, `integer_sqrt`) + 3-tier Catch2 suite.
  - [ ] Create `Katas/13_two_pointers_sliding_window/` (`two_sum_sorted`, `max_water_container`, `dedup_at_most_k`, `min_subarray_len`, `count_exact_k_distinct`) + 3-tier Catch2 suite.
  - [ ] Validate pilot end-to-end (CMake configure, `clang-tidy`, plain `ctest` green, reference pass on `[mod08]`/`[mod13]`, revert to clean blank stubs).

- [ ] **5.2 Batch 5B — Math & Number Theory Katas (`01`--`04`):**
  - [ ] `Katas/01_combinatorics/`: `ModComb` (precomputed `nCr`/`nPr`), `derangements`, `catalan_mod`, `kth_permutation`.
  - [ ] `Katas/02_modular_arithmetic/`: `safe_mod`, `mod_pow`, `ext_gcd`, `mod_inverse`, `solve_crt`.
  - [ ] `Katas/03_number_theory/`: `is_prime`, `get_divisors`, `prime_factorize`, `sieve_primes`, `SpfFactorizer`, `segmented_sieve`, `totient_sieve`.
  - [ ] `Katas/04_sequences_and_series/`: `PrefixSum1D`, `PrefixSum2D`, `DifferenceArray`.

- [ ] **5.3 Batch 5C — Recursion, DP, Graphs & Strings Katas (`05`, `06`, `07`, `09`):**
  - [ ] `Katas/05_recursion_backtracking/`: `subsets_unique`, `permutations_unique`, `generate_parentheses`, `solve_n_queens_count`.
  - [ ] `Katas/06_dynamic_programming/`: `coin_change_min`, `coin_change_ways`, `knapsack_01`, `edit_distance`, `lis_length`, `tsp_bitmask`.
  - [ ] `Katas/07_graph_algorithms/`: `bfs_shortest_paths`, `dijkstra`, `bellman_ford`, `kahn_topo_sort`, `is_bipartite`, `DSU` + `kruskal_mst`.
  - [ ] `Katas/09_string_algorithms/`: `DoubleRollingHash`, `compute_pi` + `kmp_search`, `z_function`, `manacher_longest_palindrome`, `Trie`.

- [ ] **5.4 Batch 5D — Greedy, Monotonic, Bits & Heaps Katas (`10`, `11`, `12`, `14`):**
  - [ ] `Katas/10_greedy/`: `max_non_overlapping_intervals`, `min_meeting_rooms`, `fractional_knapsack`, `min_rope_merge_cost`, `min_jumps`.
  - [ ] `Katas/11_monotonic_stacks_queues/`: `next_greater_elements`, `largest_rectangle_histogram`, `sum_subarray_mins`, `sliding_window_max`, `remove_k_digits`.
  - [ ] `Katas/12_bit_manipulation/`: `lowest_set_bit`, `single_two_numbers`, `PrefixXor`, `enumerate_submasks`, `gosper_k_subsets`.
  - [ ] `Katas/14_heaps_priority_queues/`: `BinaryMinHeap` (with `O(N)` Floyd heapify), `top_k_largest`, `merge_k_sorted`, `MedianStream`, `sliding_window_median`.

- [ ] **5.5 Batch 5E — Trees, Fenwick/Segment Trees & Computational Geometry Katas (`15`, `16`, `17`):**
  - [ ] `Katas/15_trees_bsts/`: `EulerTour` (ancestor + subtree sum), `tree_diameter`, `BinaryLiftingLCA`, `is_valid_bst`, `bst_delete`.
  - [ ] `Katas/16_fenwick_segment_trees/`: `FenwickTree` (linear build, point add, range sum, `lower_bound` binary lifting), `TwoBitRangeSum`, `IterSegTree` (non-commutative monoid + max subarray node), `LazySegTree` (range add + range assign with `std::optional`).
  - [ ] `Katas/17_computational_geometry/`: `orient`, `barycentric`, `is_top_left_edge`, `segments_intersect`, `ray_triangle_intersect`, `clip_polygon_halfplane`, `polygon_area2`, `convex_hull`, `sweep_and_prune_aabb`.

---

## Progress Matrix (Live Agent Tracker)

Update a cell to `DONE (YYYY-MM-DD)` only after passing the **Mandatory Verification Gate** above.

| Workstream / Deliverable | Implementation | Math / Reference Verification | Visual / Build Pass | Status |
|---|---|---|---|---|
| **Ph 1.1:** Clickable `Answer: p. XX` (`complete_study_guide.tex`) | `DONE (2026-11-29)` | N/A | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 1.2:** Clickable `00A` $\to$ Module links (`\modlink`) | `DONE (2026-11-29)` | N/A | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 1.3:** 1-Page Visual Study Roadmap (TikZ DAG) | `DONE (2026-11-29)` | N/A | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 1.4:** Back-of-Book Alphabetical Index (`imakeidx`) | `DONE (2026-11-29)` | N/A | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 2.1--2.4:** `17.computational_geometry.tex` (Full Monograph + 5 TikZ Diagrams + 14 Drills) | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 2.5:** Sync Module 17 into `00A`, `complete_study_guide.tex`, `SKILL.md` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 3.1:** Mentoring Pass M1 (`01`, `02`, `03` --- Catalan/Stirling/CRT/Totient) | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 3.2:** Mentoring Pass M2 (`04`, `05`, `06` --- Series/Backtracking/DP) | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 3.3:** Mentoring Pass M3 (`07`, `08`, `09` --- Graphs/BS/Strings) | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 3.4:** Mentoring Pass M4 (`10`, `11`, `12` --- Greedy/Mono/Bits) | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 3.5:** Mentoring Pass M5 (`13`, `14`, `15` --- 2-Ptr/Heaps/Trees) | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` | `DONE (2026-11-29)` |
| **Ph 3.6:** Mentoring Pass M6 (`16`, `17`, `00A`, `00B` + Full Compendium Rebuild) | `DONE (2026-12-01)` | `DONE (2026-12-01)` | `DONE (2026-12-01)` | `DONE (2026-12-01)` |
| **Ph 4.1:** Replace Figure 1 / Section 1 with 4-Step Actionable Triage Funnel (All 17 Modules) | `DONE (2026-12-07)` | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **Ph 4.2:** Cold-Start Symptom-First Signal Index + Missing Everyday Signals | `DONE (2026-12-07)` | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **Ph 4.3:** Worked Triage Walkthroughs + Refreshed Drills & Glossary/Book Sync | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **Ph 4.4:** `00A` + `complete_study_guide.pdf` Verification & Visual Pass | `DONE (2026-12-07)` | N/A | `DONE (2026-12-07)` | `DONE (2026-12-07)` |
| **Ph 5.1:** `Katas/` CMake + Pilot (`08`, `13`) | `[ ]` | `[ ]` (Oracle Stress Pass) | `[ ]` (`clang-tidy` + `ctest`) | `[ ]` |
| **Ph 5.2:** Katas Batch 5B (`01`--`04`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 5.3:** Katas Batch 5C (`05`, `06`, `07`, `09`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 5.4:** Katas Batch 5D (`10`, `11`, `12`, `14`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
| **Ph 5.5:** Katas Batch 5E (`15`, `16`, `17`) | `[ ]` | `[ ]` | `[ ]` | `[ ]` |
