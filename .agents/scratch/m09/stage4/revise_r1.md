# Stage 4 Round 1 Consolidated REVISE List — `m09` (`learning_materials/09.string_algorithms.tex`)

- **Date:** `2026-12-23`
- **Round 1 Verdicts:** `post-human: REVISE` (4 `[MAJOR]`), `post-scholar: REVISE` (5 `[MAJOR]`), `post-tech-visual: REVISE` (1 `[MAJOR]`).
- **Stage 3A Re-Run Needed?** **NO.** All 6 Section 5 C++23 listings and all 5 TikZ diagrams passed visual/safety sign-off cleanly (only a 1-line title word-order edit on `fig:m09_trie_vector_pool` is needed, zero coordinate or C++ code changes).
- **Target Agent for Round 2:** Fresh Surgical Revision Writer (`revision-writer`, Template S3-R), followed by refreshed Stage-4 Python math audit + after-PNG re-render + 3-Agent Round 2 sign-off.

---

## Consolidated Action Items (9 Deduplicated Fixes)

### Mathematical Accuracy & Complexity Rigor (`post-scholar`)
1. **`[R1-1]` Las Vegas Rabin-Karp Expected Time (`Lines 450, 2324, 2351`):**
   - **Defect:** Claims Las Vegas Rabin-Karp (`verify = true`) runs in $O(N + M)$ expected time and hits $O(NM)$ only on a freak collision flood. In reality, verifying $k$ *true* matches takes $O(k \cdot M)$ even with zero hash collisions (e.g., $T = \text{"a"}^N, P = \text{"a"}^{N/2}$ takes $\Theta(NM)$ deterministically).
   - **Fix:** State Las Vegas expected time as $O(N + M + kM)$ (reducing to $O(N + M)$ when $k = O(1)$ or stopping at the first match), note that $O(NM)$ worst case occurs on many true matches or hash collisions, and sync **all three** locations (Section 2.1 line 450, Section 7 Complexity Table line 2324, and Section 8 Glossary line 2351).

2. **`[R1-2]` Expand Around Center Comparison Count on `"a"^N` (`Line 1134`):**
   - **Defect:** Claims Expand Around Center on $S = \text{"aaaa\dots a"}$ ($N = 10^5$) costs $\approx N^2 / 4 = 2.5 \times 10^9$ comparisons. Across all $2N - 1$ centers (odd and even), the loop performs $N(N + 1)/2 \approx N^2 / 2 = 5 \times 10^9$ comparisons (contradicting line 2310).
   - **Fix:** Update $\approx N^2 / 4 = 2.5 \times 10^9$ to $\approx N^2 / 2 = 5 \times 10^9$ comparisons (matching the $N(N + 1)/2$ total palindromes in `"aaaa...a"`). *(Round 2 Coordinator: add exact Expand Around Center comparison-count check on `"a"^N` to `python_audit_summary.md`.)*

3. **`[R1-3]` Distinct Palindromes Proof (`Line 1306`):**
   - **Defect:** Claims any shorter palindromic suffix $V$ ending at $i$ "already sits reflected inside the left half" of the longest palindromic suffix $U$. False whenever $|V| > |U|/2$ (e.g., on `"aaaaa"`, $V = S[1..4]$ of length $4$ reflects to $S[0..3]$, extending past the midpoint of $U = S[0..4]$).
   - **Fix:** Replace `"inside the left half of that longest palindromic suffix"` with `"as a proper prefix of that longest palindromic suffix (ending strictly before index i)"`, which holds for every $1 \le |V| < |U|$.

4. **`[R1-4]` Optional Tightness Polish on Multi-Pattern Bound (`Line 1470`):**
   - **Note (from Python Audit S3.3):** Exact integer max solving $d(d+1)/2 \le 200{,}000$ is $d = 631$ ($631 \cdot 632 / 2 = 199{,}396 \le 200{,}000 < 200{,}028 = 632 \cdot 633 / 2$). Tighten `"at most $632$ distinct lengths"` $\to$ `"at most $631$ distinct lengths (since $631 \cdot 632 / 2 = 199{,}396 \le 2 \times 10^5$)"` while editing Section 3.

### Teaching Depth, Trace Clarity & Prose-to-Code Parity (`post-human` + `post-scholar`)
5. **`[R1-5]` Section 2.4 Trie Node-ID Sequence & Wildcard DFS Trace (`Lines 935–939, 967, 1049`):**
   - **Defect:** Walking through inserting only `"car"` (`0..3`), `"cat"` (`4`), and `"cart"` jumps inexplicably to node `9`, skipping `5..8` (`"dog"`/`"dot"` in `fig:m09_trie_vector_pool`), contradicting Listing 5.4's sequential `nodes_.size()` allocation rule; also `fig:m09_trie_vector_pool` title lists `"cart"` before `"dog", "dot"`, and wildcard DFS (`"c.t"`) is compressed into a single abstract sentence with no trace.
   - **Fix:**
     - In lines 935–939, keep sequential node `5` for `"cart"` in the 3-word walkthrough (or explicitly walk `"dog"`/`"dot"` as nodes `5..8` before `"cart"` takes node `9`, matching Figure~\ref{fig:m09_trie_vector_pool}).
     - In `fig:m09_trie_vector_pool` line 967, update the title word order to `{"car", "cat", "dog", "dot", "cart"}` so it matches the exact node IDs `1..9` without touching any TikZ coordinates!
     - At line 1049, add a crisp 2-line concrete trace of `"c.t"` (matching `"cat"` via `0 -> 1 ('c') -> 2 ('a') -> 4 ('t')`, `end_count = 1`) and failing `"c.x"` on Figure~\ref{fig:m09_trie_vector_pool}'s Trie.

6. **`[R1-6]` Expand Section 3.2 Exact Periodicity & Wildcard False-Friend (`Lines 1377–1387`):**
   - **Defect (`THIN-OR-DRY`):** Only four sentences plus a warning box; `p + Z[p] = N` has no example showing how Z lists all periods, and the `i % k` wildcard alternative is completely abstract.
   - **Fix:** Add (a) a concrete mini-example of `p + Z[p] = N` on `"ABABAB"` ($Z = [0,0,4,0,2,0]$: periods $p = 2, 4$, with $p = 2$ dividing $N = 6$) vs. `"ABABA"` ($Z = [0,0,3,0,1]$: periods $p = 2, 4$, neither dividing $N = 5$), and (b) a crisp walkthrough on `"a?b?a"` showing $k = 2$ failing in residue class $0 \bmod 2$ (`'a'` vs. `'b'` at indices $0, 2, 4$) while $k = 3$ succeeds cleanly (classes `0:{'a','?'}`, `1:{'?','a'}`, `2:{'b'}` $\implies$ `"aabaa"`).

7. **`[R1-7]` Section 3.3 Prefix-Counting Index Clarity & Prefix Automaton Expansion (`Lines 1398–1422`):**
   - **Defect (`THIN-OR-DRY` / `NEW-REGRESSION`):** `i` silently flips from 0-indexed position to 1-indexed prefix length in `cnt[pi[i - 1]] += cnt[i]`; Prefix Automaton (`aut[i][c]`) is crammed into two sentences + a formula without explaining why `aut[pi[i - 1]][c]` collapses the `while` loop, tracing a tiny pattern, or noting how DP skips absorbing state $M$.
   - **Fix:**
     - Rename the reverse-sweep variable to `len` (`len = N` down to `1`), explicitly stating that the prefix of length `len` ends at 0-indexed position `len - 1`, so its longest proper border has length `pi[len - 1]` (`cnt[pi[len - 1]] += cnt[len]`).
     - Expand the Prefix Automaton bridge with: (i) the plain-English intuition why `aut[pi[i - 1]][c]` memoizes the entire KMP fallback chain in $O(1)$ (because state `pi[i - 1] < i` was already computed!), (ii) a tiny 2-state trace on $P = \text{"AB"}$ over alphabet `{'A', 'B', 'C'}` (`aut[0]['A']=1, aut[0]['B']=0, aut[0]['C']=0`; `aut[1]['A']=1` via `aut[0]['A']`, `aut[1]['B']=2`, `aut[1]['C']=0`), and (iii) the rule that pattern-avoiding DP forbids transitioning into absorbing state $M$ (`nxt < M`).

8. **`[R1-8]` Sections 3.4 & 3.5 `std::optional` Parity + Forward/Reverse & Minimal Cyclic Shift Traces (`Lines 1434–1449, 1470`):**
   - **Defect (`NEW-REGRESSION` / `THIN-OR-DRY`):** Prose tells readers to pass `dh.queryPacked(i, i + L)` directly into `std::unordered_set<std::uint64_t>` / hash map, breaking prose-to-code parity with Section 5.1 where `queryPacked` returns `std::optional<std::uint64_t>`; Forward+Reverse palindrome indexing skips `[N-1-r..N-1-l] -> [N-1-r, N-l)` with no concrete check; Minimal Cyclic Shift has no concrete sanity trace.
   - **Fix:**
     - Write `*dh.queryPacked(i, i + L)` (noting it unwraps the `std::optional<std::uint64_t>` returned by Section 5.1 for valid in-bounds slices) at lines 1434 and 1470.
     - Add a crisp 1-line sanity trace for Minimal Cyclic Shift on `"baca"` ($U = \text{"bacabaca"}$, comparing rotations `"baca"`, `"acab"`, `"caba"`, `"abac"` $\to$ `best = 3`, `"abac"`).
     - Add the 1-line closed-to-half-open bridge (`[N - 1 - r .. N - 1 - l]` $\to$ `[N - 1 - r, N - l)`) plus a 4-letter check on $S = \text{"abcb"}$ ($\operatorname{rev}(S) = \text{"bcba"}$, slice $S[1..3] = \text{"bcb"}$ maps to half-open $[4 - 1 - 3,\; 4 - 1) = [0, 3) = \text{"bcb"}$).

### Rendered PDF Visual Layout (`post-tech-visual`)
9. **`[R1-9]` Fix Orphaned `\subsection*{Complexity Reference Table}` on Page 47 (`Lines 2315–2335`):**
   - **Defect:** `\subsection*{Complexity Reference Table}` sits orphaned in the middle of Page 47 with ~45% blank space below it while the 11-row `tabularx` jumps to Page 48.
   - **Fix:** Place `\clearpage` immediately before `\subsection*{Complexity Reference Table}` (keeping the heading, teal rule, and full 11-row table cleanly together at the top of Page 48 — or convert to `xltabular` with `\endfirsthead`/`\endhead`). `\clearpage` is cleanest since Section 7's 5-point Pre-Coding Checklist fills the top half of Page 47 naturally and the 11-row Complexity Reference Table gets a full, unbroken reference page on Page 48!

---

## Round 2 Coordinator Verification Additions (`[VERIFY-IN-PYTHON]`)
In Round 2 Step 2, extend the independent Python math audit (`stage4/python_audit_summary.md`) to also verify:
1. Exact Expand Around Center comparison count on `"a"^N` ($N(N+1)/2 \approx N^2/2$).
2. KMP Prefix Automaton recurrence $\operatorname{aut}[i][c]$ (lines 1416–1420) against direct KMP longest-matched-prefix transitions across randomized patterns + the new `"AB"` trace.
3. Forward + Reverse Double Hash palindrome slice formula $\operatorname{hash}_S(l, r + 1) == \operatorname{hash}_{\operatorname{rev}(S)}(N - 1 - r, N - l)$ across all $(l, r)$ on randomized strings + the new `"abcb"` check.
4. All newly added Round-2 mini-examples (`"ABABAB"` / `"ABABA"` Z-periods, `"a?b?a"` wildcard residue classes, `"baca"` minimal cyclic shift, `"c.t"` / `"c.x"` wildcard Trie DFS).
