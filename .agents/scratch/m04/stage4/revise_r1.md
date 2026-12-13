# Stage 4 Round-1 Consolidated Revise List — Module 04 (`m04`)

- **Round-1 Verdicts:**
  - `post-scholar`: **`VERDICT: PASS`**
  - `post-tech-visual`: **`VERDICT: PASS`**
  - `post-human`: **`VERDICT: REVISE`** (4 targeted prose/example items; **0 C++23 or TikZ diagram changes required** — launch `revision-writer` only in Round 2).

## Required Surgical Fixes (for `revision-writer`)

1. **`[R1-1]` Promote Sparse Event-Sweep & 2D Difference Arrays to Dedicated Subsections (`[M9]`, `THIN-OR-DRY` — Lines 1541–1555, Section 3.6):**
   - Promote **Sparse / Event-Sweep Difference Arrays** and **2D Difference Arrays** from short bold lead-ins at the end of Section 3.6 into their own dedicated `\subsection`s (keeping the discrete-calculus *"Step Changes vs.\ Running Totals"* capstone at the end of the Difference Arrays group, and checking any section cross-references if numbering shifts).
   - For **Sparse Event-Sweep**: add a concrete 3-interval trace (including touching endpoints like $[1, 5]$ with $+2$, $[6, 10]$ with $+3$, and $[3, 8]$ with $+4$ — or similar coordinates up to $10^9$) showing emitted boundary events `(L, +v)` and `(R+1, -v)`, sorted order, why equal-coordinate events must be grouped before updating `peak`, and the final peak value (100% parity with `max_overlap_sparse` in Listing 5.5).
   - For **2D Difference Arrays**: write out the explicit 2D prefix-sweep reconstruction recurrence (`grid[r][c] = diff[r][c] + grid[r-1][c] + grid[r][c-1] - grid[r-1][c-1]` with zero out-of-bounds base cases) matching `DifferenceArray2D::reconstruct()`, and walk through a quick interior vs.\ exterior cell check on Figure `fig:m04_diff_array_2d` (showing why cells inside $[1..2] \times [1..3]$ get $+v$ while cells at $(1, 4)$, $(3, 1)$, and $(3, 4)$ cancel back to $0$).

2. **`[R1-2]` Replace Trivial Example 4.5 ("Missing Number") (`[B4]` — Lines 1800–1810, Section 4):**
   - Scrap the 10-line "Missing Number" filler (`A = [3, 0, 1]`, `6 - 4 = 2`) and replace Example 4.5 with a genuine cold-problem walkthrough (initial naive idea, bottleneck, structural pivot, clean execution) solving a disguised **Sparse Event-Sweep scheduling / peak bandwidth** problem with huge timestamps up to $10^9$ (or a disguised telescoping sum puzzle).

3. **`[R1-3]` Show Intermediate Algebra Steps in Arithmetico-Geometric Series (`NEW-REGRESSION` — Lines 912–915, Section 2.6):**
   - Expand the jump from $(1 - r)S = r \cdot \frac{1 - r^n}{1 - r} - n r^{n+1}$ to $\frac{r(1 - (n+1)r^n + n r^{n+1})}{(1 - r)^2}$ by showing the 2 explicit intermediate aligned steps: putting both terms over the common denominator $(1 - r)$, expanding $r - r^{n+1} - n r^{n+1} + n r^{n+2} = r\bigl(1 - (n+1)r^n + n r^{n+1}\bigr)$, and then dividing both sides by $(1 - r)$.

4. **`[R1-4]` Add Concrete Negative-Remainder Trace for Mod-$k$ Subarray Divisibility (`THIN-OR-DRY` — Lines 1217–1219, Section 3.3):**
   - Right below the mod-$k$ subarray divisibility bullet in Section 3.3, add a crisp 3–4 line concrete trace on a tiny array containing a negative value (e.g., `A = [4, -6, 2, 5]`, `k = 5`) showing how a negative running prefix (`4 + (-6) = -2`) normalizes via `((-2 % 5) + 5) % 5 = 3` into $[0, k-1]$, matches an earlier remainder, and yields the exact count of divisible subarrays (100% parity with `count_subarrays_divisible_by` in Listing 5.3).

## Constraints for `revision-writer`
- Do **not** alter any tested C++23 code in Section 5 or any TikZ figure coordinates.
- Keep paragraphs to 4–5 rendered PDF lines (~60–80 words), strict ASCII punctuation, zero interactivity wording, and update the existing `2026-12-13` Version History row only if needed (do NOT add a duplicate `2026-12-13` row).
- Append a `## Round-1 Revision Notes` section to `.agents/scratch/m04/stage3/writer_handoff.md` listing all new calculations/traces added in `[R1-1]`–`[R1-4]` for Round-2 Python auditing.
