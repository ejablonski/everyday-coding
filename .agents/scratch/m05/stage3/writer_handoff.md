# Stage 3B Writer Handoff — Module 05 (`m05`)

- **Target File:** `learning_materials/05.recursion_and_backtracking.tex`
- **Date:** `2026-12-14`
- **Verbatim Embeds:** All 14 standalone C++23 listings from `.agents/scratch/m05/stage3/sec5_code.tex` and all 5 figures from `.agents/scratch/m05/stage3/diagrams.tex` embedded verbatim (plus existing `fig:m05_call_stack` and `fig:m05_fib_tree` preserved with `m05_`-prefixed labels).
- **Index Hygiene:** Exactly **18** Title Case singular, `makeindex`-safe `\idxterm{...}` entries. Zero interactivity wording, zero platform names, zero raw Markdown.

---

## 1. Clean-Slate Rewritten Sections (Charter Rule 5)

1. **Front Matter `overviewbox`:** Rewritten into a warm, curiosity-driven 3-sentence hook; `prereqbox` upgraded with $0 \le k \le n$ precondition on $\binom{n}{k}$, edge-depth $d$ vs. peak live stack frames $d + 1$ clarity, and `\modlink` references.
2. **Section 1 (1.1–1.4):** Rewritten around the dark-theater row-number mystery, upward push / downward unwind alignment with `fig:m05_call_stack`, **Recursive Leap of Faith & Pre- vs. Post-Order Work**, mathematically sound **Three Laws**, **Tail Recursion & Induction–Recursion Duality**, and `fib(5)` vs. `fib(50)` exponential shock with $T(n) = 2F_{n+1} - 1$.
3. **Section 2 (2.1–2.4):** Rewritten around a physical chalk-and-maze mental model, shared mutable buffer rationale, preorder vs. leaf recording, the **4 Blank-Sheet Design Questions** (Include/Exclude vs. `for`-loop), **Branch-and-Bound** with full 3-worker cost matrix trace + `fig:m05_bnb_tree` + admissible lower-bound criterion, and blank-sheet inner monologue + sufficiency proof for Generate Parentheses + `fig:m05_parens_tree`.
4. **Section 3 (3.1–3.9):** Scrapped legacy compressed 3.1; expanded into 9 dedicated whiteboard subsections: Why Early Pruning Wins, Subsets (`fig:m05_subsets_tree`), Combinations (with tail bound lifted from Section 5), Permutations (`used[]` vs. swaps vs. `std::ranges::next_permutation`), Duplicate Skipping (multiset counts, double-negative `!used[i - 1]` unpack, canonical-representative proof, Python-verified node counts, zero box stacking), Combination Sum & $K$-Equal-Bucket Partitioning, Prefix-Slice String Partitioning, 2D Grid Backtracking & Early-Exit Search (+ Sudoku box formula), and N-Queens (`fig:m05_nqueens_diags`) & Fail-Fast / MRV Ordering.
5. **Section 4 (Examples 4.1–4.6):** Scrapped redundant `factorial(4)` and dry bullets; replaced with 6 whiteboard traces (`combinations(4, 2)` tail pruning, Generate Parentheses $n = 3$ with explicit Catalan arithmetic & rollback trace, Subsets `[1, 2]` dual-tree bridge, Permutations `[1, 2, 3]` all 3 branches, 4-Queens with mini $4 \times 4$ boards + `fig:m05_nqueens_tree`, and Palindrome Partitioning on `"aab"`).
6. **Section 5 (5.1–5.10):** Lifted derivations into Section 3; embedded all 14 verified listings verbatim with human "reading the code" walkthroughs, Choose/Explore/Undo highlights, C++23 safety notes, and the Bitmask-State Handoff (`[E3]`) to `\modlink{m12}{Module~12}`.
7. **Section 6:** Added Optimization to Step 1, added 3 Cold-Problem Triage inner monologues, qualified $2^{100}$ at $10^9$ ops/sec, glossed Meet-in-the-Middle, and reframed the lookup table Column 1 to "Underlying Structure You Notice."

---

## 2. Checklist Traceability (`[B1]`–`[B3]`, `[M1]`–`[M12]`, `[E1]`–`[E4]`)

| ID | Status | Implementation Summary |
| :--- | :--- | :--- |
| **`[B1]`** | Done | Bridged Include/Exclude (leaf recording) and `start`-index `for`-loop (preorder recording) on `[1, 2]` in Section 3.2, `fig:m05_subsets_tree`, and Example 4.3 before Section 5.3. |
| **`[B2]`** | Done | Inlined self-contained snake\_case snippets in Exercises 4 (`backtrack_subsets`) and 6 (`backtrack_queens`), and unified all exercise/solution names and types (`std::vector<char>`, `solve_n_queens`). |
| **`[B3]`** | Done | Embedded 1D `queen_col` `solve_n_queens` (Listing 10, Section 5.10), making Section 7's $O(n)$ auxiliary working space claim literally true (and explicitly noting $O(n^2)$ for in-place board mutation and per-output board materialization). |
| **`[M1]`** | Done | Aligned Section 1.1 push/unwind directions with `fig:m05_call_stack`; unified edge-depth $d$ vs. peak live frames $d + 1$ across `prereqbox`, Section 1 notation, Fig. 1, and Ex. 1/Sol. 1; tightened Three Laws; defined $\Theta(\cdot)$, $\phi \approx 1.618$, and $T(n) = 2F_{n+1} - 1$ ($T(4) = 9$). |
| **`[M2]`** | Done | Rewrote Section 2.1 around the chalk-and-maze model; added preorder vs. leaf-recording note in 2.2; expanded 2.3 with the 3-worker Branch-and-Bound trace (`W0:[4,7,12], W1:[6,5,2], W2:[3,5,5]`), `fig:m05_bnb_tree`, and admissible lower-bound `watchoutbox`; added blank-sheet discovery + sufficiency proof + $C_0 = 1$ in 2.4. |
| **`[M3]`** | Done | Dedicated subsections in Section 3 for Subsets, Combinations (`i <= n - need + 1` derived in 3.3), Permutations (`used[]`, swaps, `next_permutation`), and N-Queens (`r - c + n - 1`, `r + c`, `fig:m05_nqueens_diags` in 3.9); cleaned Section 3 notation box and table widths. |
| **`[M4]`** | Done | Unpacked `!used[i - 1]` double negative, showed $3!/2! = 6/2 = 3$, added multiset counts ($\prod_j (m_j+1)$ and $\frac{n!}{\prod_j m_j!}$), canonical-representative proof, and Python-verified node counts (`[1,1,2]`: **9 vs. 12**; `[1,1,1,1]`: **5 vs. 23**). Broke `formulabox`/`watchoutbox`/`tryitbox` stack with mentor prose. |
| **`[M5]`** | Done | Taught and embedded verified C++23 code for `std::ranges::next_permutation` (3.4 / 5.4), Combination Sum & $K$-Equal-Bucket Partitioning (3.6 / 5.6), Prefix-Slice Palindrome Partitioning with `std::string_view` (3.7 / 5.7), 2D Grid Word Search with mark-restore + `bool` early exit + Sudoku box formula (3.8 / 5.8), and Branch-and-Bound (2.3 / 5.9). |
| **`[M6]`** | Done | Replaced `factorial(4)` with `combinations(4, 2)` tail-pruning trace; added explicit $C_3 = 5$ arithmetic & rollback trace (Ex. 4.2), dual-tree bridge (Ex. 4.3), all 3 branches (Ex. 4.4), mini $4 \times 4$ boards (Ex. 4.5), and `"aab"` palindrome partitioning trace (Ex. 4.6). |
| **`[M7]`** | Done | Embedded all 14 verified listings from `stage3/sec5_code.tex` verbatim (`<cstddef>`, `2 * static_cast<std::size_t>(n)`, `current.reserve(...)`, by-value `std::vector<int>` comments, `std::vector<char>`, `std::int64_t` overflow-safe `combinations`). |
| **`[M8]`** | Done | Added Optimization to Step 1, 3 Cold-Problem Triage inner monologues, qualified $2^{100}$ at $10^9$ ops/sec, glossed Meet-in-the-Middle, and reframed Column 1 to "Underlying Structure You Notice." |
| **`[M9]`** | Done | Explained output-copy factor ($n$ or $k$) and justified every canonical bound ($O(1 + k \cdot \binom{n}{k})$, $O(n \cdot n!)$, $O(n \cdot C_n)$, N-Queens); added rows for `next_permutation`, Combination Sum, $K$-Buckets, Prefix-Slice, 2D Grid, and Branch-and-Bound; added `calloutbox` ("Reading Backtracking Bounds in Practice"). |
| **`[M10]`** | Done | Replaced verbatim-repeat Ex. 3 (`n=3` without `"((("`), Ex. 5 (`[2, 2, 3]`), Ex. 7 (`combinations(7, 4)`), and Ex. 10 (`[1, 2, 2]`); added positive-integer precondition to Ex. 9(1) and strictly positive precondition to Ex. 12; aligned Ex. 8/Sol. 8 to `solve_n_queens(0)` & `std::vector<char>` + 64-bit `SIZE_MAX`; added $n \ge 1$ precondition + $n = 0$ note to Sol. 14. |
| **`[M11]`** | Done | Prefixed all 7 figure labels with `fig:m05_*`, stripped `(rendered with forest)`, and embedded all 5 Stage 3A verified diagrams verbatim. |
| **`[M12]`** | Done | Synced preamble with `canonical_preamble.tex` (`headheight=22pt`, `hyperref` last, `\arraystretch=1.32`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` in `notationbox`, `\modlink`, `\whybeat`, `\small\tableofcontents`); converted all cross-module refs to `\modlink{mXX}{...}`; set 18 clean `\idxterm` entries; completed Section 8 Glossary (separated *Subset* and *Power Set*, added new concepts/symbols); removed duplicate `2026-11-29` Version History row and appended one `2026-12-14` row. |
| **`[E1]`** | Done | Added Section 1.3 (*Tail Recursion and the Induction--Recursion Duality*) + Listing 1 `factorial_tail`. |
| **`[E2]`** | Done | Added Fail-Fast / Minimum Remaining Values (MRV) ordering in Section 3.6 ($K$-Buckets descending sort) and Section 3.9 (Sudoku / CSPs). |
| **`[E3]`** | Done | Added concise Bitmask-State Handoff note in Section 5.10 linking `\modlink{m12}{Module~12 (Bit Manipulation \& Bitmasks)}`. |
| **`[E4]`** | Done | Exact sync rows emitted in Section 4 below for the Pending `00.problem_solving_guide.tex` Sync Queue. |

---

## 3. Newly Added Calculations, Traces & Exercises for Stage-4 Python Auditing

1. **Fibonacci exact call count (Section 1.4):** $T(n) = 2F_{n+1} - 1$; $T(4) = 2(5) - 1 = 9$; $F_{51} \approx 2.04 \times 10^{10} \implies T(50) \approx 4.07 \times 10^{10}$.
2. **Branch-and-Bound 3-worker assignment (Section 2.3 & `fig:m05_bnb_tree`):** Cost matrix `[[4,7,12],[6,5,2],[3,5,5]]`; row mins `[4,2,3]`; `suffix_min = [9,5,3,0]`; leaf 1 (`W0->T0, W1->T1, W2->T2`) $= 14$; leaf 2 (`W0->T0, W1->T2, W2->T1`) $= 11$ (optimal); `W0->T1` bound $7 + 5 = 12 \ge 11$ (pruned); `W0->T2` cost $12 \ge 11$ (pruned).
3. **Permutations II node-count comparison (Section 3.5):** `!used[i - 1]` vs. `used[i - 1]` recursive call counts: `[1, 1, 2]` $\implies$ **9 vs. 12**; `[1, 1, 1, 1]` $\implies$ **5 vs. 23**.
4. **Multiset formulas (Section 3.5):** `[1, 2, 2]` unique subsets $(1+1)(2+1) = 6$; `[1, 1, 2]` unique perms $3!/(2!1!) = 3$.
5. **Worked Examples (Section 4):**
   - Ex. 4.1: `combinations(4, 2)` $\implies$ $\binom{4}{2} = 6$ pairs; root `max_pick = 3` prunes `i = 4`.
   - Ex. 4.2: $C_3 = \frac{1}{4}\binom{6}{3} = 5$ strings in lex order.
   - Ex. 4.6: `palindrome_partitions("aab")` $\implies$ `[["a","a","b"], ["aa","b"]]` (2 partitions).
6. **Runtime Estimate (Section 6 Step 3):** $2^{100} / 10^9$ seconds $\approx 4.02 \times 10^{13}$ years.
7. **New/Updated Exercises (Solutions `ex1`–`ex14`):**
   - `ex3`: Generate Parentheses $n = 3$ forbidding `"((("` $\implies$ 4 surviving strings (`(()())`, `(())()`, `()(())`, `()()()`).
   - `ex5`: `subsets_with_dup([2, 2, 3])` $\implies$ 6 subsets `[]`, `[2]`, `[2,2]`, `[2,2,3]`, `[2,3]`, `[3]`; 1 skipped iteration `(start=0, i=1)`.
   - `ex7`: `combinations(7, 4)` $\implies$ root `max_pick = 4` (3 pruned: `i = 5, 6, 7`); after `[1, 3]`, `max_pick = 6`.
   - `ex10`: `unique_permutations([1, 2, 2])` $\implies$ 3 permutations `[1,2,2]`, `[2,1,2]`, `[2,2,1]`; root `i = 2` skipped.

---

## 4. `[E4]` Pending `00.problem_solving_guide.tex` Sync Queue Items

Append the following three signal rows to `00.problem_solving_guide.tex` during Phase E5.2:

1. **String Partitioning / Segmentation ($N \le 16$):**
   - *Symptom / Phrasing:* Split a short string into all valid palindromes, IPv4 octets, or dictionary segments ($N \le 16$)
   - *Plain-English Meaning:* Choose the next prefix cut length and recurse on the suffix
   - *Tool to Use:* Prefix-Slice Backtracking (`std::string_view` zero-copy check)
   - *Module:* `\modlink{m05}{Module~05}`
2. **2D Grid Path / Word Search & Cell-by-Cell CSP:**
   - *Symptom / Phrasing:* Find whether a path/word exists in a 2D grid without reusing cells, or solve Sudoku / board CSPs
   - *Plain-English Meaning:* Depth-first walk on a grid or board with immediate conflict pruning and early stop
   - *Tool to Use:* In-Place Mark-and-Restore + `bool` Early-Exit Backtracking (+ MRV ordering)
   - *Module:* `\modlink{m05}{Module~05}`
3. **Combination Sum / $K$-Equal-Bucket Partitioning ($N \le 16$):**
   - *Symptom / Phrasing:* Find all positive combinations summing to target $T$ (with reuse), or partition $N \le 16$ positive weights into $K$ equal-sum groups
   - *Plain-English Meaning:* Target-sum search with reuse (`start = i`) or bucket assignment with symmetry breaking
   - *Tool to Use:* Combination Sum (sorted early `break`) / $K$-Buckets (descending fail-fast + `if (buckets[j] == 0) break;`)
   - *Module:* `\modlink{m05}{Module~05}`
