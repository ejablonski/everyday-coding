# Stage 3B Writer Handoff — Module 08 (`learning_materials/08.binary_search.tex`)

- **Target Updated:** `learning_materials/08.binary_search.tex` (only file touched in `learning_materials/`)
- **Read-Only Lint Verification:** `python3 learning_materials/verify_learning_materials.py --strict-dir learning_materials/08.binary_search.tex` $\to$ **PASS (0 errors, 0 warnings)**
- **Stage 3A Verbatim Parity:**
  - All **9** standalone C++23 `lstlisting` blocks embedded byte-for-byte from `.agents/scratch/m08/stage3/sec5_code.tex`.
  - All **6** verified TikZ `figure` blocks (`fig:m08_interval_halving`, `fig:m08_lower_upper_bound`, `fig:m08_predicate_monotonicity`, `fig:m08_rotated_array`, `fig:m08_peak_slope`, `fig:m08_matrix_flatten`) embedded byte-for-byte from `.agents/scratch/m08/stage3/diagrams.tex`.
- **Hygiene Audits Passed:** Zero reader-facing interactivity wording (outside Brilliant.org in Further Reading and immutable historical Version History rows), zero platform names, all 47 labels properly scoped (`fig:m08_*`, `sec:m08_*`, `sol:ex1..ex16`), 16 exercises matching 16 solutions in exact order, 18 Title Case singular `makeindex`-safe `\idxterm` entries, 8 `\modlink` bridges (`m00a`, `m00b`, `m02`, `m03`, `m06`, `m10`, `m13`, `m17`), zero nested parentheses in `\begin{example}[...]`, and all 8 historical Version History rows preserved verbatim plus one print-native `2026-12-20` row.

---

## 1. Clean-Slate Rewritten Sections (Charter Rule 5)

- **Front Matter (`overviewbox` & `prereqbox`):** Rewrote `overviewbox` warmly; sharpened floor/ceiling greatest-integer definitions vs.\ C++ division toward zero (divisor $b > 0$) and added `\modlink{m00a}`, `\modlink{m00b}`, `\modlink{m02}` bridges.
- **Section 1 (`1.1`, `1.2`, `1.3`):** Full clean-slate rewrite opening with Bentley's 90%-buggy hook and 1946–1962 timeline; split into dedicated subsections for (1.1) Logarithmic Growth & $\Omega(\log N)$ Information-Theoretic Decision-Tree Lower Bound, (1.2) Overflow-Safe Midpoints & Negative-Domain Traps (`std::midpoint(L, R)` vs.\ `std::midpoint(R, L)`), and (1.3) Loop Invariants, the 4 Interval Conventions Table, and First-True / Last-True Duality.
- **Section 2 (`2.1`–`2.7`):** Full clean-slate rewrite of all 7 subsections with whiteboard hooks, failed naive attempts, sticky mental models, local `notationbox` tables (Sec 2.6, Sec 2.7), amber `watchoutbox` counterexamples (Non-Monotonic False Friends, Rotated Duplicates, Peak Flat Plateaus), and aligned inline `tryitbox` drills (zero box stacking).
- **Section 3 (`3.1`–`3.6`):** Scrapped the 30-line stub and rebuilt 6 dedicated pattern subsections: (3.1) Unified Predicate & Interval Decision Blueprint, (3.2) Min-Max Partitioning & Processing Rates (`FFFTTT`), (3.3) Max-Min Greedy Placement (`TTTFFF`), (3.4) Value-Space Counting & $k$-th Order Statistics, (3.5) Parametric / Ratio Optimization, and (3.6) Exponential (Galloping) Search.
- **Section 4 (Worked Examples):** Replaced all filler/duplicate traces with 6 non-redundant whiteboard walkthroughs using em-dash titles and `\Needspace*{8\baselineskip}` guards.
- **Section 5 (`C++23 Implementations`) & Section 6 (`Problem Pattern Recognition`):** Renamed Section 5, added warm 2–3 sentence bridges before each of the 9 verbatim listings plus the `std::set`/`std::map` $O(N)$ `watchoutbox`, and rewrote Section 6 into a 3-step Binary Search Radar + False-Friends triage with `\clearpage` before the updated Quick Reference table.

---

## 2. Issue Ledger Resolution Map (`[B1]`–`[B6]`, `[M1]`–`[M13]`, `[E1]`–`[E5]`)

| ID | Status | What Was Done in `learning_materials/08.binary_search.tex` |
| :--- | :---: | :--- |
| `[B1]` | Done | Distinguished & tabulated all 4 interval conventions in Sec 1.3; taught both canonical `TTTFFF` forms (closed `[L, R]` with `std::midpoint(R, L)` and `!P` First-True duality); fixed Shipping trace to guaranteed-feasible closed `[5, 15]`; fixed Ex 6 wording to closed `[0, N-1]`; unified Ex 4.3, Ex 4.4, Sol 1, and Listing 5 onto `std::midpoint(R, L)`. |
| `[B2]` | Done | Clean-slate rebuilt Sec 2.3 with unsorted-packages paradox, yes/no game flip, `FFFTTT` vs.\ `TTTFFF`, cumulative-prefix monotonicity proof, standard + tighter $\max(\max w, \lceil \sum w / D \rceil)$ bounds, and amber `watchoutbox` on Non-Monotonic False Friends (`m02`, `m03`, `m06`, `m10`). |
| `[B3]` | Done | Clean-slate rebuilt Sec 3 into 6 full pattern subsections (`3.1`–`3.6`), preserving & upgrading Processing Rate trace ($H \ge N, S_i \ge 1$, at most one batch/hour) and integer ceiling `calloutbox` (1-line $A = qB + r$ proof + `A == 0` guard). |
| `[B4]` | Done | Stated `nums[i] >= 0` precondition and "at most $k$ contiguous non-empty subarrays" in Sec 2.3 & Sec 3.2; embedded Listing 4 verbatim with explicit negative-weight guard returning `std::nullopt`. |
| `[B5]` | Done | Separated exact-real width $(R_0 - L_0)/2^k$ & midpoint error $\le (R_0 - L_0)/2^{k+1}$ from IEEE 754 `double` floor $1\text{ ULP}(x^*)$ (checked at $e=0, 14, 29$); added 3-sentence IEEE 754 ULP derivation, IVT + sign-bracketing preconditions, and embedded Listing 8 verbatim (`100` iterations, `continuous_first_true`, sign-safe `bisect_root`). |
| `[B6]` | Done | Widened Sec 7 Complexity Table columns (`p{3.6cm}`, `p{4.0cm}`, `p{2.0cm}`, `X`); used $O(1) + O(S_{\text{check}})$ space and $O(C \log((R_0-L_0)/\epsilon))$ time (noting $O(C)$ at 100 iters); added all 4 missing rows (Flattened 2D, Rotated Duplicates, Exponential, Ternary). |
| `[M1]` | Done | Clean-slate Sec 1 with Bentley hook, fixed halvings ($\lfloor \log_2 N \rfloor$) vs.\ worst-case probes ($\lfloor \log_2 N \rfloor + 1 = \lceil \log_2(N+1) \rceil$), $\Omega(\log N)$ decision-tree bound, negative `(L+R)/2` hang on `[-5, -4]`, signed `R - L` overflow on `[-1.5e9, 1.5e9]`, `std::midpoint` symmetry, and 4-line partial correctness induction on `[0, N)`. |
| `[M2]` | Done | Clean-slate Sec 2.1 allowing non-decreasing arrays, narrating hit (`T = 23`), miss (`T = 20`, `L > R`), unsigned underflow, and duplicate stumble into Sec 2.2. |
| `[M3]` | Done | Clean-slate Sec 2.2 with fencepost shift ("why not stop on `4` at index 3?"), plain-English `[0, 7)` trace, absent-target insertion slots (`X = 5, 9`), exact `[0, N)` domain quantifiers, and relocated unsigned underflow drill to Sec 2.1. |
| `[M4]` | Done | Clean-slate Sec 2.4 with cut-deck physical model, distinctness precondition, proof of `A[L] <= A[mid]` + 2-element `[7, 0]` check, Rotated Minimum (`A[mid] > A[R]` vs.\ why `A[L]` fails on `[1, 2, 3]`), amber `watchoutbox` contrasting `++L; --R;` vs.\ `--R;` only, and plain inequalities. |
| `[M5]` | Done | Clean-slate Sec 2.5 with blindfolded hiker hook, edge/$N=1$ peak definitions, full two-sided invariant induction ($A[L-1] < A[L]$ and $A[R] > A[R+1]$) + $\text{mid}+1 < N$ proof, flat-plateau `watchoutbox` (`[2,2,2,2,3]`), Unimodal Optimization + 100-iter Ternary Search, and `fig:m08_peak_slope`. |
| `[M6]` | Done | Clean-slate Sec 2.6 opening with local `notationbox`, flipped arc (IVT intuition + $\sqrt{2}$ trace FIRST, then ULP hang motivating 100 fixed iterations), and relocated Ex 8 (old Ex 7) here. |
| `[M7]` | Done | Clean-slate Sec 2.7 opening with local `notationbox`, split into Variant A (Global Flattening with book page/line analogy + `fig:m08_matrix_flatten`) and Variant B ($k$-th Smallest with 0-indexed `upper_bound`, "No Phantom Gap Value" proof on `[[1,5],[10,20]], k=2`, and $O(M+N)$ staircase `\modlink{m13}` bridge). |
| `[M8]` | Done | Clean-slate Sec 4 with 6 non-redundant examples (em-dash titles, `\Needspace*{8\baselineskip}`): Absent/Out-of-Range Bounds, Painter's Partition, Aggressive Placement (`TTTFFF`), Integer Square Root (`TTTFFF` + `mid <= N/mid`), 3x3 Row-Sorted $k$-th Smallest, and Parametric Ratio Optimization. |
| `[M9]` | Done | Renamed Sec 5 to `C++23 Implementations`, added mentor bridges + `std::set` $O(N)$ `watchoutbox`, embedded all 9 listings verbatim from `stage3/sec5_code.tex`. |
| `[M10]` | Done | Clean-slate Sec 6 Binary Search Radar + False Friends (`m00a`, `m02`, `m03`, `m06`, `m10`, `m17`), added `\clearpage` before Quick Reference table, updated all rows (incl.\ 100-iter BS, Ternary, Parametric, Exponential, Value-Space). |
| `[M11]` | Done | Aligned all 10 inline drills (`ex1`–`ex10`) directly beneath matching subsections (fresh rotated `ex5`, new peak/ternary `ex7`, new 2D $k$-th `ex9`, upgraded `ex4`/`ex6`/`ex8`/`ex10`) + 6 mixed Practice Sheet drills (`ex11`–`ex16`: disguised 4-part `ex11` Triage, half-open `[0, 12)` `ex12`, guarded ceiling `ex13`, `ex14`, `ex15`, and full $N \ge 1$ recurrence proof in `ex16`). |
| `[M12]` | Done | Synced preamble verbatim with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\providecommand{\modlink}`, `hyperref` last, `11\baselineskip`/`7\baselineskip`, C++23 `\lstset`); prefixed all labels `fig:m08_*`/`sec:m08_*`; kept paragraphs airy (4–5 lines) with `\Needspace*{6\baselineskip}` guards. |
| `[M13]` | Done | Populated 18 Title Case singular `makeindex`-safe `\idxterm` tags (fixing `Binary Search!On the Answer`, splitting Lower/Upper Bound); added all 8 `\modlink` bridges; completed Sec 8 Glossary (fixing Lower/Upper Bound domain) and aligned Sec 9 Further Reading. |
| `[E1]` | Done | Added Exponential (Galloping) Search in Sec 3.6 ($O(C \log D)$ proof + trace to $x^* = 13$) + Listing 4 + Sec 6/7/8 + Sync Queue. |
| `[E2]` | Done | Added Unimodal Optimization (Discrete Slope BS + 100-iter Continuous Ternary Search) in Sec 2.5 + Listing 7 + Ex 7 + Sec 6/7/8/9 + Sync Queue. |
| `[E3]` | Done | Elevated Value-Space Counting & $k$-th Order Statistics (No-Phantom proof + 3x3 mult-table check + `\modlink{m13}` two-pointer bridge) in Sec 2.7, 3.4, Ex 4.5, Listing 9, Ex 9. |
| `[E4]` | Done | Added Parametric / Ratio Optimization (greedy counterexample + $\sum(v_i - \lambda w_i) \ge 0$ linearization) in Sec 3.5 + Ex 4.6 + Sec 6/8 + Sync Queue. |
| `[E5]` | Done | Added Information-Theoretic $\Omega(\log N)$ decision-tree lower bound ($2^h \ge N + 1$) in Sec 1.1. |

---

## 3. New & Modified Calculations / Traces / Solutions for Stage-4 Python Verification

Stage 4 should independently compute and verify every item below in Python:

1. **Sec 1.1 Scaling & Halvings:** $2^{33} = 8{,}589{,}934{,}592 > 8 \times 10^9$; halvings to 1 for $N=8$ ($3$) & $N=100$ ($6$); worst-case probes $\lfloor \log_2 N \rfloor + 1 = \lceil \log_2(N+1) \rceil$ for $N = 8 \to 4$, $100 \to 7$, $10^3 \to 10$, $10^6 \to 20$, $10^9 \to 30$, $10^{18} \to 60$.
2. **Sec 1.2 Midpoints:** $L=1.5\times 10^9, R=1.8\times 10^9 \implies$ two's-complement wrap $-994{,}967{,}296$, safe midpoint $1.65\times 10^9$; `[-5, -4]` C++ truncation `-9/2 = -4` vs.\ `std::midpoint(-5, -4) = -5` and `std::midpoint(-4, -5) = -4`.
3. **Sec 2.1 Miss Trace:** `[2,5,8,12,16,23,38,56,72,91]`, $T = 20$: `[0,9] mid=4 (16<20) -> [5,9] mid=7 (56>20) -> [5,6] mid=5 (23>20) -> L=5 > R=4` (miss).
4. **Sec 2.3 Shipping Packages Trace:** `w = [1,2,3,4,5], D = 3` on closed `[5, 15]`: `mid=10 (2d, T) -> mid=7 (3d, T) -> mid=6 (3d, T) -> mid=5 (4d, F) -> L=R=6`.
5. **Sec 2.5 Unimodal Ternary Mini-Example:** $f(x) = (x - 3)^2 + 1$ on $[0, 9]$: Iter 1 $m_1=3, m_2=6$ ($1 < 10 \implies [0, 6]$); Iter 2 $m_1=2, m_2=4$ ($2 = 2 \implies [2, 6]$); Iter 3 $m_1=10/3, m_2=14/3$ ($10/9 \approx 1.11 < 34/9 \approx 3.78 \implies [2, 14/3]$); $(2/3)^{100} \approx 2.46 \times 10^{-18}$.
6. **Sec 2.6 IEEE 754 ULP & Widths:** $2^{-52} \approx 2.22 \times 10^{-16}$; $2^{14-52} = 2^{-38} \approx 3.64 \times 10^{-12}$; $2^{29-52} = 2^{-23} \approx 1.19 \times 10^{-7}$; $2^{-100} \approx 7.89 \times 10^{-31}$; $10^9 / 2^{100} \approx 7.89 \times 10^{-22}$; $\sqrt{2}$ 6-iteration table.
7. **Sec 2.7 Phantom Proof Example:** `[[1, 5], [10, 20]], k = 2` $\implies$ counts $1$ on $[1,4]$, $2$ on $[5,9]$, $3$ at $10 \implies L = 5$.
8. **Sec 3.2 Processing Rate Trace & Ceiling Proof:** `[3, 6, 7, 11], H = 8` on `[1, 11]`: `K=6 (6h, T) -> K=3 (10h, F) -> K=5 (8h, T) -> K=4 (8h, T) -> 4`.
9. **Sec 3.4 Multiplication Table Mini-Check:** $3 \times 3$ mult table, $k = 5$: $v=3 \implies 3+1+1 = 5$ (T), $v=2 \implies 2+1+0 = 3$ (F) $\implies 3$.
10. **Sec 3.5 Ratio Greedy Counterexample:** $K=2$, $A=(10,1), B=(20,10), C=(1,1)$: $A+B = 30/11 \approx 2.73$, $A+C = 11/2 = 5.50$.
11. **Sec 3.6 Exponential Search Trace:** $x^* = 13$ from $\text{lo}=0$: probes $0,1,2,4,8$ (F), $16$ (T); binary search `[9, 16]` $\to$ `mid=12` (F), `mid=14` (T), `mid=13` (T) $\to 13$.
12. **Example 4.1:** $A = [3, 7, 7, 12, 19, 25]$, `lb(10) = ub(10) = 3` (`count = 0`), `lb(30) = 6 = N`.
13. **Example 4.2:** Painter's Partition `[12, 34, 67, 90], K = 2` on `[90, 203]`: `146(T), 118(T), 104(F), 111(F), 115(T), 113(T), 112(F) -> 113`.
14. **Example 4.3:** Aggressive Placement `[9,1,8,2,4] -> [1,2,4,8,9], C = 3`, canonical `TTTFFF` on `[0, 8]` with `std::midpoint(R, L)`: `mid=4 (F -> [0,3])`, `mid=2 (T -> [2,3])`, `mid=3 (T -> [3,3]) -> 3`.
15. **Example 4.4:** `isqrt(50)` canonical `TTTFFF` on `[0, 50]` with `std::midpoint(R, L)` & `mid <= 50 / mid`: `25(F), 12(F), 6(T), 9(F), 7(T), 8(F) -> 7`.
16. **Example 4.5:** $3 \times 3$ matrix `[[1,5,9],[2,8,13],[4,10,15]], k = 5` on `[1, 15]`: `mid=8 ([2,2,1]=5, T) -> mid=4 ([1,1,1]=3, F) -> mid=6 ([2,1,1]=4, F) -> mid=7 ([2,1,1]=4, F) -> 8`.
17. **Example 4.6:** Parametric ratio `(10,1), (20,10), (1,1), K = 2` on `[0.0, 10.0]`: Iter 1 $\lambda=5.0$ (`top2=+1.0`, T); Iter 2 $\lambda=7.5$ (`-4.0`, F); Iter 3 $\lambda=6.25$ (`-1.5`, F); Iter 4 $\lambda=5.625$ (`-0.25`, F); Iter 5 $\lambda=5.3125$ (`+0.375`, T); converges to `5.5`.
18. **Exercises & Solutions (`ex1`–`ex16`):**
    - `ex4`: `w = [3,2,2,4,1,4], D = 3` $\implies \max w = 4, \sum w = 16, \lceil 16/3 \rceil = 6$, $P(6)$ uses 3 days (T), $P(5)$ uses 4 days (F), $C^* = 6$.
    - `ex5`: Fresh rotated `A = [13, 15, 2, 4, 6, 8, 10]`: (a) $T = 2 \to$ 3 steps (`mid=3 -> R=2`, `mid=1 -> L=2`, `mid=2 -> idx 2`); (b) $T = 6 \to$ 3 steps (`mid=3 -> L=4`, `mid=5 -> R=4`, `mid=4 -> idx 4`).
    - `ex7`: Peak `[3, 8, 6, 4, 7, 9, 5]` $\to$ `mid=3 (4<7 -> L=4)`, `mid=5 (9>5 -> R=5)`, `mid=4 (7<9 -> L=5)` $\to$ index `5` ($9$); Ternary $(x-4)^2$ on `[0, 9]`: Iter 1 `m1=3 (1), m2=6 (4) -> [0, 6]`; Iter 2 `m1=2 (4), m2=4 (0) -> [2, 6]`.
    - `ex9`: `[[1,4,9],[2,6,12]], k = 4` on `[1, 12]`: `mid=6 ([2,2]=4, T) -> mid=3 ([1,1]=2, F) -> mid=5 ([2,1]=3, F) -> 6`.
    - `ex12`: Flattened `[[1,3,5,7],[10,11,16,20],[23,30,34,60]]` on half-open `[0, 12)`, target `30`: `mid=6 (1,2)=16 -> L=7`; `mid=9 (2,1)=30 -> R=9`; `mid=8 (2,0)=23 -> L=9` $\to (2, 1)$.
    - `ex16`: Recurrence $T(1)=1, T(N) = 1 + T(\lfloor N/2 \rfloor) = \lfloor \log_2 N \rfloor + 1 = \lceil \log_2(N+1) \rceil$ verified on $N = 1, 2, 3, 4, 8, 10^9, 10^{18}$.

---

## 4. Rows to Append to Pending `00.problem_solving_guide` Sync Queue (Phase E5.2)

*(Coordinator: append these rows to the Pending `00.problem_solving_guide` Sync Queue in `.agents/plans/learning_materials_editorial_review.md`; do not edit `00.problem_solving_guide.tex` yet.)*

| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
| :--- | :--- | :--- | :--- |
| "Unknown upper bound / unbounded monotonic stream / target near front of huge range" | Double probe step `1, 2, 4, ...` until predicate flips True, then binary search `[prev+1, hi]` in $O(C \log D)$ | Exponential (Galloping) Search | `\modlink{m08}{Module~08}` |
| "Maximize average or ratio $\sum v_i / \sum w_i$ over $K$ items" | Linearize $\frac{\sum v_i}{\sum w_i} \ge \lambda \iff \sum(v_i - \lambda w_i) \ge 0$ and bisect on $\lambda$ (100 iters) | Parametric Binary Search | `\modlink{m08}{Module~08}` |
| "Minimize U-shaped cost curve / maximize single-peaked continuous function" | Trisect `[L, R]` at $m_1, m_2$ to discard one-third per step (100 iters), or discrete slope BS on integers | Ternary Search / Unimodal BS | `\modlink{m08}{Module~08}` |
| "$k$-th smallest in row-sorted matrix, multiplication table, or implicit pair set" | Binary search value space `[min, max]` for smallest $v$ with $\text{count}(\le v) \ge k$ (no phantom gaps) | Value-Space Counting BS | `\modlink{m08}{Module~08}` |
