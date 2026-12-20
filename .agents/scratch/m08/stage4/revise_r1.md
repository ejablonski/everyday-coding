# Stage 4 Round-1 Consolidated Revision Action List (`revise_r1.md`) — Module 08 (`m08`)

- **Date:** 2026-12-20
- **Round 1 Verdicts:** `post-human`: `REVISE` (5 `[MAJOR]`) | `post-scholar`: `REVISE` (6 `[MAJOR]`) | `post-tech-visual`: `REVISE` (2 `[MAJOR]`)
- **Zero `[BLOCKER]`s and zero C++23 code defects** (`cpp-engineer` does NOT need to re-run; all 9 Section 5 listings passed `post-tech-visual` cleanly).
- **Round-2 Specialist Dispatch:**
  1. **`diagram-artist` (Surgical 1-Figure Fix):** Fix `fig:m08_matrix_flatten` ONLY (`[R1-1]`), render & visually inspect PNG, and update `.agents/scratch/m08/stage3/diagrams.tex` + `diagram_report.md`.
  2. **`revision-writer` (Template S3-R):** Embed updated `fig:m08_matrix_flatten` verbatim and apply `[R1-2]` through `[R1-10]` cleanly to `learning_materials/08.binary_search.tex` (do NOT add a duplicate Version History date row—leave or refine the existing `2026-12-20` row).
  3. **Coordinator (Round 2 Python Audit):** Re-verify all suites PLUS `[R1-11]` (`ex3`, `ex6`, `ex13`, negative-weight `[3,3,-5,6,1]` counterexample, and Sec 3.3 `[1,2,3,10,20]` check).

---

## A. Surgical Diagram Fix (for `diagram-artist`)

- **`[R1-1]` (`post-tech-visual` NEW-REGRESSION — `fig:m08_matrix_flatten`, Lines 1185–1197, Page 18):**
  - **Issue:** In Figure 6's top-right panel (`O(1) Virtual Index Mapping`), line 3 of the top formula node (`c = mid mod N (offset inside row r)`) physically collides with and overlaps the top teal border (`y = 2.74`) of the `Mapping mid = 6 (N = 4):` card below it.
  - **Fix:** Shift the top formula node up slightly (e.g., `at (8.00, 4.08)` with tight `\\[1.5pt]`) and lower the teal mapping card slightly (e.g., `(8.00, 1.24) rectangle (14.90, 2.58)` with its inner node at `(8.18, 2.50)` and bottom summary line at `(8.00, 1.04)`), recompile standalone, render at 150 DPI, and visually inspect the PNG via `view_file` to confirm crisp vertical clearance with zero overlap. Update ONLY `fig:m08_matrix_flatten` inside `.agents/scratch/m08/stage3/diagrams.tex` and append a short Round-2 note to `diagram_report.md`.

---

## B. Surgical Prose, Math & Layout Fixes (for `revision-writer`)

- **`[R1-2]` (`post-human` + `post-scholar` `[M1]` — Section 1.2, Lines 384–385):**
  - **Issue:** Midpoint algebra still proves real-number fraction equality $L + \frac{R-L}{2} = \frac{L+R}{2}$ instead of the explicit $\lfloor \cdot \rfloor$ integer proof required by `[M1]`.
  - **Fix:** Write the explicit floor proof: because $L \in \mathbb{Z}$ slides cleanly across $\lfloor \cdot \rfloor$,
    $$L + \left\lfloor \frac{R - L}{2} \right\rfloor = \left\lfloor L + \frac{R - L}{2} \right\rfloor = \left\lfloor \frac{L + R}{2} \right\rfloor,$$
    and state explicitly that for $0 \le L \le R$, C++ integer division `/` matches $\lfloor \cdot \rfloor$ on both sides (whereas for negative ranges, C++ `/` truncates toward zero, which is why `std::midpoint` matters).

- **`[R1-3]` (`post-scholar` NEW-REGRESSION — Section 2.3 `watchoutbox`, Line 750):**
  - **Issue:** Claims `[5, -10, 5]` "breaks greedy packing monotonicity", whereas `[5, -10, 5]` breaks the $[\max, \sum]$ bracket ($5 > 0$) and greedy validity while greedy's `can_partition` stays monotonic on it.
  - **Fix:** Replace with a true non-monotonic greedy counterexample (or pair it with the bracket failure): on `[3, 3, -5, 6, 1]` with $k = 2$, greedy packing **succeeds** at limit $5$ (`[3]`, `[3, -5, 6, 1]` = 2 parts $\implies \texttt{True}$) yet **fails** at larger limit $6$ (`[3, 3, -5]`, `[6]`, `[1]` = 3 parts $\implies \texttt{False}$) — a literal `T -> F` monotonicity violation!

- **`[R1-4]` (`post-human` NEW-REGRESSION + `THIN-OR-DRY` `[M5]`/`[E2]` — Section 2.5 Unimodal & Ternary Search, Lines 1043–1054):**
  - **Issue:** (a) Drops unexplained calculus notation ($f'(x^*) = 0$, "discrete derivative sign"), undefined $\sqrt{\epsilon_{\text{mach}}} \approx 10^{-8}$, and "full ULP precision" *before* ULP is derived in Section 2.6; (b) compresses Unimodal Optimization & Continuous Ternary Search into two dense bullets with no motivating hook, no failed 1-probe attempt showing why a single midpoint fails on a U-shaped bowl, and no justification for why $f(2) = f(4) = 2$ safely discards an outer third.
  - **Fix:** Expand Unimodal Optimization & Ternary Search into airy whiteboard prose right inside Section 2.5:
    1. Open with a quick `\painbeat` -> `\ahabeat` arc: why does a single midpoint probe fail on a U-shaped cost bowl? (Measuring one height $f(\text{mid}) = 10$ tells you nothing about whether you're on the downhill slope or the uphill slope — you need **two** probes to sense direction: adjacent `f(mid)` vs.\ `f(mid + 1)` on integers, and two interior trisection points `m1, m2` on reals!)
    2. Explain in 1 clear sentence why the tie $f(m_1) = f(m_2)$ (such as $f(2) = f(4) = 2$ on $(x-3)^2 + 1$) traps the unique minimum strictly inside $(m_1, m_2)$, making discarding either outer third safe.
    3. Replace $f'(x^*) = 0$, "discrete derivative sign", and $\sqrt{\epsilon_{\text{mach}}}$ with plain English: call the integer check "adjacent slope comparison ($f(\text{mid}) < f(\text{mid}+1)$)", and explain the smooth-valley precision floor plainly: near a flat-bottomed valley like $(x - 3)^2$, nudging $x$ by $\delta \approx 10^{-8}$ shifts $f(x)$ by only $\delta^2 \approx 10^{-16}$, smaller than `double`'s 15--17 decimal digits of resolution (derived in Section 2.6), so $f(m_1)$ and $f(m_2)$ round identically.

- **`[R1-5]` (`post-scholar` NEW-REGRESSION — Section 3.1, Line 1286):**
  - **Issue:** Claims "$\le 60$ for 64-bit integers", which is false for full signed `std::int64_t` ($[0, 2^{63}-1]$ takes up to $63$ iterations; $[-2^{63}, 2^{63}-1]$ takes up to $64$).
  - **Fix:** Change to "$\le 64$ for full 64-bit integers (or $\le 60$ for ranges up to $10^{18}$)".

- **`[R1-6]` (`post-human` `THIN-OR-DRY` `[B3]` — Section 3.3 Max-Min Greedy Placement, Lines 1336–1344):**
  - **Issue:** Compressed into 3 short paragraphs with no failed naive attempt and no concrete mini-check, feeling noticeably thinner than sibling Sections 3.2, 3.5, and 3.6.
  - **Fix:** Add a brief `\painbeat` counterexample showing why picking evenly spaced indices fails on clustered mileposts (e.g., sorted positions `[1, 2, 3, 10, 20]`, $C = 3$: indices `0, 2, 4` pick `1, 3, 20` with minimum gap `2`, whereas placing at `1, 10, 20` achieves gap `9`), followed by `\ahabeat` (flip to yes/no `can_place(D)` + greedy left-to-right placement proof) and a quick concrete check of `can_place(9)` (`1, 10, 20` $\implies 3$ items, `T`) vs.\ `can_place(10)` (`1, 11` unavailable $\implies$ only `1, 20`, $2 < 3$, `F`).

- **`[R1-7]` (`post-scholar` NEW-REGRESSION — Section 3.5 Parametric Ratio Preconditions & Bracket, Lines 1360 & 1371):**
  - **Issue:** States only $w_i > 0$ (no $v_i \ge 0$ or $1 \le K \le N$ precondition), yet Line 1371 hardcodes bracket $[0,\; \max_i(v_i / w_i)]$, which fails if negative profits $v_i < 0$ push the optimal ratio below $0$.
  - **Fix:** State explicit preconditions $1 \le K \le N$ and $w_i > 0$ on Line 1360, AND widen the universal bracket on Line 1371 to $[\min_i(v_i / w_i),\; \max_i(v_i / w_i)]$ (noting that when all $v_i \ge 0$, `0.0` is a convenient safe lower bound).

- **`[R1-8]` (`post-human` NEW-REGRESSION — Prose-to-Code Bridge for `TTTFFF` Continuous BS, Lines 1371, 1468–1477, 1924–1953):**
  - **Issue:** Section 3.5 and Example 4.6 run `TTTFFF` continuous maximization (`T -> L = mid`, `F -> R = mid`), whereas Section 5.8 provides `continuous_first_true` (`FFFTTT`: `T -> R = mid`, `F -> L = mid`) without warning; passing Example 4.6's `P(lambda)` directly into Listing 8 silently returns `0.0` instead of `5.5`.
  - **Fix:** Add a clear 1--2 sentence bridge in Section 3.5 / Example 4.6 AND in Section 5.8's intro explicitly stating that for `TTTFFF` continuous maximization you either negate the predicate (`!P(lambda)`) when passing it to `continuous_first_true` (exact Section 1.3 `!P` duality—no `- 1` needed on the continuum!) or swap the two update lines (`if (P(mid)) left = mid; else right = mid;`).

- **`[R1-9]` (`post-scholar` NEW-REGRESSION — Solution 11(2) Division-by-Zero Singularity at $d = 0$, Line 2322):**
  - **Issue:** Searches beam length over $[0, \max L_i]$ with check $\sum \lfloor L_i / d \rfloor \ge K$ without noting $d = 0$ causes division by zero if evaluated (e.g., via Pattern 4's post-loop `P(L)` check).
  - **Fix:** State explicitly in Solution 11(2) that $d = 0$ is the "impossible" sentinel ($P(0) \equiv \text{true}$ by convention, never divided by inside `while (L < R)` because `std::midpoint(R, L) >= 1` whenever $R \ge 1$), and that $\sum \lfloor L_i / d \rfloor \ge K$ is evaluated only for $d \ge 1$.

- **`[R1-10]` (`post-tech-visual` `[M11]`/`[M12]` — Orphan Lead-In & 3 Stacked Boxes, Lines 743–755, 907–909, 1110–1112):**
  - **Issue:** On Page 11, Line 743 (*"Before you fall in love with Binary Search on the Answer..."*) is stranded as an orphan lead-in at the page bottom while its `watchoutbox` breaks to Page 12; additionally, three inline `tryitbox` drills (`ex4` at L755, `ex6` at L909, `ex8` at L1112) sit directly after a `watchoutbox`/`formulabox` with zero intervening prose.
  - **Fix:** Place `\Needspace*{10\baselineskip}` immediately before Line 743 so the lead-in stays attached to its `watchoutbox`, and add 1--2 brief, warm transitional sentences directly before `\begin{tryitbox}` at Lines 755 (`ex4`), 909 (`ex6`), and 1112 (`ex8`) so zero boxes stack back-to-back.

---

## C. Stage-4 Round-2 Python Audit Expansion (Coordinator)

- **`[R1-11]` (`post-scholar` `[VERIFY-IN-PYTHON]`):** Expand the Round-2 Python audit script & `stage4/python_audit_summary.md` to explicitly verify:
  - `ex3` (`[2, 4, 4, 4, 7]` `[0, 5)` `lb(4)=1`, `ub(4)=4`, `count=3`, `lb(5)=4`, `lb(9)=5`)
  - `ex6` (`[4, 5, 6, 7, 0, 1, 2]` rotated-min trace -> index `4`, value `0`)
  - `ex13` (`double` rounding of `10**17 + 1 -> 10**17` and 32-bit int overflow `2e9 + 1e9 - 1 = 2,999,999,999 > 2**31 - 1`)
  - Revised `[R1-3]` negative-weight non-monotonic greedy counterexample `[3, 3, -5, 6, 1]`, $k = 2$ (limit `5` -> 2 parts True, limit `6` -> 3 parts False)
  - New `[R1-6]` Section 3.3 clustered mileposts check `[1, 2, 3, 10, 20]`, $C = 3$ (`can_place(9) == True`, `can_place(10) == False`)
