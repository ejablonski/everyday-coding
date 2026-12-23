# Stage 4 Round 1 Consolidated REVISE List — `m10` (`learning_materials/10.greedy_algorithms.tex`)

- **Date:** `2026-12-23`
- **Round 1 Verdicts:** `post-human: REVISE` (4 `[MAJOR]`), `post-scholar: REVISE` (3 `[MAJOR]`), `post-tech-visual: REVISE` (3 `[MAJOR]`). **Zero `[BLOCKER]`s; zero `[VERIFY-IN-PYTHON]` gaps; all 7 TikZ diagrams passed cleanly.**
- **Stage 3A Re-Run Needed?**
  - **`cpp-engineer`: YES (Tiny 1-line surgical update to Listing 5.4 only)** — Clamp `k = std::min(k, lengths.size())` inside `min_kary_merge_cost` (`[R1-1]`) so $K > N \ge 2$ merges all $N$ items in one $O(N)$ step without inserting $K - N$ unnecessary zeros, add a $K > N$ (e.g., $N = 3, K = 10^6$) unit test to `cpp_test_report.md`, and verify zero warnings under `-std=c++23 -Wall -Wextra -Werror`. Leave Listings 5.1–5.3 and 5.5–5.8 untouched.
  - **`diagram-artist`: NO** — All 7 rendered TikZ figures passed Round 1 visual sign-off with zero defects.
- **Target Agent for Round 2:** `cpp-engineer` (1-line Listing 5.4 update) $\to$ fresh Surgical Revision Writer (`revision-writer`, Template S3-R), followed by refreshed Stage-4 Python check (for any new prose example numbers) + after-PNG re-render + Round 2 3-Agent sign-off.

---

## Consolidated Action Items (8 Deduplicated Fixes)

### C++23 & Mathematical Rigor (`post-scholar`)
1. **`[R1-1]` $K$-ary Merging Complexity & $K > N$ Clamp (`Lines 857, 991, 1954–1959, 2316`):**
   - **Defect:** When $K > N \ge 2$, dummy-zero padding inserts $K - N$ zeros, taking $O((N+K)\log(N+K))$ time and $O(N+K)$ space instead of $O(N \log N)$ and $O(N)$. Also, Line 991 says "$O(N)$ merge iterations each perform $O(\log N)$ heap operations" rather than $\lceil(N-1)/(K-1)\rceil$ merges performing $O(N)$ *total* heap operations at $O(\log N)$ each.
   - **Fix:**
     - (`cpp-engineer` in `stage3/sec5_code.tex` Listing 5.4): Inside `min_kary_merge_cost`, after `if (lengths.size() <= 1) return 0;`, clamp `k = std::min(k, lengths.size());` (so $K \ge N$ merges all $N$ items in a single step in $O(N \log N)$ time and $O(N)$ space without padding $K - N$ zeros) and verify with a $K \gg N$ runtime test.
     - (`revision-writer` in `10.greedy_algorithms.tex`): Sync Listing 5.4 verbatim from updated `stage3/sec5_code.tex`, note in Sec 2.4 & Sec 5.4 that $K \ge N$ collapses all $N$ items in one merge (clamping $K \leftarrow \min(K, N)$), and update Line 991 to state that all $\lceil(N-1)/(K-1)\rceil$ merges perform $O(N)$ total heap operations at $O(\log N)$ each, yielding $O(N \log N)$ time and $O(N)$ space.

2. **`[R1-2]` Complete Two-Pointer Matching Uncrossing Proof (`Lines 1028–1032`):**
   - **Defect:** Case split only covers cases where $O^*$ matches task $D[i]$ to some worker $S[j']$, omitting the valid case where $O^*$ leaves $D[i]$ unmatched (e.g., $D = [1, 2], S = [3]$).
   - **Fix:** Add a concise third bullet: if $O^*$ leaves $D[i]$ unmatched, worker $S[j]$ cannot also be unused (otherwise adding $(D[i], S[j])$ beats $O^*$), so $O^*$ must pair $S[j]$ with some harder task $D[i']$ ($i' > i$); replacing $(D[i'], S[j])$ with $(D[i], S[j])$ preserves validity and match count.

3. **`[R1-3]` Sec 2.9 Complexity Justification, Bound-Variable Typo & Sec 3 Master Map Row (`Lines 1416–1487, 2303, 2323, 2328`):**
   - **Defect (`post-human` + `post-scholar` + `post-tech-visual`):** Section 2.9 omits any complexity justification for Smith's Rule, EDF, or `largest_concatenated_number` (despite Sec 7 claiming all bounds were justified in Sec 2–3); Line 1460 has bound-variable typo `$f(x) = a / (10^{|a|} - 1) = 0.\overline{a}$`; and Section 3's "Master Speedup Map Across All Nine Patterns" omits the Adjacent-Swap Comparators row.
   - **Fix:**
     - Fix Line 1460 to `$f(a) = a / (10^{|a|} - 1) = 0.\overline{a}$`.
     - Add a crisp closing complexity paragraph to Section 2.9 justifying $O(N \log N)$ time and $O(N)$ auxiliary space for Smith's Rule / EDF, and $O(N \log N \cdot D)$ time ($D$ = max digit length, constant for 32-bit `int`) and $O(N \cdot D)$ string-buffer space for `largest_concatenated_number`.
     - Add an **Adjacent-Swap Comparators** row ($O(N!)$ permutations $\to$ $O(N \log N)$ sort) to Section 3's Master Speedup Map (aligning the table count/heading cleanly).

### Teaching Depth, Trace Clarity & Consistency (`post-human`)
4. **`[R1-4]` Expand Interval Merging in Sec 2.2 & Sec 5.2 (`Lines 723–725, 1766`):**
   - **Defect (`THIN-OR-DRY`):** Interval Merging is compressed into 4 sentences in Sec 2.2 and omitted from Sec 5.2's "Reading the tricky lines", leaving out why touching half-open windows `[1,6)` and `[6,9)` coalesce via strict `>` (zero idle gap, opposite of room conflict) and why `std::max` is mandatory for nested intervals like `[2,4)` inside `[1,10)`.
   - **Fix:** Expand Interval Merging in Sec 2.2 with the concrete nested-interval counterexample (`[1,10)` + `[2,4)`: overwriting `merged.back().end = 4` would shrink the span!) and a crisp explanation of touching-union semantics, plus add a matching 1-sentence note for `merge_intervals` to Sec 5.2's whiteboard walkthrough (Line 1766).

5. **`[R1-5]` Complete Boat-Pairing Exchange Step & De-Spoil Exercise 5 (`Lines 1040–1058`):**
   - **Defect (`NEW-REGRESSION`):** Line 1045 skips why swapping heavier $w[m] \ge w[l]$ into $w[l]$'s old boat cannot sink it, and Line 1040 walks through the exact Exercise 5 input (`[1,2,3,4], L = 5`) 12 lines above Exercise 5, spoiling Part 1 verbatim.
   - **Fix:** Add the explicit step at Line 1045 ($w[p] \le w[r] \implies w[m] + w[p] \le w[m] + w[r] \le L$ if $w[l]$ shared a boat with $w[p]$, or $w[m] \le L$ if $w[l]$ rode solo), and change Line 1040's prose example to `[2, 3, 4, 5]` with limit $L = 7$ (naive adjacent `(2,3), (4), (5)` uses 3 boats vs. opposite pointers `(2,5), (3,4)` in 2 boats) so Exercise 5 tests `[1, 2, 3, 4], L = 5` cold. *(Round 2 Coordinator: add `[2,3,4,5], L = 7` to Python audit.)*

6. **`[R1-6]` Fix Hardcoded `(Listing~5.7)` Ref & "Three Edge Cases" Count (`Lines 832, 1356`):**
   - **Defect (`NEW-REGRESSION`):** Line 1356 writes `(Listing~5.7)` when flat `listings` captions print `Listing 7` (inside Section 5.7); Line 832's `watchoutbox` announces "Three edge cases" above a 2-bullet list.
   - **Fix:** Replace `(Listing~5.7)` at Line 1356 with `(Section~\ref{sec:m10_cpp_gas})`, and update Line 832 to `"Two edge-case traps"` (or split non-finite inputs and `0.0 / 0.0` into three clean bullets).

### Rendered PDF Visual Layout (`post-tech-visual`)
7. **`[R1-7]` Fix Page 1 Tight `overviewbox`-to-`Contents` Gap (`Lines 307–308`, Page 1):**
   - **Defect:** `\vspace{-6pt}` pulls the blue `Contents` heading within ~1–2 pt of `overviewbox`'s bottom border despite > 1 inch of open bottom margin below `Version History`.
   - **Fix:** Replace `\vspace{-6pt}` and `\linespread{0.96}` on Lines 307–308 with canonical `\vspace{2pt}` and `{\setlength{\parskip}{0pt}\small\tableofcontents}` (confirming `Version History` stays cleanly on Page 1).

8. **`[R1-8]` Fix Orphaned `\subsection{Fractional Knapsack}` on Page 11 (`Line 752`, Page 11):**
   - **Defect:** `2.3 Fractional Knapsack` banner sits alone at the bottom of Page 11 while its 4-row `notationbox` jumps to Page 12.
   - **Fix:** Add `\Needspace*{15\baselineskip}` immediately before `\subsection{Fractional Knapsack}` on Line 752 (leaving the canonical preamble untouched) so the banner and its `notationbox` stay cleanly together at the top of Page 12.
