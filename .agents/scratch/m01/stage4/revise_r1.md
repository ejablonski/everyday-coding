# Stage 4 Round-1 Consolidated Revision List (`revise_r1.md`) — `m01`

**Round-1 Verdicts:**
- `post-human`: **`VERDICT: REVISE`** (2 `[MAJOR]` items)
- `post-scholar`: **`VERDICT: PASS`** (0 defects)
- `post-tech-visual`: **`VERDICT: PASS`** (0 defects)

**No C++23 or TikZ diagram changes needed** (`cpp-engineer` and `diagram-artist` do NOT need to re-run). Only a surgical `revision-writer` pass is required for these **2** items:

1. **`[R1-1]` Expand Sections 3.2, 3.3, and 3.5 (`[B2]`, `THIN-OR-DRY` — Lines 1422–1438 & 1568–1574):**
   - **Issue:** While Section 3.4 (Visible Sticks / Unsigned Stirling 1st Kind) is a full whiteboard arc, Sections 3.2, 3.3, and 3.5 are 2–3 sentence stubs under full `\subsection` banners that merely restate Section 2 formulas in `dp[...]` notation (and Section 3.3 omits the full $S(n, k)$ base cases), without showing how to adapt each DP pattern when closed forms break.
   - **Fix:** Expand each of Sections 3.2, 3.3, and 3.5 into a crisp, engaging whiteboard mini-arc (broken into airy 4–5 line paragraphs) showing:
     - **Sec 3.2 (Include / Exclude — Subset & Selection DP):** Show a concrete small DP table/trace AND a constrained variant where the closed form $\binom{n}{k}$ breaks (e.g., selecting $k$ items with no two adjacent, or counting subsets of a tiny array like `[2, 3, 5]` that reach target sum $5$ — showing how adding one extra state dimension turns Pascal's 2-branch choice into a general Combinatorial DP).
     - **Sec 3.3 (Assigning Elements to Groups — Partition & Stirling DP):** List the complete base cases explicitly ($dp[0][0] = 1$, $dp[n][0] = 0$ for $n > 0$, $dp[0][k] = 0$ for $k > 0$, $dp[n][k] = 0$ for $k > n$), walk through a tiny $n = 3$ table fill showing $dp[3][2] = 2 \cdot dp[2][2] + dp[2][1] = 3$, and briefly note how the DP adapts when a closed form breaks (e.g., capping each group at size $\le m$ or tracking labeled bins).
     - **Sec 3.5 (Split-at-Pivot / Catalan Interval DP):** Walk through a tiny concrete trace ($n = 3$: $dp[3] = dp[0]dp[2] + dp[1]dp[1] + dp[2]dp[0] = 2 + 1 + 2 = 5$) AND show how the DP structure survives when the closed form $\frac{1}{n+1}\binom{2n}{n}$ breaks (e.g., adding a maximum-height/depth dimension $dp[n][h]$ for bounded-height BSTs, or forbidden root keys).

2. **`[R1-2]` Eliminate Example 4.2(b) vs. Exercise 12(2) Duplication (`NEW-REGRESSION` — Lines 1612–1627 & 2434–2440):**
   - **Issue:** Example 4.2(b) and Practice Sheet Exercise 12(2) ask the exact same Secret Santa question (5 coworkers, exactly 1 self-match, $\binom{5}{1} D_4 = 45$), spoiling the cold-start practice drill.
   - **Fix:** Keep Exercise 12(2) untouched as the cold-start Secret Santa drill, and change Example 4.2(b) to a distinct scenario and parameters — e.g., **6 configuration files / servers** where **exactly 2** land on their original host and the other 4 are deranged: $\binom{6}{2} D_4 = 15 \times 9 = 135$ (leaving Example 4.2(a)'s $D_4 = 9$ PIE derivation intact, and making sure every number is crystal clear for Round-2 Python auditing).
