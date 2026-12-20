# Extracted `00.problem_solving_guide.tex` Signals & Registry Rows for Module 08 (`m08`)

## 4-Step Triage Funnel & Decision Ladders
- **Input-Shape Router (`L318`, `L354`):**
  - `Mod. 08`: Bounds / BS Answer (`L318`)
  - `Mod. 08`: Convex Polygon Fan BS (`L354`)
- **Goal A — Find Min / Max (`L394`):**
  - `Mod. 08` (Binary Search on Answer: min capacity, max min-distance, min speed, $K$ splits)
- **Goal B — Feasibility / Decision (`L426`):**
  - `Mod. 08` (Binary Search on Answer) — *check monotonicity first! Periods/divisors can flip `T` $\to$ `F` $\to$ `T`.*
- **Monotonicity Guardrail (`L522`):**
  - Monotonicity Is Never Free: `Mod. 08` (Binary Search on Answer) works *only* if feasibility switches from `false` to `true` at most once (`FFFTTT`). Repeating periods and divisors (`Mod. 02` / `Mod. 03`) often flip `T` $\to$ `F` $\to$ `T` (e.g., period 3 works, 4 fails, 5 works) — test divisors or iterate $k$ directly instead.
- **Constraint Sieve (`L549`, `L555`, `L557`):**
  - $N \ge 10^9$: $O(\sqrt{N})$, $O(\log N)$, $O(1)$ — Binary Search (`Mod. 08`).
  - $N = 10^5$ optimization: $O(N \log N)$ survivor — Binary Search on Answer (`Mod. 08`).
  - $N = 10^{12}$: $O(\log N)$ Binary Search (`Mod. 08`).
- **False-Friends Table (`L577`–`L578`):**
  - Binary Search on $k$ vs. Testing periods/divisors: Does `can_do(k)` stay `true` forever once it first turns `true` (`FFFTTT`)? $\to$ `Mod. 08` (Binary Search on Answer in $O(C \log R)$).
  - Greedy vs. DP vs. Binary Search on Answer: monotonic `can_do(x)` check $\to$ `Mod. 08`.
- **Worked Cold-Start Walkthrough (`L627`–`L632`):**
  - Minimum eating/processing speed $s \in [1, \max p_i]$ with $\sum \lceil p_i / s \rceil \le H$ $\to$ `Module 08` (Binary Search on Answer over $[1, \max p_i]$).

## Symptom-First Problem Signal Index (`L769`–`L773`)
| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
|---|---|---|---|
| "smallest $k$ that works", "min capacity / speed", "max min-distance", "$K$ splits" | Monotonic `FFFTTT` yes/no feasibility test (if non-monotonic period/divisor, use Mod. 02/03). | Binary Search on Answer | `Mod. 08` |
| "first element $\ge$ target", "count occurrences" | Half-open $[L, R)$ boundary queries on sorted data. | Lower / Upper Bound | `Mod. 08` |
| "search in rotated sorted array" | One half around `mid` is always sorted. | Rotated Binary Search | `Mod. 08` |
| "find peak element", "row-sorted 2D matrix" | Follow rising slope or flatten 2D index. | Peak / 2D Matrix BS | `Mod. 08` |
| "real root to precision $10^{-7}$" | Fixed-iteration bisection on doubles. | Continuous Binary Search | `Mod. 08` |

## Module Registry (`L860`)
- `08. Binary Search`: Half-open $[L, R)$, lower/upper bounds, BS on answer, rotated, peaks, 2D matrix, continuous BS.

## Complexity Reference (`L910`–`L911`)
- `Binary Search / Bounds / 2D (08)`: $O(\log N)$ / $O(\log(MN))$ time, $O(1)$ space — Sorted array, rotated, peak, or 2D matrix.
- `Binary Search on Answer (08)`: $O(C \cdot \log(\text{Range}))$ time, $O(1)$ space — Monotonic `FFFTTT` feasibility optimization.

## Glossary (`L954`)
- **Monotonicity**: A yes/no test that switches from `false` to `true` at most once (`FFFTTT`), enabling Binary Search on the Answer (`Mod. 08`).
