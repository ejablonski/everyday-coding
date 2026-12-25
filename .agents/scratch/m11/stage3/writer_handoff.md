# Stage 3B Writer Handoff — `m11` (`11.monotonic_stacks_and_queues.tex`)

- **Target Updated:** `learning_materials/11.monotonic_stacks_and_queues.tex`
- **Quick Hygiene Check (`verify_learning_materials.py --strict-dir`):** `PASS` (`0` errors, `0` warnings)
- **Stage-3A Verbatim Integration:** `13 / 13` C++23 `lstlisting` blocks from `stage3/sec5_code.tex` (`cpp_checked` target = `13`; `4` inline pedagogical/Debug snippets omit `#include`) and `6 / 6` TikZ `figure` blocks from `stage3/diagrams.tex` integrated **100% verbatim**.
- **Compendium & Label Hygiene:** `46` labels (every non-`sol:` label prefixed `m11_`), `0` unresolved cross-references, `18` Title Case singular max 2-level `makeindex`-safe `\idxterm{...}` anchors, `8` `\modlink` targets (`m00b`, `m02`, `m06`, `m10`, `m13`, `m14`, `m15`, `m16`), `0` interactivity wording, `0` back-to-back non-Practice-Sheet boxes, all `9` historical Version History rows preserved verbatim plus `1` concise print-native `2026-12-25` row.

---

## 1. Clean-Slate Rewritten Sections (Rule 5)

1. **Front Matter (`overviewbox` & `prereqbox`):** Rewrote `overviewbox` around the two paradoxes (throwing data away speeds you up; `while`-in-`for` in $O(N)$); upgraded `prereqbox` with $N \ge 1$, prefix sums $P[0 \dots N]$, and `\modlink{m00b}` / `\modlink{m02}`.
2. **Section 1 (`Foundations / Core Concepts`):** Rewritten fresh around the sunlit boulevard skyline puzzle (`[viewer, ..., 185, 170, sunrise]`), all 4 monotonicity flavors, candidate-storing vs. waiting-query equality distinction, and the "tournament roster with a $K$-round age limit" deque story.
3. **Section 2.1 (`The Four Nearest Extrema Queries`):** Rewritten fresh around the two contrasting physical models (L-to-R Waiting Room vs. R-to-L Visible Horizon), index-first collision-free API, and duplicate trace on `[5, 2, 5, 7]` explaining the `<` vs. `<=` flip.
4. **Section 2.2 (`Indices as Ticket Stubs: Forward Spans and Online Stock Spans`):** Rebuilt around firsthand discovery on `[5, 2, 5, 7]` plus full Online Stock Span (`PGE` span) trace and streaming `StockSpanner`.
5. **Section 2.4 (`Boundary Expansion: Largest Rectangle in Histogram`):** Rewritten fresh with explicit whiteboard proof of `new_top == PSE[mid]`, adjacent plateau (`[1, 4, 4, 1]`) and non-adjacent tie (`[4, 5, 4]`) rescue proofs, bridge to 2.3's `(PLE, NLE)`, and `i == n` virtual flush.
6. **Section 3 (`Key Algorithmic Patterns`):** Preserved Section 3.2's 2-Coin Token Rule (upgraded with Tarjan's formal potential proof placed *after* `ex7`) and rebuilt Section 3 around 11 dedicated pattern subsections covering every `00A`-routed and Cold-Problem modeling technique (`3.1`–`3.11`).
7. **Section 4 (`Worked Examples`):** Rewritten fresh with 7 distinct solver-monologue worked traces covering plateau histogram, dual-eviction sliding window, trapping rain water, signed prefix-sum deque, sliding-window DP, guarded lexicographical stacks, and negative subarray minimums.
8. **Section 6 (`Problem Pattern Recognition`):** Rewritten fresh with disguised real-world symptoms (zero canonical problem titles), spelled-out TLE explanation, and a dedicated **"When NOT to Use It (False Friends)"** `watchoutbox`.

---

## 2. Checklist Traceability (`[B1]`–`[B5]`, `[M1]`–`[M18]`, `[E1]`–`[E5]`)

| ID | Status | Implemented Location & Summary |
|---|---|---|
| **`[B1]`** | Done | Sec. 3.3 (`sec:m11_lex_stacks`), Ex. 4.6 (`ex:m11_lex_worked`), Sec. 5.8 (`remove_k_digits` + `smallest_distinct_subsequence`): naive deletion failure on `"14390"`, greedy exchange proof (`\modlink{m10}`), leftover right-trim, raw `char` justification, preconditions, and `last_pos`/`in_stack` generalization traced on `"cbacdcbc"` and `"cdadabcc"`. |
| **`[B2]`** | Done | Sec. 2.1 (`sec:m11_four_queries`), Sec. 5.1 (`nearest_greater_and_smaller_indices`), `ex2` / Sol. 2: collision-free $0$-based index API (`-1` = none) across NGE/PGE/NSE/PSE, `watchoutbox` on `[-5, -1, -3]` sentinel collision, and `std::optional<int>` note for value-returning callers. |
| **`[B3]`** | Done | Taught and coded before Practice Sheet testing: Online Stock Span (Sec. 2.2, 5.2), Circular $2N$ Unrolling + `if (i < n)` guard (Sec. 3.4, 5.3), Duplicate-Safe Line-of-Sight (Sec. 3.5, 5.4), Horizontal Trapping Rain Water (Sec. 3.6, 5.6), Dual-Deque Variable Window (Sec. 3.8, 5.10). |
| **`[B4]`** | Done | Sec. 3.5 (`sec:m11_line_of_sight`), Sec. 5.4 (`count_visible_right`), `ex12` / Sol. 12: duplicate-safe R-to-L rule (`pop <`, `+1` if non-empty, pop if `== H[i]`) demonstrated on `[8, 5, 5, 10] -> [2, 1, 1, 0]` and `[5, 5, 10] -> [1, 1, 0]`. |
| **`[B5]`** | Done | Sec. 3.9 (`sec:m11_prefix_deque`), `fig:m11_prefix_deque`, Ex. 4.4 (`ex:m11_prefix_deque_ex`), Sec. 5.11 (`shortest_subarray_at_least_sum`): fulfills Module 13 contract (`\modlink{m13}`), proves front-pop and back-pop on 64-bit $P[0 \dots N]$, handles $S \le 0$, plus Bounded-Length $[A, B]$ Max Subarray Sum remark. |
| **`[M1]`** | Done | Sec. 1.1–1.3: corrected `[viewer, ..., 185, 170, sunrise]` geometry, all 4 monotonicity terms, candidate-storing vs. waiting-query tie distinction, tournament roster with $K$-round age limit. |
| **`[M2]`** | Done | Sec. 2.1: glossed *extrema*, index-first definitions, Waiting Room vs. Visible Horizon models, duplicate `[5, 2, 5, 7]` NGE+PGE trace showing `<` vs. `<=` flip, softened Previous scan rule. |
| **`[M3]`** | Done | Sec. 2.2: firsthand failure with raw values on `[5, 2, 5, 7]` ("which `5` did I just pop?!") $\to$ indices as numbered ticket stubs. |
| **`[M4]`** | Done | Sec. 2.3 (`sec:m11_duplicates`): "flip the microphone" reveal, explicit $\text{PLE} \equiv \text{PSE}$ and $\text{NLE}$ relation, 4-line rightmost-argmin bijection proof ($\sum = \binom{N+1}{2}$), Visible-Horizon vs. Waiting-Room qualification on Stop-vs.-Pop box, index-labeled slices on `[2, 1, 2, 1]`, bridging prose between all boxes. |
| **`[M5]`** | Done | Sec. 2.4 (`sec:m11_histogram`): proof of `new_top == PSE[mid]`, adjacent `[1, 4, 4, 1]` and non-adjacent `[4, 5, 4]` plateau rescue proofs, general rightmost-$h$ guarantee, bridge between 1-pass Histogram and 2-pass Subarray Minimums. |
| **`[M6]`** | Done | Sec. 2.5 (`sec:m11_sliding_window`): replaced trace with `[5, 4, 2, 1, 3], K=3 -> [5, 4, 3]` firing both front expiry and back pruning, explained single `if` vs. variable `while`, noted front-expiry/back-pruning commutation, linked `\modlink{m14}` and integrated `fig:m11_deque_sliding_window`. |
| **`[M7]`** | Done | Sec. 3.1–3.2: preserved 2-Coin Token Rule, standardized snippet to `std::vector`, upgraded Tarjan potential box ($\Phi_0 = 0, \Phi_N \ge 1$, telescoping sum $2N - \Phi_N \le 2N - 1$, deque $p = p_{\text{front}} + p_{\text{back}}$, $O(1)$ failed `while` check), integrated `fig:m11_cascading_pops` into 3.1. |
| **`[M8]`** | Done | Sec. 4.1–4.7: 7 fresh solver-monologue worked examples with zero duplicate inputs from Sections 2–3. |
| **`[M9]`** | Done | Sec. 5 intro + Sec. 5.1–5.13: 2-sentence contract header, `std::vector` cache-locality rationale, 3–4 line whiteboard-to-code bridges before every listing, `count % MOD` and `-3 % 5 == -3` modular bridge (`\modlink{m02}`), all 13 verified listings integrated verbatim. |
| **`[M10]`** | Done | Sol. 11 (`sol:ex11`): eliminated `-A` `INT_MIN` UB, recommended flipping stack inequalities or widening to `std::int64_t`, plain-English sum split, concrete $\max(1,3,2)=3=-\min(-1,-3,-2)$ and modular $-(\text{MOD}-15)-10 \equiv 5$ check. |
| **`[M11]`** | Done | Upgraded drills: buggy C++ snippets (no `#include`) added to `ex4`, `ex5`, kept in `ex10`; `$2N-1$` spoiler removed before `ex7` (Tarjan box moved right after `ex7`); `ex9` includes False-Friend ($3$rd-largest rolling latency $\to$ `m14`/`m15`); algorithm spoiler removed from `ex12` + duplicate array added + clean bullet trace in Sol. 12; $L \ge 0$ and shrinking monotonicity (`\modlink{m13}`) in `ex14` / Sol. 14. |
| **`[M12]`** | Done | Sec. 6: disguised real-world symptoms table, spelled-out TLE explanation, "When NOT to Use It (False Friends)" `watchoutbox`. |
| **`[M13]`** | Done | Sec. 7: framing intro justifying $\Theta(N)$ stack space, $O(K)$ aux. vs. $O(N-K+1)$ output deque space, $(N-K+1)K \le NK$ brute-force window count, and 13-row table covering all patterns. |
| **`[M14]`** | Done | All 3 fixed figures (`fig:m11_histogram_expansion`, `fig:m11_cascading_pops`, `fig:m11_deque_sliding_window`) integrated verbatim from `stage3/diagrams.tex`. |
| **`[M15]`** | Done | Synced preamble with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\Needspace*{11\baselineskip}`, `\Needspace*{7\baselineskip}` in `notationbox`, `hyperref` after `tikz`, `\providecommand{\modlink}`, `\whybeat`, updated `lstset`), renamed Sec. 2 $\to$ `Main Topics`, Sec. 5 $\to$ `C++23 Implementations`, Sec. 8 Glossary subsections unnumbered `\subsection*`, airy 4–5 line paragraphs, zero stacked boxes. |
| **`[M16]`** | Done | All non-`sol:` labels prefixed `m11_`; `18` `\idxterm` entries; `8` `\modlink` targets (`m00b`, `m02`, `m06`, `m10`, `m13`, `m14`, `m15`, `m16`); Sec. 9 URLs wrapped in `\url{https://...}`. |
| **`[M17]`** | Done | Sec. 8 Glossary defines every required concept (*Extremum/Extrema*, *Sentinel*, *Potential Function*, *Lexicographical Order*, *Sliding Window*, *LIFO*, *Cartesian Tree*, *Domination*, *Horizontal Basin Layering*, etc.) and every symbol ($\Phi, \Delta\Phi$, $\text{left}_i, \text{right}_i, \text{count}_i$, $T[i], \text{span}[i]$, $[l, r]$ vs. $(L, R)$, $P[i]$, all Big-O bounds). |
| **`[M18]`** | Done | Rewrote `overviewbox` around the two paradoxes and added `$N \ge 1$` to `prereqbox`. |
| **`[E1]`** | Done | Sec. 3.6 (`sec:m11_trapping_water`), `fig:m11_trapping_water` verbatim, Ex. 4.3, Sec. 5.6 (`trap_rain_water`). |
| **`[E2]`** | Done | Sec. 3.7 (`sec:m11_2d_matrix`), $3 \times 4$ grid trace (area `6`), Sec. 5.5 (`maximal_rectangle_binary`). |
| **`[E3]`** | Done | Sec. 3.10 (`sec:m11_dp_opt`), trace on `[2, 5, 1, 4, 2], K=2 -> 5`, Ex. 4.5, Sec. 5.12 (`min_bounded_jump_cost`). |
| **`[E4]`** | Done | Sec. 3.11 (`sec:m11_cartesian`), `fig:m11_cartesian_spine` verbatim, Sec. 5.13 (`build_min_cartesian_tree`). |
| **`[E5]`** | Done | All 6 visually verified TikZ figures from `stage3/diagrams.tex` integrated verbatim (`fig:m11_histogram_expansion`, `fig:m11_deque_sliding_window`, `fig:m11_cascading_pops`, `fig:m11_trapping_water`, `fig:m11_prefix_deque`, `fig:m11_cartesian_spine`). |

---

## 3. Inventory of Newly Added / Changed Numerical Traces & Exercises (For Stage-4 Python Audit)

1. **Sec. 2.1 Example:** $A = [5, 2, 5, 7] \implies \text{NGE indices} = [3, 2, 3, -1]$ (both L-to-R and R-to-L traces), $\text{PGE indices} = [-1, 0, -1, -1]$.
2. **Sec. 2.2 Online Stock Span:** $P = [100, 80, 60, 70, 60, 75, 85] \implies \text{spans} = [1, 1, 1, 2, 1, 4, 6]$.
3. **Sec. 2.4 Plateau Proofs:** $H = [1, 4, 4, 1] \implies 8$; $H = [4, 5, 4] \implies 12$.
4. **Sec. 2.5 Sliding Window Max:** $A = [5, 4, 2, 1, 3], K = 3 \implies [5, 4, 3]$ (front expiry at $i=3, 4$ and back pruning at $i=4$).
5. **Sec. 3.3 Smallest Distinct Subsequence:** `"cbacdcbc" -> "acdb"` (`last_pos`: `a:2, b:6, c:7, d:4`).
6. **Sec. 3.4 Circular Next Greater Spans:** $A = [3, 1, 2] \implies [0, 1, 1]$.
7. **Sec. 3.5 Duplicate-Safe Line-of-Sight:** $H = [8, 5, 5, 10] \implies [2, 1, 1, 0]$; $H = [5, 5, 10] \implies [1, 1, 0]$.
8. **Sec. 3.6 Trapping Rain Water (Fig. 4):** $H = [4, 2, 0, 3, 2, 5] \implies \text{Layers } 2 + 2 + 1 + 4 = 9$.
9. **Sec. 3.7 2D Binary Matrix:** `[[1,0,1,1],[1,1,1,1],[0,1,1,1]]` $\implies$ rolling heights `[1,0,1,1] -> [2,1,2,2] -> [0,2,3,3]`, max area $= 6$.
10. **Sec. 3.8 Dual-Deque Variable Window:** $A = [10, 1, 2, 4, 7, 2], L = 5 \implies \text{best} = 4$ (`[2, 4, 7, 2]`).
11. **Sec. 3.9 Prefix Sums + Monotonic Deque (Fig. 5):** $A = [2, -1, 3, -2, 4], S = 4 \implies P = [0, 2, 1, 4, 2, 6]$, chords $0\to 3$ (len $3$), $2\to 5$ (len $3$), $4\to 5$ (len $1$), answer $= 1$.
12. **Sec. 3.10 Monotonic Queue DP:** `cost = [2, 5, 1, 4, 2], K = 2` $\implies dp = [2, 7, 3, 7, 5]$, answer $= 5$.
13. **Sec. 3.11 Min-Cartesian Tree (Fig. 6):** $A = [3, 1, 5, 2, 4] \implies$ root $1$, right spine $[1, 3, 4]$, left children $0$ under $1$ and $2$ under $3$, subtree of $3$ is $\{2, 3, 4\} = (1, 5)$.
14. **Ex. 4.1 (Plateau Histogram):** $H = [2, 1, 5, 5, 2, 3] \implies \text{max\_area} = 10$.
15. **Ex. 4.2 (Dual-Eviction Window):** $A = [6, 3, 2, 5, 1, 4], K = 3 \implies [6, 5, 5, 5]$.
16. **Ex. 4.3 (Trapping Rain Water):** $H = [3, 0, 1, 3, 0, 2] \implies 1 + 4 + 2 = 7$.
17. **Ex. 4.4 (Shortest Subarray $\ge S$):** $A = [1, 3, -2, 4, 2], S = 6 \implies P = [0, 1, 4, 2, 6, 8]$, answer $= 2$ (`[4, 2]`).
18. **Ex. 4.5 (Sliding-Window DP):** `cost = [1, -3, 4, 2, -5, 1], K = 2` $\implies dp = [1, -2, 2, 0, -5, -4]$, answer $= -4$.
19. **Ex. 4.6 (Guarded Lexicographical):** `remove_k_digits("1432219", 3) == "1219"`; `smallest_distinct_subsequence("cdadabcc") == "adbc"`.
20. **Ex. 4.7 (Signed Subarray Minimums):** $A = [4, -2, 3, -2] \implies \text{PLE} = [-1, -1, 1, -1]$, $\text{NLE} = [1, 3, 3, 4]$, signed sum $= -9 \equiv 999{,}999{,}998 \pmod{10^9 + 7}$.
21. **Changed Exercises:** `ex2` (indices on `[6, 2, 5, 4]`: NGE `[-1, 2, -1, -1]`, PGE `[-1, 0, 0, 2]`, NSE `[1, -1, 3, -1]`, PSE `[-1, -1, 1, 1]`), `ex4` (buggy `>=` on Pass 2 gives count `7`, sum `9`; both `>` gives count `5`, sum `7`; fixed gives count `6`, sum `8`), `ex5` (buggy missing flush on `[2, 4, 6]` returns `0` vs. true `8`), `ex12` (added duplicate test `[8, 5, 5, 10] -> [2, 1, 1, 0]`).

---

## 4. Exact Bullet Items for Pending `00.problem_solving_guide` Sync Queue (Phase E5.2)

*(Not applied directly to `00.problem_solving_guide.tex` or `learning_materials_editorial_review.md` per Stage-3B policy; queue these exact bullets for E5.2.)*

- **`m11` Signal Index — Trapping Rain Water (Horizontal Basin Layering):** Add symptom `"puddle / trapped water volume between uneven elevation bars"` $\to$ `"Sum horizontal water layers between taller enclosing walls ($L = \text{new\_top}, R = i$)"` $\to$ `Decreasing Monotonic Stack (Horizontal Basin Layering)` $\to$ `\modlink{m11}{Module~11}` (Sec. 3.6).
- **`m11` Signal Index — 2D Binary Matrix Maximal Rectangle:** Add symptom `"largest all-1s / clear rectangle inside an R x C binary grid"` $\to$ `"Accumulate rolling column heights per row and invoke 1D histogram solver in O(RC)"` $\to$ `2D Matrix to Histogram Reduction` $\to$ `\modlink{m11}{Module~11}` (Sec. 3.7).
- **`m11` Signal Index — Smallest Distinct Subsequence (Availability-Guarded Lexicographical Stack):** Add symptom `"lexicographically smallest subsequence keeping every distinct character once"` $\to$ `"Pop larger top char only when last_pos[top] > i and track in_stack"` $\to$ `Guarded Lexicographical Monotonic Stack` $\to$ `\modlink{m11}{Module~11}` (Sec. 3.3).
- **`m11` Signal Index — Prefix Sums + Monotonic Deque (Signed Subarray Sum $\ge S$ & Bounded-Length $[A, B]$ Max Sum):** Confirm/add symptom `"shortest subarray with sum >= S allowing negative numbers"` and `"maximum subarray sum with length in [A, B]"` $\to$ `Prefix Sums + Increasing Monotonic Deque` $\to$ `\modlink{m11}{Module~11}` (Sec. 3.9, contrasting plain two pointers in `\modlink{m13}{Module~13}`).
- **`m11` Signal Index — Sliding-Window DP Optimization ($O(NK) \to O(N)$):** Add symptom `"DP recurrence dp[i] = c(i) + min/max over trailing window [i - K, i - 1]"` $\to$ `Monotonic Queue DP Optimization` $\to$ `\modlink{m11}{Module~11}` (Sec. 3.10, bridging `\modlink{m06}{Module~06}`).
- **`m11` Signal Index — Linear-Time Min-Cartesian Tree:** Add symptom `"build min/max Cartesian tree (in-order = array order, heap property) in O(N)"` $\to$ `Increasing Monotonic Stack (Right-Spine Builder)` $\to$ `\modlink{m11}{Module~11}` (Sec. 3.11, bridging `\modlink{m15}{Module~15}` and `\modlink{m16}{Module~16}`).
- **`m11` False-Friends Disambiguation Table:** Add explicit False-Friend entry separating `sliding window min/max (Module 11)` from `sliding window K-th largest / median (Module 14 / Module 15)` and `second-greater element to the right`.
