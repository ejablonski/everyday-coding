# Extracted `00.problem_solving_guide.tex` Rows Routing to Module 11 (`m11`)

## Visual Triage Funnel & Decision Trees
- **Figure 1 / Input-Shape Router (L310, L345):**
  - `Mod. 11 — Mono Stack / Deque`
  - `Mod. 11 — Window Max Deque`
- **Goal Decision Tree A (Optimization, L399):**
  - `Histogram / window max / span -> Mod. 11 (Mono Stack/Deque)`
- **Goal Decision Tree D (Queries, L499):**
  - `Nearest walls -> Mod. 11`
- **Constraint Sieve (L547, L555):**
  - `$N \le 10^6$ -> $O(N \log N)$ or $O(N)$ -> Mono Stack -> Mod. 11`
  - `$N = 10^5$ optimization survivors -> Monotonic Stack/Deque (Mod. 11)`
- **False-Friends Disambiguation Table (L580):**
  - `Sliding Window vs. Prefix+Map vs. Mono Deque | Asking for max/min of every size-K window? Else: are all numbers >= 0 (or monotonic distinct count)? | Window max/min -> Mod. 11 (Deque); monotonic -> Mod. 13 (Window) | Negatives break window shrink -> Mod. 04 (Prefix Sum + HashMap)`

## Symptom-First Signal Index (L745–L748)
- `"next/previous greater", "stock span", "visible"` | Nearest strictly larger neighbor left or right. | Decreasing Monotonic Stack | `Mod. 11`
- `"next/previous smaller", "largest histogram"` | Nearest strictly smaller boundary on each side. | Increasing Monotonic Stack | `Mod. 11`
- `"max/min in every window of size K"` | Running extremum across a shifting window. | Monotonic Deque ($O(N)$) | `Mod. 11`
- `"sum of subarray mins", "remove K digits"` | Contribution span or lexicographic removal budget. | Monotonic Stack + Tie-Break | `Mod. 11`

## Module Registry (L863)
- `11. Monotonic Stacks/Queues`: NGE/PGE/NSE/PSE, Stock Span, Histogram, Sliding Window Deque, Subarray Mins, Remove $K$ Digits.

## Master Complexity Reference (L919)
- `Monotonic Stack / Deque (11)` | Time: `$O(N)$` | Space: `$O(N)$ / $O(K)$` | Use When: NGE/NSE, Histogram, Sliding Window Max.

## Glossary & Worked Triage (L241, L956, L1046)
- **Amortized $O(1)$ note (L241):** cites Monotonic Stack as canonical example.
- **Monotonic Stack / Deque (L956):** Sorted stack or double-ended queue maintaining nearest larger/smaller neighbors in $O(N)$ amortized time.
- **Triage Practice P2 (L1046):** Static window extremum with $N = 10^5 \Rightarrow O(N) \to$ **Monotonic Deque** (`Mod. 11`).
