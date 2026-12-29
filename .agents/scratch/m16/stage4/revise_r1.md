# Stage 4 Round-1 Consolidated Revision List — Module 16 (`m16`, Deliverable E4.4)

- **Date:** 2026-12-29
- **Round-1 Verdicts:** `post-human`: `REVISE` (6 items) | `post-scholar`: `REVISE` (3 items) | `post-tech-visual`: `REVISE` (3 items)
- **Locked Artifacts (DO NOT MODIFY):**
  - All **9 Section 5 C++23 `lstlisting` code blocks** (`0` C++23 defects — leave untouched!).
  - All **7 TikZ diagram `tikzpicture` bodies & captions** (`0` visual defects across all 7 rendered figures — leave untouched!).
  - **Version History:** Keep the existing 4 immutable historical rows + current `2026-12-29` row (do NOT add a duplicate `2026-12-29` row).

---

## Surgical Revision Checklist (`[R1-1]`–`[R1-10]`)

- **`[R1-1]` Sec. 2.3 Bottom-Up Point Update (`set`) Prose-to-Code Bridge (`post-human` — Lines 896–931):**
  - *Issue:* Section 2.3 explains iterative $2N$ `build` and `query(l, r)` thoroughly, yet omits bottom-up point update (`set`), which appears unexplained in Example 4.4 (L1643) and Listing 5.4 (L2090–2097).
  - *Fix:* Add a crisp 4-line explanation of `set(idx0, val)` right after `build` (write `tree[N + idx0] = val`, then climb `i >>= 1` recomputing `tree[i] = tree[2i] \star tree[2i + 1]` down to `1` in $\lfloor \log_2 N \rfloor$ steps), explicitly noting why combining `2i` before `2i + 1` preserves non-commutative order.

- **`[R1-2]` Sec. 2.3 C++ Decrement/Increment Typography (`post-human` + `post-tech-visual` — Lines 905, 910):**
  - *Issue:* Lines 905 and 910 still use `\text{tree}[l\text{++}]` and `\text{tree}[\text{--}r]` (where `--` ligatures into an en-dash `tree[–r]` in PDF), missing `[M9]`.
  - *Fix:* Replace `\text{tree}[l\text{++}]` (L905) and `\text{tree}[\text{--}r]` (L910) with `\texttt{tree[l++]}` and `\texttt{tree[--r]}` (matching Line 1017).

- **`[R1-3]` Sec. 2.3 Orphan Lead-In Before `watchoutbox` (`post-tech-visual` — Line 1009, Page 14):**
  - *Issue:* Colon-terminated lead-in line (`...worth locking in right now:`) strands alone at the bottom of Page 14 while its `watchoutbox` (L1011) jumps to Page 15.
  - *Fix:* Insert `\Needspace*{12\baselineskip}` immediately before Line 1009 so the lead-in stays glued to its `watchoutbox`.

- **`[R1-4]` Sec. 3.1 Unpack 2D Fenwick Tree Geometry, Trace & Memory Cap (`post-human` — Lines 1112–1115):**
  - *Issue:* 2D Fenwick Tree is compressed into a single dense 154-word paragraph that omits what `bit[r][c]` stores geometrically and never traces an update.
  - *Fix:* Split into 2 airy mentor paragraphs: state that `bit[r][c]` stores the sum of the $\operatorname{lowbit}(r) \times \operatorname{lowbit}(c)$ sub-rectangle ending at bottom-right cell $(r, c)$, trace `add(2, 2, +\delta)` on a $4 \times 4$ grid hitting the $2 \times 2 = 4$ buckets $\{(2, 2), (2, 4), (4, 2), (4, 4)\}$ (with 4-term inclusion-exclusion referencing `\modlink{m04}{Module~04}`), and note why $O(RC)$ memory caps 64-bit grids near $4{,}000 \times 4{,}000$ ($\approx 128\text{ MB}$).

- **`[R1-5]` Sec. 3.3 Tighten `find_first` Node-Visit Bound (`post-scholar` — Lines 1276–1278):**
  - *Issue:* Claiming the descent inside the winning canonical node touches at most $\lceil \log_2 N \rceil$ extra nodes undercounts by a factor of $2$ because Listing 5.5 (`walk_first`) tests `2*v` first (which returns in $O(1)$ when `tree_[2*v] < target`) before descending into `2*v + 1`, touching up to $2\lceil \log_2 N \rceil$ extra nodes; L1276 also loosely calls all $4\lceil \log_2 N \rceil$ nodes "partial-overlap ancestors."
  - *Fix:* State precisely that reaching the $\le 2\lceil \log_2 N \rceil$ canonical nodes visits $< 4\lceil \log_2 N \rceil$ standard query nodes ($\le 2$ partial-overlap ancestors per depth), and descending inside the single winning canonical node visits at most $2\lceil \log_2 N \rceil$ extra nodes (at most $1$ immediately pruned left sibling plus $1$ continuing child per level, zero deep backtracking), preserving $O(\log N)$ total work.

- **`[R1-6]` Sec. 3.5 Orphan Bold Topic Opener Before `watchoutbox` (`post-tech-visual` — Line 1530, Page 25):**
  - *Issue:* Bold topic opener (`When Two Post-it Notes Collide: ... Before mixing tags,`) breaks mid-sentence on the last line of Page 25 while its continuation and `watchoutbox` (L1532) jump to Page 26.
  - *Fix:* Insert `\Needspace*{11\baselineskip}` immediately before Line 1530 so the topic opener, lead-in, and `watchoutbox` stay together cleanly.

- **`[R1-7]` Sec. 3.5 Unpack Dynamic / Implicit Segment Tree Walkthrough (`post-human` — Lines 1556–1558):**
  - *Issue:* Implicit Segment Trees are compressed into 5 sentences without explaining why $2v$/$2v+1$ heap indexing fails on $[0, 10^9]$ (~32 GB RAM) or tracing a concrete sparse allocation.
  - *Fix:* Expand into two airy paragraphs explaining the $4 \times 10^9 \times 8\text{ B} \approx 32\text{ GB}$ heap-array failure, explicit `left`/`right` vector-pool indices with index `0` as a zero-sum null sentinel, and a crisp trace of `point_add(6, +5)` on $[0, 7]$ showing only **4 nodes** allocated (`[0,7] -> [4,7] -> [6,7] -> [6,6]`, pool size 5 including sentinel `0`) while `range_sum(0, 5)` hits sentinel `0` on `[0,3]` and `[4,5]` with **zero new allocations** and returns `0`.

- **`[R1-8]` Sec. 3.5 Align Length-$2N$ Euler Tour Consumer Note with Module 15 (`post-scholar` — Line 1560):**
  - *Issue:* Names `\modlink{m15}{Module~15}`'s Length-$2N$ Euler Tour but writes `+W[u]` at `tin[u]` and `-W[u]` at `tout[u] + 1` (conflating Length-$N$ Difference-BIT timestamps with Module 15's Length-$2N$ Entry/Exit tour).
  - *Fix:* Align Line 1560 verbatim with Module 15's Length-$2N$ Entry/Exit Tour: place $+W[u]$ at $\text{entry}[u]$ and $-W[u]$ at $\text{exit}[u]$ inside a length-$2N$ Fenwick Tree, so the prefix sum through $\text{entry}[v]$ cancels every finished side-branch and equals the exact live root-to-$v$ path sum in $O(\log N)$ time.

- **`[R1-9]` Sec. 5.7 Range-Add + Range-Min Code Note & Sec. 6 Fresh Vignette 1 (`post-human` — Lines 2391, 2768–2769):**
  - *Issue:* Line 2391 tells readers to modify `LazyAssignMinSegTree` (whose `lazy_` holds `std::optional<std::int64_t>`) via `lazy_[v] += delta`, which fails to compile on `std::optional`; and Sec. 6 Vignette 1 (*Warehouse Crate Allocation*) reuses the exact same warehouse-shelves disguise already used in Sec. 3.3 and Example 4.3.
  - *Fix:*
    - Update Line 2391 to direct readers to start from Listing~\ref{lst:m16_lazy_add_sum}'s plain `std::int64_t lazy_` (identity `0`), switch `pull` and `query` to `std::min` / `kInf`, and drop the `(tr - tl + 1)` length multiplier in `apply` (`tree_[v] += delta; if (tl < tr) lazy_[v] += delta;`).
    - Reframe Sec. 6 Vignette 1 (Lines 2768–2769) into a fresh cold-problem domain (e.g., **Cloud Cluster Scheduler**: $N$ servers with live free-RAM capacities; each incoming microservice requests the leftmost server in rack window $[l, r]$ with at least $m$ GB free, then deducts $m$ GB $\to$ `RangeMaxWalkSegTree::find_first`).

- **`[R1-10]` Sol. 4(2) & `\trapnote` Exact $v_{\max}(N) > 2N$ Criterion (`post-scholar` — Lines 2984–2985):**
  - *Issue:* Sol. 4's `\trapnote` (L2985) falsely places powers of two $N = 4, 8$ inside `(where R <= P/4 keeps v_max < 2N)`, whereas $N = 4, 8$ satisfy $R = P/2 > P/4$ (they keep $v_{\max} = 2N - 1 < 2N$ because $N = P$, not because $R \le P/4$); Sol. 4(2) (L2984) also omits the $N \le P - 2$ half of the iff condition for $v_{\max} > 2N$ (noting $N = P - 1$, e.g. $N = 7, 15$, still satisfies $v_{\max} < 2N$).
  - *Fix:* Clarify in Sol. 4(2) that $R = \lfloor N/2 \rfloor > P/4$ is the exact iff condition for the right half reaching depth $\lceil \log_2 N \rceil$, while $v_{\max}(N) > 2N \iff R > P/4 \text{ and } N \le P - 2$ (verified in Python for $N = 2..512$, noting $N = P$ gives $2N - 1$ and $N = P - 1$ such as $N = 7, 15$ gives $v_{\max}(7) = 13 < 14, v_{\max}(15) = 29 < 30$); update L2985's `\trapnote` to distinguish exact powers of two ($N = 4, 8$, where $P = N \implies v_{\max} = 2N - 1$) from $N = 5, 9$ (where $R \le P/4$ keeps the right half shallower).
