# Stage 4 Round-1 Consolidated Revision List (`revise_r1.md`) — Module 07 (`m07`)

- **Target File:** `learning_materials/07.graph_algorithms.tex`
- **Specialist Re-Run Needed:** `NO` — Zero C++23 defects (`sec5_code.tex` verified) and zero TikZ diagram collisions (`diagrams.tex` verified). Only a fresh `revision-writer` (`Template S3-R`) is needed for these 5 surgical fixes.
- **`post-human` Veto Status:** **0 `THIN-OR-DRY` findings** (entire chapter passes Coffee-Read & Whiteboard Test).

## Required Surgical Fixes (5 Items)

1. **`[R1-1]` (`NEW-REGRESSION` — `post-human`) — Unnumber the Section 1.2 Illustrative Snippet (`Line 401`):**
   - *Issue:* `caption={...}` on the 7-line Section 1.2 snippet increments LaTeX's `lstlisting` counter to `Listing 1`, shifting all 14 Section 5 listings to `Listing 2`–`Listing 15` and misaligning all 18 `Listing~1`–`Listing~14` cross-references.
   - *Fix:* Replace `caption={...}` with `title={...}` (or remove `caption={...}` and keep a clean unnumbered block) on Line 401 so Section 5 renders as `Listing 1` through `Listing 14`, matching every prose cross-reference.

2. **`[R1-2]` (`NEW-REGRESSION` — `post-human` + `post-tech-visual`) — Replace Raw Markdown `*(...)*` Italics (`Lines 624, 1105`):**
   - *Issue:* Literal Markdown asterisks `*(Note: ... cleanly.)*` (Line 624) and `*(Union by Rank ... for free!)*` (Line 1105) render as literal `*` characters in the PDF.
   - *Fix:* Replace both spans with `\emph{(...)}` (and grep the whole file for any other `\*(` or `)\*` just in case).

3. **`[R1-3]` (`NEW-REGRESSION` — `post-scholar`) — Fix Layered State-Space Dijkstra Space & $K+1$ Layer Factor (`Lines 1391, 2593, 2643`):**
   - *Issue:* Section 7 lists `Layered State-Space Dijkstra` Aux. Space as $O(V \cdot K)$, contradicting adjacent `Dijkstra's Algorithm` ($O(V + E)$) for the same lazy-deletion min-heap (Listing 9's heap can hold $O(E \cdot (K + 1))$ entries across $K + 1$ layers, and writing $K$ degenerates to $0$ when $K = 0$).
   - *Fix:* Update Section 7's `Layered State-Space Dijkstra` Aux. Space to $O((V + E)(K + 1))$ and write $(K + 1)$ consistently for the layer factor in Lines 1391, 2593, and 2643.

4. **`[R1-4]` (`[M14]` / `NEW-REGRESSION` — `post-scholar`) — Fix Word-Ladder Wildcard Bucketing Complexity (`Line 2810`):**
   - *Issue:* Solution 9(1) claims wildcard bucketing `"finds neighbors in O(L) per word"`, whereas constructing and hashing $L$ length-$L$ wildcard patterns per word takes $O(L^2)$ per word ($O(W \cdot L^2)$ total).
   - *Fix:* Replace `"avoids $O(W^2)$ pairwise comparisons and finds neighbors in $O(L)$ per word"` with `"avoids $O(W^2 \cdot L)$ pairwise comparisons by indexing all $L$ length-$L$ patterns per word in $O(W \cdot L^2)$ total time"`.

5. **`[R1-5]` (`[M1]` — `post-scholar`) — Tighten Simple Cycle Definition (`Lines 356, 2678`):**
   - *Issue:* Saying a simple cycle repeats *"no vertices except start=end"* does not rule out the 2-step undirected back-and-forth walk $u - v - u$ (which repeats an *edge*).
   - *Fix:* Add `"no edges and"` to both Line 356 and Line 2678 so both read *"a closed walk of positive length that repeats \emph{no} edges and \emph{no} vertices except for starting and ending at the same vertex"*.
