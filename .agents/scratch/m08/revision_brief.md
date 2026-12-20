# Consolidated Revision Brief — Module 08 (`learning_materials/08.binary_search.tex`)

- **Deliverable:** E3.2 (`m08`)
- **Baseline:** 28 pages (1 pre-existing `fancyhdr` `headheight` warning; 0 errors)
- **Triage Authority:** Synthesized from all 5 blind Stage-1 reviews (`01_human.md`–`05_visual_skill.md`) + `pre_python_audit.md` under the Editorial Charter & Precedence Matrix.
- **Stage 3A Dispatch:**
  - `C++ Work Needed: YES` (`cpp-engineer` — 9–10 standalone C++23 listings compiled & live unit-tested)
  - `Diagram Work Needed: YES` (`diagram-artist` — 4 fixed/renamed figures + 2 brand-new TikZ diagrams = 6 verified figures)

---

## 1. Clean-Slate Rewrite Scope (Charter Rule 5)

Preserve the canonical LaTeX visual shell (`canonical_preamble.tex` synced), `tcolorbox` hierarchy, top-level structure (**Front Matter + Sections 1–9 + 3 Back-Matter Sections**), and immutable historical **Version History** rows (`L1364–1375`). **Scrap and write fresh from a blank whiteboard** (do NOT patch stiff legacy prose):
- **Front Matter (`overviewbox` & `prereqbox`):** Rewrite `overviewbox` warmly (3–4 inviting sentences, no dry feature list); tighten `prereqbox` math precision (floor/ceiling greatest-integer definition with divisor $> 0$, add brief `\modlink` pointers).
- **Section 1 (`1.1` & `1.2`):** Full clean-slate rewrite with Bentley's 90%-buggy-binary-search hook, visceral halving + $\Omega(\log N)$ decision-tree speed limit, and split Section 1.2 into dedicated subsections for (a) Midpoint Overflow & Negative-Domain Truncation and (b) The Half-Open `[L, R)` Invariant vs.\ Guaranteed-Feasible `[L, R]` vs.\ Last-True (`TTTFFF`) Duality.
- **Section 2 (`2.1` through `2.7` + Unimodal/Ternary Search):** Full clean-slate rewrite of every subsection with vivid curiosity hooks, solver inner monologues, honest failed naive attempts, sticky mental models, local `notationbox` tables where 2+ symbols enter, amber `watchoutbox` counterexamples, and properly aligned inline `tryitbox` drills (zero stacked boxes).
- **Section 3 (Key Algorithmic Patterns):** Scrap the 30-line stub completely and rebuild into 6 dedicated pattern subsections covering all core cold-problem archetypes.
- **Section 4 (Worked Examples):** Scrap filler/duplicate logs and write 6 fresh, non-redundant whiteboard walkthroughs with em-dash titles (zero double `))`) and `\Needspace*{8\baselineskip}` guards.
- **Section 5 (`C++23 Implementations`) Framing & Section 6 (`Problem Pattern Recognition`):** Replace dry 1-sentence listing intros with warm whiteboard-to-code bridges; replace terse flashcard bullets in Section 6 with an engaging "Binary Search Radar" + False-Friends triage.

---

## 2. Numbered Issue Ledger (All Accepted `[BLOCKER]`, `[MAJOR]`, `[EXPANSION]`, and Key `[MINOR]` Items)

### Blockers (`[B1]`–`[B6]`)
- **`[B1]` Unified Interval Conventions & Last-True (`TTTFFF`) Semantics** *(Human B3, Naive B1–B2, Scholar B1/M10, Programmer B3/M1/M3)*:
  - Explicitly distinguish and tabulate the **4 clean patterns**:
    1. *Closed exact lookup `[L, R]` (`while (L <= R)`)* — early return on `==`; `L = mid + 1`, `R = mid - 1` (requires unsigned underflow guard `mid == 0`, or 2-line `lower_bound` wrapper).
    2. *True half-open First-True `[L, R)` (`while (L < R)`)* — `R = N` (or `hi + 1` with headroom) is an **untested sentinel** for "not found"; `mid = std::midpoint(L, R)` rounds down (`< R`); `P(mid) ? R = mid : L = mid + 1`; check `L < R_0` when infeasibility is possible.
    3. *Guaranteed-feasible closed First-True `[L, R]` (`while (L < R)`)* — use **only** when $P(R_0) = \text{true}$ is mathematically guaranteed (Shipping `[max, sum]`, Processing Rate `[1, max]`, Painter's Partition, Peak Element `[0, N-1]`, Rotated Min `[0, N-1]`). `R` is the smallest index already proven feasible. Fix Shipping trace from `[5, 15)` $\to$ `[5, 15]` (or explicit `[5, 16)`) and fix Exercise 6 wording from "half-open style" $\to$ "converging `while (L < R)` on closed `[0, N-1]`".
    4. *Last-True (`TTTFFF`) Maximization* — teach **both** canonical forms: (a) closed `[L, R]` (`while (L < R)`) with **overflow-free upper-biased `std::midpoint(R, L)`** (`= R - (R - L)/2 = \lceil (L+R)/2 \rceil`, rounding toward `R`), updating `P(mid) ? L = mid : R = mid - 1` (requires $P(L_0)=\text{true}$ or post-loop check `if (!P(L)) return std::nullopt`), AND (b) **First-True Duality** (`first_false = first_true(!P)` on `[L_0, R_0 + 1)` with headroom check `R_0 < MAX`, checking `first_false > L_0` before returning `first_false - 1`). Replace Solution 1's overflowing `L + (R - L + 1) / 2` with `std::midpoint(R, L)`. Unify Examples 4.4 / 4.5 and Section 5 onto this canonical `TTTFFF` loop.
- **`[B2]` Section 2.3 (Binary Search on the Answer) Clean-Slate Rebuild & Non-Monotonic False Friends** *(Human B1, Naive M8, Scholar B1/M8, Programmer M2–M3)*:
  - Hook with the unsorted-packages paradox, narrate flipping optimization into a yes/no game, contrast `FFFTTT` (Min-Max) vs.\ `TTTFFF` (Max-Min), justify initial bounds (`L = max`, `R = sum`, and tighter $\max(\max w, \lceil \sum w / D \rceil)$), explain the greedy check + cumulative-prefix monotonicity proof, and include a prominent amber `watchoutbox` on **Non-Monotonic False Friends** (periodic/divisor `T -> F -> T` referencing `\modlink{m02}{Module~02}`/`\modlink{m03}{Module~03}`, parity-dependent feasibility, negative weights breaking partition monotonicity, plus Greedy/DP triage `\modlink{m10}{Module~10}`/`\modlink{m06}{Module~06}`).
- **`[B3]` Section 3 (Key Algorithmic Patterns) Clean-Slate Rebuild** *(Human B2, Naive M8–M9, Programmer M2/M4)*:
  - Rebuild into 6 full whiteboard pattern subsections: (3.1) Unified Predicate & Interval Decision Blueprint, (3.2) Min-Max Partitioning & Processing Rates (`FFFTTT`, including full Processing Rate trace with "at most one batch per hour", $H \ge N, S_i \ge 1$ preconditions, and the integer ceiling `calloutbox` with 1-line algebra split and `a == 0` guard note), (3.3) Max-Min Greedy Placement (`TTTFFF`, sorting precondition + greedy proof), (3.4) Value-Space Counting & $k$-th Order Statistics (with 2-sentence "no phantom gap value" proof + `\modlink{m13}{Module~13}` staircase/two-pointer consumer recap), (3.5) Parametric / Ratio Optimization ($\frac{\sum v_i}{\sum w_i} \ge \lambda \iff \sum(v_i - \lambda w_i) \ge 0$), and (3.6) Exponential / Galloping Search for Unknown Upper Bounds.
- **`[B4]` `split_array_min_max` Non-Negative Precondition & Guard** *(Scholar B3, Programmer B1)*:
  - Explicitly require `nums[i] >= 0` in prose and enforce in code (`if (std::ranges::any_of(nums, [](int x) { return x < 0; })) return std::nullopt;`), proving `left <= right` and greedy partition monotonicity; state "at most `k` contiguous non-empty subarrays" (so `k >= nums.size()` cleanly yields `max(nums)`).
- **`[B5]` Continuous Bisection Precision, Preconditions, ULP Derivation & C++23 Upgrade** *(Scholar B2, Programmer B2, Naive M1–M2)*:
  - Fix false precision claim (separate exact-real width $(R_0 - L_0)/2^k$ and midpoint error $\le (R_0-L_0)/2^{k+1}$ from achievable `double` floor $1\text{ ULP}(x^*)$, noting near $10^9$ that $1\text{ ULP} = 2^{-23} \approx 1.19\times 10^{-7}$ and requiring $k \ge \lceil \log_2((R_0-L_0)/\text{tol}) \rceil$).
  - Add plain-English 3-sentence IEEE 754 ULP derivation ($1.\text{52 fraction bits} \times 2^e \implies 53\text{ bits} \implies 1\text{ ULP} = 2^{e-52}$, checked at $e=0$ and $e=14$).
  - State IVT + sign-bracketing preconditions ($L_0 \le R_0$, continuous $f$, $f(L_0) \le 0 \le f(R_0)$ or sign-compare), branching rule, and why `L = mid`/`R = mid` is safe under fixed iterations.
  - Upgrade C++23 listing to `100` iterations, general `std::predicate<double>` with `std::invoke`, plus a sign-safe root-finding wrapper (`std::optional<double>`) handling both increasing and decreasing functions.
- **`[B6]` Section 7 Complexity Table Clipping & Accuracy Fix** *(Visual B1/E4, Scholar M9)*:
  - Widen `Time` column (`p{4.0cm}`, `Task / Operation` `p{3.6cm}`, `Space` `p{2.0cm}`) so zero formulas clip.
  - Use $O(1) + O(S_{\text{check}})$ space for check-parameterized rows; list Continuous Bisection time as $O(C \log((R_0 - L_0)/\epsilon))$ (noting $O(C)$ for fixed iteration cap); add missing rows (*Flattened 2D Matrix Search*, *Rotated Array with Duplicates*, *Exponential / Galloping Search*, *Unimodal / Ternary Search*).

### Majors (`[M1]`–`[M13]`)
- **`[M1]` Section 1 Clean-Slate Rewrite + $\Omega(\log N)$ Lower Bound + Negative Midpoint Hazards** *(Human M1–M2/E5, Naive M4/Minor5, Scholar M1–M3/E2, Programmer M6)*:
  - Bentley 1946–1962 hook; fix $N=8$ vs.\ $N=100$ inconsistency (separate halvings to $1$ = $\lfloor\log_2 N\rfloor$ from worst-case BS probes to $0$ = $\lfloor\log_2 N\rfloor + 1 = \lceil\log_2(N+1)\rceil$); 1-paragraph Information-Theoretic $\Omega(\log N)$ decision-tree lower bound ($2^h \ge N + 1$).
  - Explicit $\lfloor \cdot \rfloor$ midpoint proof; show negative-range `(L+R)/2` hang on `[-5, -4]` and `L + (R-L)/2` signed overflow on `[-1.5e9, 1.5e9]`, proving why `std::midpoint(L, R)` eliminates both; 4-line partial correctness induction restricted to valid domain `[0, N)`.
- **`[M2]` Section 2.1 (Classic Value Search) Clean-Slate Rewrite** *(Human M3, Naive M9, Scholar M4/Minor4)*:
  - Allow non-decreasing arrays (returning any match); narrate hit (`T=23`), miss (`L > R`), and duplicate stumble leading into Section 2.2.
- **`[M3]` Section 2.2 (Lower & Upper Bound) Clean-Slate Rewrite** *(Human M4, Visual M2, Scholar M3)*:
  - Narrate the "we hit `4` at index 3—why keep searching?" fencepost shift; unpack trace in plain English; show absent-target insertion slots (`X=5, 9`); fix `[0, N)` domain quantifiers; relocate Ex 3 (unsigned underflow) out of Sec 2.2 into Sec 2.1 to break box stacking.
- **`[M4]` Section 2.4 (Rotated Sorted Arrays + Minimum + Duplicates) Clean-Slate Rewrite** *(Human M5, Naive M6/Minor3, Scholar M4, Programmer M8)*:
  - Cut-deck physical model; state distinctness precondition up front; prove why `A[L] <= A[mid]` certifies no hidden cliff (all post-cliff values $< A[L]$) and trace 2-element `[7, 0]` (`L == mid`) proving `<=` is mandatory; teach **Rotated Minimum** (`A[mid] > A[R]` on closed `[0, N-1]`, warning why `A[L]` fails on unrotated `[1, 2, 3]`); add amber `watchoutbox` contrasting duplicate shrink in target search (`++L; --R;`) vs.\ find-min (`--R;` only) on `[1,0,1,1,1]`; replace `0 \notin [4, 7)` with plain inequalities.
- **`[M5]` Section 2.5 (Peak Elements + Unimodal Optimization / Ternary Search) Clean-Slate Rewrite** *(Human M6/E2, Naive M5, Scholar M5/E4, Programmer E3/Minor5)*:
  - Blindfolded hiker on foggy ridge hook; define peaks at edges `0`, `N-1`, and `N=1`; prove two-sided loop invariant $A[L-1] < A[L]$ and $A[R] > A[R+1]$ (closing inductive gap!) and $\text{mid} \le R - 1 \le N - 2 \implies \text{mid}+1 < N$; warn on flat plateaus (`[2, 2, 2, 2, 3]`); extend cleanly to **Unimodal Optimization** (discrete derivative BS `f(mid) < f(mid+1)` + continuous 100-iteration **Ternary Search** shrinking by $(2/3)^k$ under strict unimodality); integrate `fig:m08_peak_slope`.
- **`[M6]` Section 2.6 (Continuous Binary Search) Clean-Slate Rewrite** *(Human M7, Naive M1–M2, Visual E2)*:
  - Open with local `notationbox`; flip arc (Intermediate Value intuition + concrete puzzle + $\sqrt{2}$ trace FIRST, then ULP hang motivating 100 fixed iterations); move Ex 7 here.
- **`[M7]` Section 2.7 (2D Matrix Search) Clean-Slate Rewrite** *(Human M8, Naive M3, Scholar M6, Programmer M4, Visual E2–E3)*:
  - Open with local `notationbox`; split into (a) *Globally Sorted Flattening* (book page/line analogy, $M, N \ge 1$, $\ge$ row boundary, `fig:m08_matrix_flatten`) and (b) *$k$-th Smallest in Row-Sorted Matrix* ($1 \le k \le MN$, integer entries, 0-indexed `upper_bound` count, 2-sentence "must exist in matrix" proof on `[[1,5],[10,20]], k=2`, contrast $O(M \log N)$ vs.\ $O(M + N)$ staircase via `\modlink{m13}{Module~13}`).
- **`[M8]` Section 4 (Worked Examples) Clean-Slate Rewrite — 6 Non-Redundant Walkthroughs** *(Human M9, Naive M7–M8, Scholar M7, Visual Minor1)*:
  - Replace inner parentheses in titles with em-dashes (`---`) and guard each example with `\Needspace*{8\baselineskip}`:
    1. Boundary Lookups on Absent & Out-of-Range Targets (`lb == ub` and `N` sentinel).
    2. Painter's Partition (`[12, 34, 67, 90], K=2`, `FFFTTT`).
    3. Aggressive Placement (`[9, 1, 8, 2, 4] -> sort -> [1, 2, 4, 8, 9], C=3`, $2 \le C \le N$, canonical `TTTFFF` via `std::midpoint(R, L)`).
    4. Integer Square Root (`isqrt(50)` via canonical `TTTFFF`, `mid <= N / mid` check on $50, 7, 8$).
    5. $k$-th Smallest in a Row-Sorted Matrix (fresh $3\times 3$ trace proving the converged value exists in the matrix).
    6. Parametric Ratio Optimization (continuous BS on max-average / best-$K$ ratio using $\sum(v_i - \lambda w_i) \ge 0$).
- **`[M9]` Section 5 (`\section{C++23 Implementations}`) — Complete Parity & `std::ranges` Idioms** *(Human M10, Naive E1–E2, Programmer M1/M4–M5/M8, Visual Minor3)*:
  - Rename section to `C++23 Implementations`; add 2–3 mentor sentences before every listing; embed `stage3/sec5_code.tex` verbatim (9–10 tested listings including `std::ranges::lower_bound`/`equal_range`/`partition_point` + `std::set` $O(N)$ `watchoutbox`, `maximize_min_distance`, `find_min_rotated`, `ternary_search_min`, 2D flattened & $k$-th smallest, and Exponential Search).
- **`[M10]` Section 6 (Problem Pattern Recognition) Radar & Orphan-Heading Fix** *(Human M11, Programmer M2, Visual M1)*:
  - Rewrite Steps 1–3 into an engaging Binary Search Radar + False-Friends triage; add `\clearpage` (or `\Needspace*{18\baselineskip}`) before `\subsection*{Quick Reference: Keyword-to-Tool Mapping}` to eliminate the Page 20–21 orphan heading; update table rows for all new patterns & `100`-iter BS.
- **`[M11]` Inline & Practice Sheet Drill Alignment, Freshness & Solution Fixes** *(Human M12/E6, Scholar M7–M8/M10/Minor1, Programmer B3/M7, Visual M2/M7/Minor5)*:
  - Relocate every inline drill to its matching subsection (no stacked boxes): Ex 1 (Sec 1.2 Last-True debug $\to$ `std::midpoint(R, L)`), Ex 2 (Sec 2.1 unsigned underflow), Ex 3 (Sec 2.2 `lb/ub` trace), Ex 4 (Sec 2.3 Shipping predicate — ask for safe standard bounds + tighter average lower bound, fix cumulative-prefix monotonicity proof & `(1)-(2)` numbering), Ex 5 (Sec 2.4 **fresh** rotated array with 3+ steps for both targets), Ex 6 (Sec 2.4 Rotated Min — closed `[0, N-1]` wording), **New** Peak/Unimodal inline drill (Sec 2.5), Ex 7 (Sec 2.6 Floating-Point ULP hang $\to$ 100 iters), **New** 2D $k$-th smallest inline drill (Sec 2.7), Ex 8 (Sec 5 upgraded to debug negative `(L+R)/2` hang, `R = hi` infeasibility return, and `std::lower_bound` on `std::set`).
  - Upgrade Practice Sheet Ex 9 (`Triage`) into disguised stories (incl.\ non-monotonic period/divisor trap & disguised `TTTFFF`); fix justification stretches in Ex 10 & Ex 11; complete Solution 14's $N \ge 1$ precondition + 1-line recurrence proof + numeric check on $N = 1, 2, 3, 4, 8$.
- **`[M12]` Canonical Preamble Sync, `fig:m08_*` Labels & Page-Flow Hygiene** *(Visual M3–M5/Minor2/Minor4)*:
  - Sync preamble verbatim with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\providecommand{\modlink}[2]{#2}`, `hyperref` last, `\subsectionbreak` = `11\baselineskip`, `\Needspace*{7\baselineskip}` in `notationbox`, updated `\lstset` C++23 tokens).
  - Prefix all figure labels with `fig:m08_*` (and any new section labels `sec:m08_*`); keep every prose paragraph 4–5 rendered PDF lines (~60–80 words); guard short equation intros/traces with `\Needspace*{6\baselineskip}`.
- **`[M13]` `\idxterm` Budget (15–18 Entries), `\modlink` Bridges & Complete Glossary** *(Visual M6/M8–M9, Human Minor2/4–5, Programmer E4)*:
  - Fix `Binary Search!on the Answer` $\to$ `Binary Search!On the Answer`, split Lower/Upper Bound, and populate 15–18 Title Case singular `makeindex`-safe `\idxterm` tags.
  - Add print-native `\modlink` bridges (`m00a`, `m00b`, `m02`, `m03`, `m06`, `m10`, `m13`, `m17`).
  - Complete Glossary Core Concepts & Mathematical Symbols (fixing Lower/Upper Bound domain to `$i \in [0, N)$ or $N$`) and keep Further Reading aligned with Ternary Search.

### Accepted Expansions (`[E1]`–`[E5]`)
- **`[E1]` Exponential (Galloping) Search for Unknown Upper Bounds** *(Human E1, Scholar E3, Programmer E2)* — Integrated in Section 3.6 + Section 5 listing + Sync Queue.
- **`[E2]` Unimodal Optimization: Discrete Derivative BS & Continuous Ternary Search** *(Human E2, Scholar E4, Programmer E3)* — Integrated in Section 2.5 + Section 5 listing + Sync Queue.
- **`[E3]` Value-Space Counting & $k$-th Order Statistics (No-Phantom Proof)** *(Human E3, Programmer M4)* — Integrated in Sections 2.7, 3.4, 4, and 5.
- **`[E4]` Parametric / Ratio Optimization ($\sum (v_i - \lambda w_i) \ge 0$)** *(Human E4, Programmer E1)* — Integrated in Sections 3.5 & 4 + Sync Queue.
- **`[E5]` Information-Theoretic $\Omega(\log N)$ Decision-Tree Lower Bound** *(Human E5, Scholar E2)* — Integrated concisely in Section 1.1.

---

## 3. Stage 3A — C++23 Worklist (for `cpp-engineer`)

Write all verified standalone `lstlisting` blocks to `.agents/scratch/m08/stage3/sec5_code.tex` and live unit-test report to `.agents/scratch/m08/stage3/cpp_test_report.md` (NEVER edit `learning_materials/`). Every listing MUST compile cleanly under `g++ -std=c++23 -Wall -Wextra -Werror` with explicit `#include` headers, zero `using namespace std`, `[[nodiscard]]`, safe sentinels, and live runtime edge-case unit tests in `<external_temp_dir>` (deleted before finishing):

1. **Listing 1 — Classic Binary Search (`binary_search`):** Closed `[0, N-1]` using `std::midpoint`, empty guard, `mid == 0` underflow guard; also include a 4-line `binary_search_via_lower_bound` helper or comment showing the guard-free alternative.
2. **Listing 2 — Half-Open `[L, R)` Lower Bound & Upper Bound (`lower_bound_index`, `upper_bound_index`):** Exact `[0, N)` First-True templates using `std::midpoint`.
3. **Listing 3 — C++23 `std::ranges` Binary Search Idioms (`count_occurrences`, `find_first_record_by_score`, `first_true_index`):** Demonstrates `std::ranges::equal_range`, `std::ranges::lower_bound` with a struct member projection (`&Record::score`), and `std::ranges::partition_point`. *(Prose writer will add the `std::set`/`std::map` $O(N)$ `watchoutbox` alongside it.)*
4. **Listing 4 — First-True (`FFFTTT`) Binary Search on the Answer (`split_array_min_max`) + Exponential Search (`exponential_first_true`):**
   - `split_array_min_max(std::span<const int> nums, int k)` MUST reject `nums.empty() || k <= 0` AND negative values (`std::ranges::any_of(nums, [](int x) { return x < 0; })`) returning `std::nullopt`; uses `std::int64_t` and `std::midpoint` over `[max, sum]`.
   - `exponential_first_true(std::int64_t lo, std::int64_t max_hi, Pred&& pred)` doubles step `1, 2, 4, ...` safely (overflow-guarded against `max_hi`) then runs `[L, R)` First-True BS returning `std::optional<std::int64_t>`.
5. **Listing 5 — Last-True (`TTTFFF`) Binary Search on the Answer (`maximize_min_distance`):**
   - Takes `std::vector<std::int64_t>` (or `std::span<const std::int64_t>` copied & sorted via `std::ranges::sort`), validates `c >= 2 && std::ssize(positions) >= c`, computes upper-biased `std::midpoint(right, left)` (overflow-free $\lceil (L+R)/2 \rceil$!), and returns `std::optional<std::int64_t>` using `[0, positions.back() - positions.front()]` (handles duplicate positions safely!).
6. **Listing 6 — Rotated Sorted Array Search & Minimum (`search_rotated_array`, `find_min_rotated`):**
   - `search_rotated_array` for unique elements (cleanly structured without dead unreachable branches or with clear comment); `find_min_rotated` comparing `nums[mid] > nums[right]` on closed `[0, N-1]` converging via `while (left < right)`, returning `std::optional<std::size_t>`; plus `find_min_rotated_duplicates` (showing `--right;` only on tie!).
7. **Listing 7 — Peak Element & Unimodal Optimization (`find_peak_element`, `ternary_search_min`):**
   - `find_peak_element` (`A[i] != A[i+1]` precondition, `std::optional<std::size_t>`).
   - `ternary_search_min(double left, double right, Fn&& f)` running 100 iterations with `m1 = left + (right - left) / 3.0`, `m2 = right - (right - left) / 3.0` and `std::invoke(f, ...)`.
8. **Listing 8 — Continuous Floating-Point Bisection (`continuous_first_true`, `bisect_root`):**
   - `continuous_first_true(double left, double right, Pred&& pred)` constrained by `std::predicate<Pred, double>`, running **100 iterations** with `std::midpoint(left, right)` and `std::invoke(pred, mid)`.
   - `bisect_root(double left, double right, Fn&& f)` returning `std::optional<double>` — validates `left <= right` and sign bracketing `f(left) * f(right) <= 0.0` (with exact zero checks), handles BOTH increasing and decreasing continuous $f$ cleanly using 100 iterations!
9. **Listing 9 — 2D Matrix Search (`search_sorted_matrix`, `kth_smallest_row_sorted`):**
   - `search_sorted_matrix` (flattened `mid / cols`, `mid % cols`, guarding empty/ragged rows, returning `std::optional<std::pair<std::size_t, std::size_t>>`).
   - `kth_smallest_row_sorted` (validating $M, N \ge 1$ and $1 \le k \le M \cdot N$, scanning row min/max, value-range BS using `std::midpoint(left, right)` over `std::int64_t` and `std::ranges::upper_bound` per row, returning `std::optional<int>`).

*Runtime Unit Tests Required:* Empty inputs, 1-element arrays, negative weights in `split_array_min_max`, `k > N` and `k <= 0`, `INT_MAX`/`INT_MIN` and negative ranges in midpoint / Last-True, unrotated & 2-element rotated arrays (`[7, 0]`), duplicate rotated arrays (`[1, 0, 1, 1, 1]`, `[3, 1, 3]`), strictly decreasing & non-bracketing functions in `bisect_root`, wide domain `[0, 1e12]` in continuous BS, $1\times 1$ and $3\times 3$ matrices with negative entries and duplicates, plus randomized brute-force fuzzing on `split_array_min_max`, `maximize_min_distance`, `search_rotated_array`, `find_min_rotated_duplicates`, and `kth_smallest_row_sorted`!

---

## 4. Stage 3A — Diagram Worklist (for `diagram-artist`)

Write all 6 visually verified `figure` environments to `.agents/scratch/m08/stage3/diagrams.tex` and inspection notes to `.agents/scratch/m08/stage3/diagram_report.md` (NEVER edit `learning_materials/`). Use ONLY canonical packages/TikZ libraries from `canonical_preamble.tex` (`arrows.meta,positioning,decorations.pathreplacing`), keep outer cards within `0..15.4cm`, zero double-scaling, red strictly for pruned/error/discontinuity states, zero interactivity wording, and render/visually inspect every PNG in `<external_temp_dir>` (then delete temp files):

1. **`fig:m08_interval_halving` (Updated Fig 1):** Rename label `fig:bs-interval-halving` $\to$ `fig:m08_interval_halving`; change `"3 comparisons"` $\to$ `"3 probes"` on the bottom line; keep crisp 3-iteration trace of $T = 23$ on `[2, 5, 8, 12, 16, 23, 38, 56, 72, 91]`.
2. **`fig:m08_lower_upper_bound` (Updated Fig 2):** Rename label `fig:bs-lower-upper-bound` $\to$ `fig:m08_lower_upper_bound`; preserve clean duplicate span & predicate strips.
3. **`fig:m08_predicate_monotonicity` (Updated Fig 3):** Rename label `fig:bs-predicate-monotonicity` $\to$ `fig:m08_predicate_monotonicity`; **fix the mathematical blocker in the bottom decision card**: replace the sloppy `"Half-Open Feasibility Decision Rules"` / `P(L-1) = False, P(R) = True` with domain-qualified invariants (`all x in [L_0, L) are False; all x in [R, R_0] are True`), and show BOTH `FFFTTT` (First-True minimization, `std::midpoint(L, R)`) and `TTTFFF` (Last-True maximization, `std::midpoint(R, L)`) side-by-side or stacked cleanly so the visual matches `[B1]`!
4. **`fig:m08_rotated_array` (Updated Fig 4):** Rename label `fig:bs-rotated-array` $\to$ `fig:m08_rotated_array`; **fix the mathematical blocker in the right panel**: prepend mandatory **Step 0 (`If A[mid] == T, return mid`)** above Case 1, Case 2, and Watch Out — Duplicates so following the card literally never discards the target!
5. **`fig:m08_peak_slope` (NEW — Section 2.5):** Elevation-profile diagram of $A = [1, 2, 1, 3, 5, 6, 4]$ with dashed virtual $-\infty$ cliff walls at indices `-1` and `7`, showing `mid = 3` ($3 < 5$, rising slope $\implies$ prune left `[0..3]` with muted red/gray dashed strike or faded fill and keep `[4..6]`), annotating the two-sided loop invariant $A[L-1] < A[L]$ and $A[R] > A[R+1]$, and highlighting the peak at $A[5] = 6$.
6. **`fig:m08_matrix_flatten` (NEW — Section 2.7):** Visual mapping from a globally sorted $3 \times 4$ matrix (`[[1, 3, 5, 7], [10, 11, 16, 20], [23, 30, 34, 60]]`) on the left to its flattened 1D index strip `0..11` on the right/below, highlighting `mid = 6` mapped via `r = 6 / 4 = 1`, `c = 6 % 4 = 2` directly to cell `(1, 2) = 16` with clean teal/blue arrows.

---

## 5. Stage 3B — Prose, Examples, Exercises & Hygiene Checklist (for `prose-writer`)

1. Sync preamble verbatim with `.agents/skills/learning-materials/references/canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\providecommand{\modlink}[2]{#2}`, `hyperref` last, `11\baselineskip`/`7\baselineskip`, C++23 `\lstset`).
2. Execute the **Clean-Slate Rewrite Scope** (Section 1 above) resolving every `[B1]`–`[B6]`, `[M1]`–`[M13]`, and `[E1]`–`[E5]`.
3. Embed `.agents/scratch/m08/stage3/sec5_code.tex` and `.agents/scratch/m08/stage3/diagrams.tex` **verbatim** for 100% Prose-to-Code & Diagram Parity.
4. Keep every prose paragraph to **4–5 rendered PDF lines (~60–80 words)** with genuine whiteboard storytelling, curiosity hooks, failed naive attempts, sticky mental models, and zero box stacking.
5. Maintain **zero reader-facing interactivity wording**, **100% platform-agnostic prose**, **15–18 Title Case singular `\idxterm` entries**, rich `\modlink{mXX}{...}` bridges (`m00a`, `m00b`, `m02`, `m03`, `m06`, `m10`, `m13`, `m17`), complete Section 8 Glossary, and a single concise print-native `2026-12-20` Version History row (leaving all prior rows untouched).
6. In `.agents/scratch/m08/stage3/writer_handoff.md`, map every `[B#]`/`[M#]`/`[E#]` ID to what was done, list every new calculation/trace/exercise answer for Stage-4 Python verification, and list exact rows to append to the **Pending `00.problem_solving_guide` Sync Queue** (Exponential/Galloping Search, Parametric/Ratio Optimization, Unimodal/Ternary Search, and Value-Space $k$-th Smallest).
