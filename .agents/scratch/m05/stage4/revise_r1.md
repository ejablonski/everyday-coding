# Stage 4 Round 1 Consolidated REVISE List — Module 05 (`m05`)

- **Target File:** `learning_materials/05.recursion_and_backtracking.tex`
- **Round 1 Verdicts:** `post-human: REVISE` | `post-scholar: REVISE` | `post-tech-visual: REVISE`
- **C++23 / Diagram Re-Run Needed:** **NO** (all 14 C++23 listings and all 7 rendered figures passed 100% cleanly; all 5 items below are surgical prose/table revisions for `revision-writer`, Template S3-R).

---

## Required Fixes (Must Address Every Item)

1. **`[R1-1]` Fix Stale Hardcoded Listing & Line Numbers (`NEW-REGRESSION` — all 3 auditors):**
   - **Line 948:** Change `Listing~4c` to `Listing~7 in Section~5.4` (matching `unique_permutations_iter`).
   - **Line 1028:** Change `Listing~7` to `Listing~11 in Section~5.7` (matching `palindrome_partitions`).
   - **Line 1685:** Replace brittle `line~26` with a statement-level description (e.g., *"the restoration statement right before `return found;` still restores `\texttt{board[r][c] = saved}`"*)—or `line~31`.
   - **Sweep:** Check every other `Listing~` or `line~` reference in `05.recursion_and_backtracking.tex` to guarantee zero stale numbers remain.

2. **`[R1-2]` Deepen Section 3.7: Prefix-Slice String Partitioning (`THIN-OR-DRY` / `[M5]` — `post-human`):**
   - **Lines 1023–1029:** Expand beyond the 4-sentence summary with a crisp failed-naive contrast (why enumerating all $2^{n-1}$ cut bitmasks and validating segments afterward wastes exponential work on invalid prefixes) and a brief whiteboard mini-walkthrough of prefix-cut choices (e.g., splitting `"aab"` or bounded IPv4 octets) before pointing to `palindrome_partitions` in Section 5.7.

3. **`[R1-3]` Deepen Section 3.8: 2D Grid Backtracking & Early-Exit Search (`THIN-OR-DRY` / `[M5]` — `post-human`):**
   - **Lines 1031–1039:** Expand with a concrete $2 \times 3$ grid mini-trace showing in-place `'\0'` mark, 4-neighbor exploration, `bool` early-exit unwind when the target word is matched, and `board[r][c] = saved` restoration on rollback.
   - Add a crisp 2–3 sentence explanation of *why* `(r / 3) * 3 + (c / 3)` maps any $9 \times 9$ Sudoku cell `(r, c)` to box `0..8` (with a quick numeric check, e.g., `(4, 7) -> 1 * 3 + 2 = 5`).

4. **`[R1-4]` Give Fail-Fast Variable Ordering & MRV Its Own Subsection (`THIN-OR-DRY` / `[E2]` — `post-human`):**
   - **Line 1121:** Lift the 2-sentence postscript at the end of Section 3.9 into its own concise `\subsection{Fail-Fast Variable Ordering and MRV}` (Section 3.10) with a concrete numeric comparison showing *why* branching on a 1-option or dead-end cell before a 5-option cell avoids repeating the same failure $5\times$, and connecting it directly to why descending sort in $K$-Buckets is the exact same fail-fast principle.

5. **`[R1-5]` Fix Section 7 Complexity Bounds for N-Queens & Branch-and-Bound (`[M9]` & `NEW-REGRESSION` — `post-scholar`):**
   - **Lines 1915 & 1936 (N-Queens):** Update `$O(n!)$ worst` to `$O(n \cdot n!)$ worst` (justifying $n$ column checks per node across up to $n!$ column-unique placements, plus $O(n^2)$ per materialized output board).
   - **Line 1935 (Branch-and-Bound Assignment):** Update Space from `$O(n^2)$` to `$O(n)$` (matching auxiliary-only working space on Line 1907 and `min_assignment_cost`'s `suffix_min`, `used_col`, and call stack—excluding the read-only input matrix) and Time from `$O(n!)$ worst` to `$O(n \cdot n!)$ worst`.

---

## Guardrails for `revision-writer`
- Keep all paragraphs to airy **4–5 rendered PDF lines (~60–80 words)** and zero box stacking.
- Preserve all 14 verified Section 5 listings and all 7 figures untouched.
- Maintain zero interactivity wording, zero platform names, clean `\idxterm` (within 10–20 budget), and keep the existing single `2026-12-14` Version History row (do not add a duplicate date row).
- Append a short `## Round-1 Revision Notes` section to `.agents/scratch/m05/stage3/writer_handoff.md` confirming every `[R1-1]`–`[R1-5]` item addressed (and listing any new numeric checks for Stage 4 Round 2 Python verification).
