# Existing `00.problem_solving_guide.tex` Signals & Registry Rows for `m13` (`13.two_pointers_and_sliding_window.tex`)

Extracted verbatim from `learning_materials/00.problem_solving_guide.tex` before Stage-1 review.

## Triage Router & Decision Ladders
- **Input-Shape Router (L294):** `Mod.~13` — `Sliding Window`
- **Input-Shape Router (L309):** `Mod.~13` — `2-Ptr & Windows`
- **Input-Shape Router (L347):** `Mod.~13` — `Floyd Cycle Entry`
- **Goal Ladder A3 (L398–399):** `Optimizing a contiguous slice or nearest larger or smaller wall?` -> `Monotonic expand/shrink slice -> Mod.~13 (Sliding Window) | Histogram / window max / span -> Mod.~11 (Mono Stack/Deque)`
- **Goal Ladder B3 (L431):** `Sequence loop in O(1) RAM -> Mod.~13 (Floyd Cycle)`
- **Goal Ladder C3 (L481):** `Exact sum K (any sign) -> Mod.~04 (Prefix + HashMap) | Exact K distinct/odds -> Mod.~13 (atMost(K) - atMost(K-1))`
- **Input-Size Constraint Sieve (L547, L555):** `$N \le 10^6$` -> `$O(N \log N)$` or `$O(N)$` (Sliding Window / Two Pointers).

## False-Friends Disambiguation & Cold-Start Notes
- **False-Friends Table (L580):** `Sliding Window vs. Prefix+Map vs. Mono Deque` — `Asking for max/min of every size-K window? Else: are all numbers >= 0 (or monotonic distinct count)?` -> `Window max/min -> Mod.~11 (Deque); monotonic -> Mod.~13 (Window)` | `Negatives break window shrink -> Mod.~04 (Prefix Sum + HashMap)`
- **Warning Bullet (L591):** `"Subarray sum equals K" does not automatically mean Sliding Window (Mod.~13) --- a single negative number ruins the shrink rule and forces Prefix Sum + HashMap (Mod.~04).`
- **Worked Cold-Start Walkthroughs (L608, L627):** Shortlists `Mod.~13` for wildcard/period string window and array threshold 2-ptr triage.

## Symptom-First Problem Signal Index Rows
- **Strings Cluster (L670):** `"longest substring without repeats", "min window covering T"` | `Expand right, shrink left while character deficit = 0.` | `Variable Sliding Window` | `Mod.~13`
- **Math / Cycles Cluster (L688):** `"cycles", "repeated state transitions f(f(x))"` | `Skip huge step counts via period length or find loop entry in O(1) RAM.` | `Cycle Period / Floyd Tortoise & Hare` | `02 / 13`
- **Counting Cluster (L724):** `"count subarrays with exactly K distinct/odds"` | `Subtract two monotonic suffix counts.` | `atMost(K) - atMost(K-1)` | `Mod.~13`
- **Arrays / Ranges Cluster (L749):** `"sorted pair/triplet sum", "max water container"` | `Converge L, R inward; discard dominated side.` | `Opposite-Direction 2-Pointers` | `Mod.~13`
- **Arrays / Ranges Cluster (L750):** `"deduplicate / 3-way partition in-place (O(1))"` | `Fast read cursor compacts into slow write prefix.` | `Read/Write or Dutch Flag` | `Mod.~13`
- **Arrays / Ranges Cluster (L751):** `"subarray of size K", "longest/shortest valid slice"` | `Monotonic expand/shrink (A[i] >= 0 for sums).` | `Fixed / Variable Sliding Window` | `Mod.~13`

## Module Registry, Complexity Table & Glossary
- **Module Registry (L865):** `13. Two Pointers & Window` — `Converging pairs/3-Sum/water, fast/slow dedup & Floyd's cycle entry, fixed/variable/exact-K windows.`
- **Complexity Reference (L923):** `Converging 2-Ptr / 3-Sum (13)` | `$O(N)$ / $O(N^2)$` | `$O(1)^*$` | `Sorted pair/triplet sum, max water container.`
- **Complexity Reference (L924):** `Fast/Slow & Floyd Cycle (13)` | `$O(N)$ / $O(\mu+\lambda)$` | `$O(1)$` | `In-place dedup, 3-way partition, cycle entry.`
- **Complexity Reference (L925):** `Sliding Window / Exact-K (13)` | `$O(N)$` | `$O(1)$ / $O(\min(N, K))$` | `Fixed/variable monotonic windows, atMost(K) diff.`
- **Glossary (L959):** `Two Pointers / Sliding Window / Floyd's Cycle: Linear O(N) pointer scans, counting exact-K via atMost(K) - atMost(K-1), and finding loop entry in O(1) memory with slow/fast walkers.`
