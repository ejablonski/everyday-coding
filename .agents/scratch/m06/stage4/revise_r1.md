# Stage 4 Round-1 Revise Action List — Module 06 (`m06`, E2.5)

**Round-1 Verdicts:** `post-human`: `REVISE` | `post-scholar`: `REVISE` | `post-tech-visual`: `REVISE`  
**Stage 3A Re-Run Needed:** `NO` (all 18 C++23 listings and all 9 TikZ figures passed cleanly; all 7 items below are targeted prose/math/equation-wrapping fixes in `learning_materials/06.dynamic_programming.tex` for `revision-writer` Template S3-R).

---

## Mandatory Fixes (All 7 Must Be Resolved for Round 2)

1. **`[R1-1]` (`NEW-REGRESSION` — `post-human`, L498):**
   - **Issue:** Section 2.2 (House Robber), Instinct 1 claims *"on `[2, 3, 2]`, greedy grabs the `3` and wins"*; on a linear street, `2 + 2 = 4 > 3`, so greedy loses on `[2, 3, 2]`.
   - **Fix:** Contrast a street where greedy genuinely wins (e.g., `[1, 3, 1]`, where `3 > 1 + 1`) against `[2, 3, 2]` (or `[3, 4, 3]`) where greedy loses (`3 < 4`).

2. **`[R1-2]` (`NEW-REGRESSION` + `[VERIFY-IN-PYTHON]` — `post-human` & `post-scholar`, L2914):**
   - **Issue:** Section 6 (Disguised Problem B: CI Runner Batching) claims largest-first greedy fails on `[35, 35, 25, 25, 20, 20]` with limit `60`, but greedy packs `{35, 25}`, `{35, 25}`, `{20, 20}` into the optimal 3 launches.
   - **Fix:** Replace with `[30, 20, 20, 20, 15, 15]` (limit `60`): largest-first greedy / FFD packs `{30, 20}`, `{20, 20, 15}`, `{15}` (`3` launches), whereas optimal `{30, 15, 15}`, `{20, 20, 20}` uses `2` launches.

3. **`[R1-3]` (`NEW-REGRESSION` + `[VERIFY-IN-PYTHON]` — `post-scholar`, L1294 & L3187):**
   - **Issue:** Section 2.10 states `cuts[i] = min_{j < i, is_pal[j][i-1]} (cuts[j] + 1)` without a base case (`cuts[0] = 0` counts *pieces*, off by `+1` from cuts), and Solution Ex. 9.2 writes `cuts[i] = min cuts` while Ex. 9.2 asks for "fewest pieces".
   - **Fix:** At L1294, define `pieces[i]` with explicit base case `pieces[0] = 0` (and note `min_cuts = pieces[N] - 1` for $N \ge 1$, or explicitly show `cuts[0] = -1`); align Solution Ex. 9.2 (L3187) to `pieces[i]` with `pieces[0] = 0`.

4. **`[R1-4]` (`Clean-Slate Rewrite #6 / THIN-OR-DRY` — `post-human`, L1643–1669):**
   - **Issue:** Section 2.15 still bundles Solution Reconstruction, DP vs. Greedy, and Counting Modulo $M$ into a single 25-line grab-bag subsection, and Solution Reconstruction has no concrete trace.
   - **Fix:** Split Section 2.15 into three dedicated subsections (**Solution Reconstruction**, **DP vs. Greedy Showdown**, and **Counting Modulo $M$**), and add a concrete mini-trace of `parent`-pointer reconstruction (e.g., Coin Change `{1, 3, 4}`, `A = 6` walking `6 -> 3 -> 0` to recover `[3, 3]`) contrasted with table walk-back (e.g., LCS/Edit Distance).

5. **`[R1-5]` (`[B2d] / THIN-OR-DRY` — `post-human`, L1611–1622):**
   - **Issue:** The $O(3^N)$ Submask Enumeration DP block explains `sub = (sub - 1) & mask` and `min_partition_sessions` purely in abstract prose with no binary submask trace and no small task-partitioning trace.
   - **Fix:** Add a crisp binary trace of `(sub - 1) & mask` on `0b1011` (`1011 -> 1010 -> 1001 -> 1000 -> 0011 -> 0010 -> 0001`, 7 non-empty submasks) plus a quick 3-task walkthrough (`tasks = [3, 1, 3]`, `session_time = 4` $\to$ optimal `2` sessions: `{3, 1}` and `{3}`).

6. **`[R1-6]` (`NEW-REGRESSION` — `post-tech-visual`, L757–761 / Page 14):**
   - **Issue:** Single-line `Base:` display equation in the `2D Grid Minimum Path Sum` `formulabox` overflows past the right box border (`+cost[0][j]`).
   - **Fix:** Split across aligned lines (`align*`: `dp[0][0]` and `dp[i][0]` on line 1, `dp[0][j]` on line 2, `Interior` on line 3) so all math stays comfortably inside the box.

7. **`[R1-7]` (`NEW-REGRESSION` — `post-tech-visual`, L1141–1144 / Page 18):**
   - **Issue:** Wide `\texttt{...}` arguments inside `\begin{cases}` in the `Edit Distance Transition` `formulabox` push `if S_1[i - 1] = S_2[j - 1],` past the right box border.
   - **Fix:** Tighten interior spaces inside monospace indices (`dp[i-1][j]`, `dp[i][j-1]`, `dp[i-1][j-1]`) and/or wrap the `min(...)` branch onto two lines so both cases sit comfortably inside the box border.

---

## Reminder for Round-2 Verification
- Update `stage4/python_audit_summary.md` to include Python verification of `[R1-2]` (`[30, 20, 20, 20, 15, 15]` greedy 3 vs. optimal 2), `[R1-3]` (Palindrome `pieces[0] = 0` / `cuts[0] = -1` on `"aab"`), and `[R1-5]` (`0b1011` submasks & `tasks = [3, 1, 3]`, `session_time = 4`).
- Render PNGs for the edited `formulabox` pages (Pages ~14 & ~18) plus the expanded Submask & Solution Reconstruction pages for `post-tech-visual` Round 2!
