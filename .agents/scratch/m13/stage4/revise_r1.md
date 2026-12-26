# Stage-4 Round-1 Consolidated Revision List — `m13` (`learning_materials/13.two_pointers_and_sliding_window.tex`)

**Round-1 Verdicts:**
- `post-human`: **PASS** (zero `[BLOCKER]`, `[MAJOR]`, `NEW-REGRESSION`, or `THIN-OR-DRY` findings)
- `post-scholar`: **REVISE** (`3 [MAJOR]` surgical math/precision items + expand Round-2 Python audit coverage)
- `post-tech-visual`: **REVISE** (`4 [MAJOR]` surgical layout/rhythm items; C++23 & `SKILL.md` hygiene 100% clean)
- **Phase E3 `--book` Check:** `complete_study_guide.pdf` compiled with **`0` errors** (`1` pre-existing multiply-defined label warning strictly between Phase E4 modules `15.trees_and_bsts.tex` and `17.computational_geometry.tex`; zero collisions from `m13`).

**Stage-3A Re-Run Needed:** **NO** (all 5 Section 5 listings and all 7 TikZ diagrams passed Round 1 with zero defects). Launch fresh **`revision-writer` (Template S3-R)** only.

---

## Binding Surgical Fixes (`[R1-1]`–`[R1-7]`)

1. **`[R1-1]` (`post-scholar` `[B4]`/`NEW-REGRESSION`, Exercise 9 Snippet B & Sol. 9):**
   - *Issue:* Raw `left = last_plus_one[byte];` already fails on length-$3$ `"aab"` (because unseen `'b'` has `last_plus_one['b'] == 0`), contradicting Sol. 9's claim that `"abba"` (length $4$) is the smallest failing input.
   - *Fix:* Guard Snippet B with `if (last_plus_one[byte] > 0) left = last_plus_one[byte];` so `"abba"` (length $4$) is genuinely the smallest failing input (over all strings of length $\le 4$!). Update Sol. 9's explanation cleanly to note that checking `> 0` only skips unseen letters and still jumps backward on stale already-evicted letters like `'a'` in `"abba"`. *(Note: Coordinator will also verify Ex. 9 exhaustively + add Ex. 3, Ex. 4.6, Ex. 10, and `fig:m13_variable_window` to `stage4/python_audit_summary.md` in Round 2.)*
2. **`[R1-2]` (`post-scholar` `[M7]`/`NEW-REGRESSION`, Section 8 Glossary $\mu, \lambda, d, t$ entry):**
   - *Issue:* Glossary pairs $\mu \ge 0$ with `meeting tick $t = \lceil \mu / \lambda \rceil \cdot \lambda$` without qualifying $\mu = 0$ (where $t = \lambda$, not $0$).
   - *Fix:* Change to `meeting tick $t = \lceil \mu / \lambda \rceil \cdot \lambda$ for $\mu \ge 1$ ($t = \lambda$ when $\mu = 0$)`, matching Section 2.7, Sol. 5, and Sol. 13.
3. **`[R1-3]` (`post-scholar` `[M15]`/`NEW-REGRESSION`, Solution 14 Part 3):**
   - *Issue:* Sol. 14(3) omits the $A[R] \ge P$ reset present in Section 3.2 and Listing 5.4, which breaks when a single element $A[R] \ge P$ makes $\lfloor (P - 1) / A[R] \rfloor = 0 < 1 = \text{prod}$.
   - *Fix:* Update Sol. 14(3) to state: *"if $A[R] \ge P$, reset $\text{prod} = 1, L = R + 1$; otherwise shrink $L$ while $L < R$ and $\text{prod} > \lfloor (P - 1) / A[R] \rfloor$, multiply $\text{prod} \mathrel{*}= A[R]$, and add $R + 1 - L$"*.
4. **`[R1-4]` (`post-tech-visual` `[M4]`, `fig:m13_fixed_window` float drift on Page 21):**
   - *Issue:* `fig:m13_fixed_window` (Section 3.1) floated past the Section 3.2 heading to the top of Page 21, bisecting Section 3.2 mid-sentence.
   - *Fix:* Keep `fig:m13_fixed_window` strictly inside Section 3.1 (e.g., move it earlier in Section 3.1 right after Complementary Windows or insert `\clearpage` cleanly before `\subsection{Variable-Size Windows...}`) and confirm in Round-2 PNG inspection that it stays inside Section 3.1.
5. **`[R1-5]` (`post-tech-visual` `NEW-REGRESSION`, Line 1186, Page 22):**
   - *Issue:* Item 2 (*The Non-Shrinking (High-Water-Mark) Window*) renders as one unbroken 13-line (~175-word) wall.
   - *Fix:* Split into three crisp 4–5 line paragraphs inside the `\item` using `\par` (setup + shortcut, stale `max_freq` justification + `"AABCAA"` trace, and `\breaksbeat` boundary warning).
6. **`[R1-6]` (`post-tech-visual` `NEW-REGRESSION`, Lines 1397–1400, Page 26):**
   - *Issue:* The 2-line colon-ending lead-in paragraph for the Section 3.5 comparison table is orphaned at the bottom of Page 26 while the table lands on Page 27.
   - *Fix:* Add `\Needspace*{11\baselineskip}` immediately before that lead-in paragraph so it stays attached to the table.
7. **`[R1-7]` (`post-tech-visual` `NEW-REGRESSION`, Exercise 9 Snippet B & C comments on Page 50):**
   - *Issue:* Comments in Snippets B and C wrap bare fragments (`1):`, `a.size() - 1):`) onto un-prefixed continuation lines inside the narrowed `tryitbox` listing.
   - *Fix:* Shorten both comments (e.g., `// Snippet B (Unique substring, last_plus_one[b] = idx + 1):` and `// Snippet C (Dutch Flag, std::size_t high = a.size() - 1):`) so every line fits cleanly with zero wrap.

---

## Preservation Rules for `revision-writer`
- Do **not** alter any of the 5 verified Section 5 `lstlisting` blocks (`sec5_code.tex`), any of the 7 TikZ `figure` bodies (`diagrams.tex`), or any untouched prose already approved by `post-human`.
- Keep the existing `2026-12-26` Version History row (do not add a duplicate date row).
- Append a concise `## Round-1 Revision Notes` section to `.agents/scratch/m13/stage3/writer_handoff.md` confirming `[R1-1]`–`[R1-7]`.
