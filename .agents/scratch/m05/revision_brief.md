# Stage 2 Editorial Revision Brief — Module 05 (`m05`)

- **Deliverable:** E2.4 (`learning_materials/05.recursion_and_backtracking.tex`)
- **Date:** `2026-12-14`
- **Baseline Pages:** 29 (0 errors, 1 `fancyhdr` headheight warning)
- **Stage 3A Specialists Needed:** `C++ Work Needed: YES` (`cpp-engineer`) | `Diagram Work Needed: YES` (`diagram-artist`)
- **Governing Standard:** `.agents/skills/learning-materials/SKILL.md` & `.agents/plans/learning_materials_editorial_review.md` (Zero numeric page/subsection ceilings; 4–5 rendered PDF line / ~60–80 word paragraph rhythm; print-native zero-interactivity prose; platform-agnostic; 100% Prose-to-Code Parity).

---

## 1. Clean-Slate Rewrite Scope (Charter Rule 5)

Preserve the canonical LaTeX visual shell, `tcolorbox` hierarchy, top-level structure (Front Matter + Sections 1–9 + 3 Back-Matter Sections), good existing diagrams (`fig:m05_call_stack`, `fig:m05_fib_tree`), and immutable historical Version History rows (removing only the verbatim duplicate `2026-11-29` row). **Scrap legacy prose and rewrite fresh from a blank whiteboard** in the following sections:

1. **Front Matter `overviewbox`:** Replace dry syllabus blurb with a warm, curiosity-driven 2–3 sentence hook.
2. **Section 1 (Foundations: 1.1–1.3 + new 1.2/1.4 subsections):** Scrap formulaic beat-march and 7-line rulebook; rebuild around vivid physical stories (dark-theater row-number mystery, paused stack frames), the **Recursive Leap of Faith & Pre- vs. Post-Order Work**, mathematically sound Three Laws, **Tail Recursion & Induction–Recursion Duality**, and visceral `fib(5)` vs. `fib(50)` exponential shock.
3. **Section 2 (Backtracking: 2.1–2.4 + Blank-Sheet Decision Tree guide):** Scrap 1-sentence beat stubs; open inside a physical branching maze, teach the 4 blank-sheet questions mapping a problem onto `state`/`candidates`/`undo`, compare Include/Exclude vs. `for`-loop trees, expand **Branch-and-Bound (Optimality Pruning)** with a concrete whiteboard trace + admissible lower-bound criterion, and add a blank-sheet inner monologue + sufficiency proof for Generate Parentheses.
4. **Section 3 (Key Algorithmic Patterns):** Scrap the compressed Section 3.1 summary table/bullets; give every canonical family (**Subsets**, **Combinations**, **Permutations**, **Duplicates**, **N-Queens**) AND the missing Cold-Problem families (**Combination Sum & $K$-Bucket Partitioning**, **Prefix-Slice String Partitioning**, **2D Grid Backtracking & Early-Exit Search**, **Fail-Fast / MRV Ordering**) their own dedicated whiteboard subsections.
5. **Section 4 (Worked Examples):** Scrap the dry bulleted answer key and redundant `factorial(4)` example; replace with 5–6 genuine step-by-step whiteboard traces with solver inner monologue (including rollback traces, `start`-index vs. Include/Exclude bridge, and mini $4 \times 4$ N-Queens boards).
6. **Section 5 (C++23 Implementations):** Lift conceptual derivations (Combinations tail bound, N-Queens diagonal shifts) into Section 3; pair every verified listing from `stage3/sec5_code.tex` with a warm "reading the code like a human" walkthrough highlighting Choose / Explore / Undo and what single line changes from the prior skeleton.
7. **Section 6 (Problem Pattern Recognition):** Add Optimization to Step 1, precede the lookup table with 2–3 Cold-Problem Triage inner monologues, and reframe Column 1 from surface keywords to underlying structural shapes.

---

## 2. Numbered Master Checklist (`[B#]`, `[M#]`, `[E#]`)

### Blockers
- **`[B1]` Prose-to-Code Disconnect on Subsets:** Bridge Include/Exclude (leaf recording) and `start`-index `for`-loop (preorder recording) with a side-by-side diagram (`fig:m05_subsets_tree`) and explicit worked trace on `[1, 2]` before Section 5.3.
- **`[B2]` Premature Code-Referencing Exercises:** Inline minimal self-contained snippets in Section 3–4 exercises (or place code-specific drills in Section 5) and unify all names/types to snake\_case (`backtrack_subsets`, `solve_n_queens`, `std::vector<char>`).
- **`[B3]` N-Queens Space-Complexity Contradiction:** Refactor `solve_n_queens` in Section 5 to store a 1D `std::vector<int> queen_col` (materializing the $n \times n$ `std::vector<std::string>` board only at a valid leaf) so Section 7's $O(n)$ auxiliary space claim is literally true (and note in prose that mutating an $n \times n$ board in-place uses $O(n^2)$ auxiliary space).

### Majors
- **`[M1]` Section 1 Warmth, Direction Alignment, Depth Clarity & Math Rigor:** Align Line 360 prose with Figure 1 (*"pushes upward onto the stack ... unwinds downward"*); distinguish edge-depth $d$ vs. peak live stack frames $d + 1$ consistently across `prereqbox`, Section 1 notation box, Fig. 1, and Ex. 1; make Law 2 require a strictly decreasing non-negative integer ranking measure reaching a covered base set and Law 3 cover both return values and shared-state mutation; define $\Theta$, $\phi = \frac{1+\sqrt{5}}{2} \approx 1.618$, and exact `fib` call count $T(n) = 2F_{n+1} - 1$ ($T(4) = 9$).
- **`[M2]` Section 2 Maze Mental Model, Branch-and-Bound & Generate Parentheses Proof:** Expand Branch-and-Bound with a concrete 3–4 city cheapest-route trace and admissible lower-bound criterion (`cur + lower_bound >= best`); add preorder vs. leaf-recording template note; add blank-sheet discovery monologue + 2-sentence sufficiency proof for Generate Parentheses ($0 \le \text{close} \le \text{open} \le n$ always completes validly; $n = 0 \implies C_0 = 1$).
- **`[M3]` Section 3 Dedicated Family Subsections & Clean Forward Refs:** Give Subsets, Combinations (with `i <= n - need + 1` derived here), Permutations (`used[]` vs. `std::ranges::next_permutation` vs. in-place swaps), and N-Queens (`r - c + n - 1` and `r + c` with visual $4 \times 4$ grids) dedicated subsections; remove undefined forward symbols from Section 3's opening table/notation box and fix table column widths.
- **`[M4]` Section 3.2 Duplicate Pruning Depth & Anti-Box-Stacking:** Unpack the `!used[i-1]` double-negative in plain English, show `3!/2! = 6/2 = 3`, add a concise canonical-representative proof + multiset counts ($\prod_j (m_j + 1)$ and $\frac{n!}{\prod_j m_j!}$), and contrast `!used[i-1]` vs. `used[i-1]` using Python-verified node counts (`[1, 1, 2]`: **9 vs. 12 nodes**; `[1, 1, 1, 1]`: **5 vs. 23 nodes**). Break the 3-deep `formulabox`/`watchoutbox`/`tryitbox` stack with mentor prose.
- **`[M5]` Cold-Problem Patterns & `00A` Routing Promises:** Teach and implement: (a) `std::ranges::next_permutation` idiom; (b) Combination Sum (`start = i` vs. `start = i + 1`, sorted early `break` for strictly positive inputs) & $K$-Bucket Partitioning (descending-sort fail-fast + `if (buckets[j] == 0) break;` empty-bucket symmetry breaking); (c) Prefix-Slice String Partitioning using zero-copy `std::string_view`; (d) 2D Grid Path / Word-Search with in-place mark-and-restore + `bool` early-exit unwind (and mini-Sudoku `(r/3)*3 + (c/3)` box indexing); (e) Branch-and-Bound optimization listing.
- **`[M6]` Section 4 Worked Examples Overhaul:** Replace redundant `factorial(4)` with a rich Leap-of-Faith or `combinations(4, 2)` tail-pruning trace; show explicit Catalan arithmetic ($C_3 = \frac{1}{4} \cdot \frac{6 \cdot 5 \cdot 4}{3 \cdot 2 \cdot 1} = 5$) and rollback steps in Example 4.2; bridge both Subsets trees in Example 4.3; trace all branches in Example 4.4; show mini $4 \times 4$ boards in Example 4.5; include a Branch-and-Bound or Partitioning worked trace.
- **`[M7]` Section 5 C++23 Safety & Consistency:** Fix Listing 2 (`#include <cstddef>`, `2 * static_cast<std::size_t>(n)`); add `current.reserve(nums.size())` across Subsets/Permutations listings; comment on by-value `std::vector<int>` for local sorting and `std::vector<char>` vs. `std::vector<bool>`; guard `combinations` against `INT_MAX` overflow; ensure every standalone listing has complete `#include` headers and passes `g++ -std=c++23 -Wall -Wextra -Werror`.
- **`[M8]` Section 6 Cold-Problem Triage Upgrade:** Add Optimization to Step 1; add 2–3 Cold-Problem Triage inner monologues; reframe table column 1 to "Underlying Structure You Notice"; gloss Meet-in-the-Middle; qualify `$2^{100}$ operations at $10^9$/sec`.
- **`[M9]` Section 7 Complexity Justifications & Page Balance:** Explain output-copy factor ($n$ or $k$) and justify every canonical bound ($O(1 + k \cdot \binom{n}{k})$ via tail pruning, $O(n \cdot n!)$ for Permutations and N-Queens worst-case upper bound, $O(n \cdot C_n)$ for Parentheses); add rows for Branch-and-Bound, Prefix-Slice Partitioning, and 2D Grid Early-Exit; add a `calloutbox` ("Reading Backtracking Bounds in Practice") to balance the page.
- **`[M10]` Exercises & Solutions Repair:** Replace verbatim-repeat Ex. 3, 5, 7, 10 with genuine transfer drills; fix Ex. 9(1) negative-number pruning soundness bug (restrict to positive integers); add "strictly positive" precondition to Ex. 12; align Ex. 8/Sol. 8 to `solve_n_queens(0)` & `std::vector<char>` (qualifying `SIZE_MAX = 2^{64}-1` on 64-bit); add $n \ge 1$ precondition to Sol. 14's complement-pairing proof (noting $n = 0$ copies $0$ elements).
- **`[M11]` Diagram Prefixing, Layout Repairs & New Figures:** Prefix all figure labels with `m05_` (`fig:m05_*`); strip `(rendered with \texttt{forest})` from captions; repair `fig:m05_parens_tree` & `fig:m05_nqueens_tree` spacing/label collisions; upgrade `fig:m05_subsets_tree` to side-by-side Include/Exclude vs. `start`-loop; add `fig:m05_nqueens_diags` ($4 \times 4$ `r-c+3` and `r+c` grids) and `fig:m05_bnb_tree` (Branch-and-Bound optimality pruning diagram).
- **`[M12]` `SKILL.md` Hygiene, Preamble, `\modlink`, `\idxterm`, Glossary & Version History:** Sync preamble with `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\subsectionbreak` `11\baselineskip`, `\Needspace*{7\baselineskip}` in `notationbox`, `\providecommand{\modlink}[2]{#2}`, `\whybeat`, `hyperref` last, `\vspace{2pt}` + `\small\tableofcontents`); convert all `Module XX` refs to `\modlink{mXX}{...}`; expand `\idxterm{...}` to 14–18 Title Case singular `makeindex`-safe entries; complete Section 8 Glossary (separate *Subset* from *Power Set*; add missing concepts & symbols); add $0 \le k \le n$ precondition to $\binom{n}{k}$ in `prereqbox`; remove duplicate `2026-11-29` Version History row and append one `2026-12-14` row.

### Expansions (Accepted under Charter Rule 4)
- **`[E1]` Tail Recursion & Induction–Recursion Duality:** Compact subsection in Section 1 contrasting `n * fac(n - 1)` vs. tail-recursive accumulator `fac(n - 1, acc * n)` and linking recursive correctness to mathematical induction.
- **`[E2]` Fail-Fast Variable Ordering & MRV (Minimum Remaining Values):** Concise subsection in Section 2/3 explaining why branching on the most constrained choice first (largest items first in bucket packing; fewest legal digits in Sudoku) shrinks trees dramatically.
- **`[E3]` Bitmask-State Handoff to Module 12:** Brief 2–4 sentence Consumer-module note in Section 5.6 showing how `cols`/`diag1`/`diag2` collapse into `std::uint32_t` bitmasks, linking `\modlink{m12}{Module~12}`.
- **`[E4]` Pending `00.problem_solving_guide.tex` Sync Queue:** Emit exact rows in `stage3/writer_handoff.md` for: (1) String Partitioning / Segmentation ($N \le 16$, prefix-slice recursion), (2) 2D Grid Path / Word-Search & Cell-by-Cell CSP (in-place mark/unmark + `bool` early-exit + MRV), and (3) Combination Sum / $K$-Bucket Partitioning ($N \le 16$, sorted `break` + empty-bucket symmetry breaking).

---

## 3. Stage 3A — C++23 Worklist (`cpp-engineer`)

Write all verified standalone listings to `.agents/scratch/m05/stage3/sec5_code.tex` and compile/runtime test report to `.agents/scratch/m05/stage3/cpp_test_report.md`. Every listing must include complete `#include` headers, zero `using namespace std`, `[[nodiscard]]` where appropriate, zero warnings under `g++ -std=c++23 -Wall -Wextra -Werror`, and pass live runtime unit tests (including edge cases: `0`, `1`, negatives, empty inputs, `INT_MAX`, duplicates, unsatisfiable cases).

1. **Listing 1 — Domain-Guarded Factorial (`factorial`):** Retain clean `std::optional<std::int64_t>` with `n < 0 || n > 20` guard (also optionally include a short tail-recursive `factorial_tail` helper or keep it crisp and focused).
2. **Listing 2 — Generate Parentheses (`generate_parenthesis`):** Fix `#include <cstddef>` and `current.reserve(2 * static_cast<std::size_t>(n))`; guard `n < 0` (returns `{}`) and `n == 0` (returns `{""}`).
3. **Listing 3 — Subsets & Subsets II (`subsets`, `subsets_with_dup`):** Add `current.reserve(nums.size())`; brief comment on by-value `std::vector<int>` for local sorting.
4. **Listing 4 — Permutations, Permutations II & `std::ranges::next_permutation` (`permutations`, `unique_permutations`, `unique_permutations_iter`):** Add `current.reserve(nums.size())`, `std::vector<char>`, and a concise `std::ranges::sort` + `std::ranges::next_permutation` listing (`#include <algorithm>`).
5. **Listing 5 — Combinations with Tail Pruning (`combinations`):** Guard `k < 0 || k > n` (returns `{}`), `k == 0` (returns `{{}}`), and safe loop termination so `n == INT_MAX` cannot overflow `++i`.
6. **Listing 6 — Combination Sum (Reuse) & $K$-Equal-Bucket Partition (`combination_sum`, `can_partition_k_buckets`):** Strictly-positive guard + sorted early `break` (`nums[i] > remaining`); descending sort + `if (buckets[j] == 0) break;` empty-bucket symmetry breaking returning `bool`.
7. **Listing 7 — Prefix-Slice String Partitioning (`palindrome_partitions`):** Uses `std::string_view` (`#include <string_view>`) for zero-copy slice validation before pushing `std::string(slice)`.
8. **Listing 8 — 2D Grid Path / Word Search with `bool` Early-Exit (`word_exists`):** In-place mark-and-restore rollback (`char saved = board[r][c]; board[r][c] = '\0'; ... board[r][c] = saved;`) and `if (dfs(...)) return true;` early-exit unwind.
9. **Listing 9 — Branch-and-Bound Minimum-Cost Assignment / Route (`min_assignment_cost`):** Concrete $N \times N$ cost matrix solver with `best_cost`, greedy/row-min admissible lower bound (`cur + rem_min >= best_cost`), and safe `INF = std::numeric_limits<int>::max() / 2`.
10. **Listing 10 — N-Queens with 1D `queen_col` (`solve_n_queens`):** Refactor to track `std::vector<int> queen_col` (true $O(n)$ auxiliary working space, resolving `[B3]`), materializing `std::vector<std::string>` only at a valid leaf; guard `n <= 0` safely before allocating `2 * sz - 1`.

---

## 4. Stage 3A — Diagram Worklist (`diagram-artist`)

`Diagram Work Needed: YES`. Write all verified figure environments to `.agents/scratch/m05/stage3/diagrams.tex` and visual inspection notes to `.agents/scratch/m05/stage3/diagram_report.md`. Use ONLY packages/TikZ libraries active in `canonical_preamble.tex` (`arrows.meta,positioning,decorations.pathreplacing` + `forest`). Every figure must use `fig:m05_*` labels, zero `(rendered with forest)` caption leaks, restrained canonical colors (red strictly for pruned/conflict states), and pass visual PNG inspection at 150 DPI.

1. **`fig:m05_parens_tree` (Fix existing Fig. 3):** Increase vertical spacing between Levels 2–4 by `0.3–0.4cm` so dashed pruned arrows have generous clearance, and render bracket strings in monospace `\texttt{"..."}`.
2. **`fig:m05_subsets_tree` (Upgrade existing Fig. 4 — resolves `[B1]`):** Side-by-side two-panel diagram on `[1, 2]` within `\textwidth` ($\le 15.6\text{ cm}$): Left panel = binary **Include/Exclude** tree (recording at leaves: `[]`, `[2]`, `[1]`, `[1,2]`); Right panel = **`start`-index `for`-loop** tree (recording at every node in preorder: `[]`, `[1]`, `[1,2]`, `[2]`).
3. **`fig:m05_nqueens_tree` (Fix existing Fig. 5):** Increase `l sep=20pt`, `s sep=18pt`, reposition `try c0` to `above left=2pt` so no edge label collides with an arrow and red pruned nodes have crisp breathing room.
4. **`fig:m05_nqueens_diags` (New Diagram):** Compact side-by-side $4 \times 4$ coordinate grids illustrating why main diagonals share `r - c + 3` ($0 \dots 6$) and anti-diagonals share `r + c` ($0 \dots 6$), with one highlighted stripe per grid using restrained `primaryblue`/`accentteal` fills.
5. **`fig:m05_bnb_tree` (New Diagram):** Compact Branch-and-Bound optimality pruning tree (matching Section 2.3's 3-city or 3-task minimum-cost whiteboard example) showing an incumbent `best = 11` found on the left branch and a right-hand partial branch (`cost = 12 >= best`) pruned in dashed `lmpruned` / `lmprunedarrow` style.

*(Note: Existing `fig:m05_call_stack` and `fig:m05_fib_tree` rendered cleanly in Stage 1 PNGs and only need their `\label` renamed to `fig:m05_call_stack` and `fig:m05_fib_tree` in Stage 3B.)*

---

## 5. Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`)

1. Apply the Clean-Slate Rewrite Scope in Section 1 above while preserving the canonical visual shell and embedding `stage3/sec5_code.tex` and `stage3/diagrams.tex` verbatim.
2. Address every `[B1]`–`[B3]`, `[M1]`–`[M12]`, and `[E1]`–`[E4]` item above with 100% Prose-to-Code Parity.
3. Keep all paragraphs to airy **4–5 rendered PDF lines (~60–80 words)** with zero box stacking (`formulabox`/`watchoutbox`/`tryitbox` always separated by human mentor prose).
4. Ensure 100% print-native prose (zero interactivity wording), 100% platform-agnostic prose, 14–18 clean `\idxterm{...}` entries, `\modlink{mXX}{...}` on every cross-module reference, complete Section 8 Glossary, and a single new `2026-12-14` Version History row (removing the duplicate `2026-11-29` row).
5. In `.agents/scratch/m05/stage3/writer_handoff.md`, map every `[B#]`/`[M#]`/`[E#]` ID to what was done, list every newly added numerical trace/example/exercise for Stage 4 Python verification, and list the exact `[E4]` rows for the Pending `00.problem_solving_guide.tex` Sync Queue.
