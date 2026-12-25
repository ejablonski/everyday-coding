# Stage 4 Round-1 Consolidated Revision List — `m11` (`11.monotonic_stacks_and_queues.tex`)

- **Round 1 Verdicts:** `post-human`: **REVISE** (1 `[BLOCKER]`, 3 `[MAJOR]`) | `post-scholar`: **REVISE** (0 `[BLOCKER]`, 4 `[MAJOR]`, 0 `[VERIFY-IN-PYTHON]` gaps) | `post-tech-visual`: **PASS** (0 defects across C++23, all 10 PNGs, and `SKILL.md`).
- **Specialists Needed Before `revision-writer`:** `cpp-engineer`: **NO** (13/13 C++23 listings passed unanimously) | `diagram-artist`: **NO** (only a 4-token text label swap inside `fig:m11_cartesian_spine` from `PSE/NSE` $\to$ `PLE/NLE`, visually re-verified on Round-2 after-PNGs).

---

## Consolidated Action Items (`[R1-1]`–`[R1-6]`)

### `[R1-1]` `[BLOCKER]` (`post-human` + `post-scholar`, Ref: `THIN-OR-DRY` / `[E4]` / `NEW-REGRESSION`)
- **Location:** Lines 1520–1615 (Section 3.11 & `fig:m11_cartesian_spine`) and Section 8 Glossary
- **Required Fix:**
  1. Gloss *in-order traversal* (visit left subtree $\to$ node $\to$ right subtree), *right spine* (chain of right-child links starting from the root), *RMQ* (Range Minimum Query: minimum value on an arbitrary index range), and *LCA* (Lowest Common Ancestor: deepest shared ancestor of two tree nodes) in plain English on first use in Section 3.11 (and add *RMQ* / *LCA* to Section 8 Glossary).
  2. Add a concrete **5-step whiteboard build trace** on $A = [3, 1, 5, 2, 4]$ showing the stack and parent/child attachments at every step ($i = 0 \dots 4$), explicitly explaining **why** attaching only `last_popped` carries the entire popped chain intact as $i$'s left child (because the popped elements were already linked along the right spine below `last_popped`) and **why** `stack.front()` is always the global minimum / tree root (matching Section 5.13 line for line).
  3. Update `fig:m11_cartesian_spine` (Lines 1559, 1561, 1609, 1612) to replace `$(\text{PSE}[3], \text{NSE}[3])$` / `$(\text{PSE}[i], \text{NSE}[i])$` with `$(\text{PLE}[3], \text{NLE}[3])$` / `$(\text{PLE}[i], \text{NLE}[i])$` so Figure 6 matches Section 3.11 prose and Section 5.13's `>=` popping—and add a 1-sentence note that on distinct arrays like `[3, 1, 5, 2, 4]` this coincides with `$(\text{PSE}, \text{NSE})$`, while on duplicates like `[2, 1, 2, 1]` node `1`'s subtree is `$\{0, 1, 2\} = (-1, 3) = (\text{PLE}[1], \text{NLE}[1])$`.

### `[R1-2]` `[MAJOR]` (`post-human`, Ref: `THIN-OR-DRY` / `[B3]`)
- **Location:** Lines 1337–1356 (Section 3.8 Dual-Deque Variable Sliding Window)
- **Required Fix:**
  1. Open Section 3.8 with a brief, vivid real-world hook (e.g., finding the longest stable telemetry burst where voltage/sensor jitter stays within tolerance $L$).
  2. Replace or expand the brief trace with a clean step-by-step table/walkthrough printing `max_dq`, `min_dq`, and `left` at every step on a small array that genuinely triggers a **multi-step `while` shrink** (e.g., $A = [5, 4, 3, 10, 6]$ with $L = 3$, where $r = 3$ causes `left` to advance `0 -> 1 -> 2 -> 3` across three consecutive `while` iterations, expiring `0, 1, 2` from `max_dq` and `2` from `min_dq`—explicitly fulfilling Section 2.5's promise and bridging directly to Section 5.10's shrinking loop). Verify exact trace states carefully!

### `[R1-3]` `[MAJOR]` (`post-human`, Ref: `[E3]` / `THIN-OR-DRY`)
- **Location:** Lines 1493–1519 (Section 3.10 Monotonic Queue Optimization for Sliding-Window DP)
- **Required Fix:**
  Add a crisp 4–5 line subsection paragraph + `\breaksbeat` note presenting the general **separable** sliding-window DP form:
  $$dp[i] = c(i) + \min_{\max(0,\, i - K) \le j < i} f(j)$$
  explaining that the monotonic deque stores candidate indices $j$ ordered strictly by $f(j)$ (independent of $i$), contrasting a valid separable recurrence (such as $dp[j] + a[i] - b[j]$, where $c(i) = a[i]$ and $f(j) = dp[j] - b[j]$) against an invalid coupled cross-term (such as $dp[j] + i \cdot b[j]$, where multiplying $i$ and $j$ can flip which earlier $j$ wins as $i$ grows, breaking static dominance—requiring Convex Hull Trick instead).

### `[R1-4]` `[MAJOR]` (`post-scholar`, Ref: `NEW-REGRESSION`)
- **Location:** Lines 667 & 744 (Section 2.4 Notation Box & Two-Pass Histogram Formula)
- **Required Fix:**
  Append `($N$ if none)` to the `$R$` row of Section 2.4's Notation Box (Line 667), and qualify Line 744's two-pass formula `$H[i] \times (\text{NSE}[i] - \text{PSE}[i] - 1)$` with `(using right sentinel $N$ when no shorter bar exists to the right, rather than $-1$)`.

### `[R1-5]` `[MAJOR]` (`post-scholar`, Ref: `[B1]`)
- **Location:** Lines 1094 & 1101 (Section 3.3 Greedy Exchange Proof)
- **Required Fix:**
  1. Change "strictly optimal" $\to$ "optimal" on Lines 1094 and 1101 (duplicate plateaus like `"1221"` or `"1222"` with $K = 1$ tie across equal-digit deletions).
  2. Tighten Line 1094's `$j < i$` exchange step: deleting `$S[j]$` shifts `$S[m + 1] \ge S[m]$` into every position `$m \in [j, i - 1]$` (and matches identically at every index $\ge i$), so the resulting string is $\ge$ deleting `$S[i]$` at every position—tying only when $S[j] = S[j+1] = \dots = S[i]$.

### `[R1-6]` `[MAJOR]` (`post-human` + `post-scholar`, Ref: `NEW-REGRESSION` / `[M17]`)
- **Location:** Lines 583–593 (Sec. 2.3), Line 1489 (Sec. 3.9), Line 2542 (Sec. 7), Lines 2735–2739 (Sol. 11), Lines 2556–2592 (Sec. 8 Glossary)
- **Required Fix:**
  1. **Sec. 2.3 (Lines 583–593):** Gloss *bijection* ("an exact one-to-one pairing with zero overlaps and zero leftovers") and `$\arg\min$` ("the index attaining the minimum value") inline.
  2. **Sec. 3.9 (Line 1489):** Rename bounded length interval `$[A, B]$` $\to$ `$[L_{\min}, L_{\max}]$` so `$A$` does not collide with array `$A$`.
  3. **Sec. 7 (Line 2542):** Gloss `$|\Sigma|$` inline (`$O(|\Sigma|)$ aux., where $|\Sigma|$ is alphabet size, e.g., $26$`).
  4. **Sol. 11 (Lines 2735–2739):** Add a 1-clause bridge explaining that `$\text{MOD} - 15 \equiv -15 \pmod{\text{MOD}}$` is the normalized value returned by `sum_subarray_mins` on the negated array `$[-1, -3, -2]$`.
  5. **Sec. 8 Glossary (Lines 2556–2592):** Add concise definitions for *Bijection*, *RMQ / LCA*, `$\arg\min$`, and `$|\Sigma|$`.

---

## Preservation Guardrails for `revision-writer`
- Do **NOT** alter any of the 13 verified Section 5 C++23 listings (`cpp_checked=13` must remain intact).
- Do **NOT** alter any historical Version History rows or add a duplicate `2026-12-25` row (update the existing `2026-12-25` row only if needed).
- Preserve zero interactivity wording, zero platform names, airy 4–5 line paragraphs, zero back-to-back box stacks, and all `m11_`-prefixed labels.
- Append a concise `## Round-1 Revision Notes` section to `.agents/scratch/m11/stage3/writer_handoff.md` confirming `[R1-1]`–`[R1-6]`.
