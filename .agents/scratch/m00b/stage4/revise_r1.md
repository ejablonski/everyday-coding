# Stage 4 Round-1 Consolidated Revision List — Module 00B (`m00b`, E5.1)

- **Round-1 Verdicts:** `post-human`: **PASS** | `post-scholar`: **REVISE** (3 `[MAJOR]`) | `post-tech-visual`: **REVISE** (4 `[MAJOR]`)
- **Stage 3A Re-Run Needed in Round 2:** `cpp-engineer`: **YES** (reflow `stage3/sec5_code.tex` lines strictly to `<= 73` columns and re-verify standalone `-Wall -Wextra -Werror -Wconversion` + ASan/UBSan runtime suite) | `diagram-artist`: **NO** (all 5 TikZ figures passed cleanly!)
- **Stage 4 Surgical Revision Scope (`revision-writer`, Template S3-R):** Fix ALL 7 items below thoroughly without adding unrelated `[EXPANSION]` scope creep or duplicating the `2027-01-02` Version History row.

---

## Consolidated Action Items (`R1-1` through `R1-7`)

### Technical & ISO C++23 Fixes (`post-scholar`)
- **`[R1-1]` Fix `std::set::begin()` BST Wording (`NEW-REGRESSION`, L464):**
  - Replace `"stepping before the tree's root into UB"` with `"stepping before the minimum (leftmost) element into UB"` (`s.begin()` points to the minimum/leftmost node `2`, not the BST root `5`).
- **`[R1-2]` Add Empty-Range UB Precondition for `ranges::min`/`max`/`minmax` (`[M5]`, L614):**
  - Update the `ranges::min / max / minmax / clamp` row in Section 2's table to document both ISO C++23 `[alg.min.max]` UB preconditions: `(range \texttt{min}/\texttt{max}/\texttt{minmax} require non-empty input; \texttt{clamp} requires $\text{lo} \le \text{hi}$, else UB)`.
- **`[R1-3]` Distinguish `std::erase` vs. `std::erase_if` Across Container Headers (`NEW-REGRESSION`, L673):**
  - Clarify that `std::erase_if(c, pred)` lives in each container's own header (`<vector>`, `<map>`, `<set>`, `<unordered_map>`, `<string>`, etc.) rather than `<algorithm>`, while value-based `std::erase(c, val)` applies only to sequence containers and `std::string` (associative/unordered containers use member `c.erase(key)`).

### Code Formatting & Visual Layout Fixes (`post-tech-visual`)
- **`[R1-4]` Reflow All 11 Listings to `<= 73` Columns (`[M15]` / `NEW-REGRESSION`, Listings 1–11):**
  - Under `\small\ttfamily` (`txtt`) with `xleftmargin=24pt`, lines wrap around column 74 (visibly wrapping Listing 4 line 16 `>= lo` on Page 15 and 15+ other lines across Listings 1–6, 8–11).
  - Run `cpp-engineer` first to reflow every line in `.agents/scratch/m00b/stage3/sec5_code.tex` to **$\le 73$ characters** (preserving exact semantics, minimal `#include`s, 0 `(void)x;`, and re-verifying standalone compiles + ASan/UBSan runtime suite), then embed the reflowed listings verbatim into `learning_materials/00.cpp_reference.tex`.
- **`[R1-5]` Eliminate All Right-Margin `\texttt{...}` Overfull Bleeds & Split 7-Line Paragraph (`NEW-REGRESSION`, L1115, L1384, L1917 + audit L621, L742, L1764, L1859):**
  - Fix visible right-margin bleeds on Page 22 (`std::size_t` in L1115), Page 26 (`std::vector<std::vector<int>>(R,` in L1384), and Page 38 (`static_cast<int>(sv.size()),` in L1917) by rephrasing or adding clean break points / `\allowbreak`.
  - Split L1115 (~95 words, 7 rendered lines) into two crisp 3–4 line paragraphs.
  - Also inspect L621, L742, L1764, L1859 and any other long inline `\texttt{...}` expressions (verify 0 prose overfull `\hbox` > 2pt when Round 2 compiles).
- **`[R1-6]` Shorten Section 6 Title & Running Header (`NEW-REGRESSION`, L1284, Pages 25–26):**
  - Replace `\section{Memory Layout, Views (\texttt{span} / \texttt{mdspan}), Smart Pointers, and Vocabulary Types}` (which wraps lone orphan `Types` onto line 2 and crowds/collides the right running header) with a crisp 1-line heading and compact optional running title:
    `\section[Memory Layout, Views \& Smart Pointers]{Memory Layout, Views, Smart Pointers, and Wrappers}` (or `\section[Memory Layout, Views \& Smart Pointers]{Memory Layout, Views, and Smart Pointers}` — confirm 1-line banner and generous gap in both standalone and `--book`).
- **`[R1-7]` Move Front Matter `prereqbox` Cleanly to Top of Page 2 (`NEW-REGRESSION`, L309–311, Pages 1–2):**
  - Place `\clearpage` right before `\markboth{Before You Start}{}` so `Before You Start` opens cleanly at the top of Page 2 instead of stranding its title bar + 1 mid-sentence line at the bottom of Page 1.
