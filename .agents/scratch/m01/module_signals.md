# Extracted `00.problem_solving_guide.tex` Signals & Routing Rows for `m01` (`01.combinatorics_permutations.tex`)

## Input-Shape Router & Goal Decision Ladder
- **L302 (Input-Shape Router):** `Mod. 01 — Counting Formulas`
- **L486 (Goal Decision Ladder — Goal C / Counting):** `Mod. 01 (Combinatorics: \binom{n}{k}, Derangements, Stirling, PIE) + Mod. 02 (Mod. Inverses if mod (10^9+7))`
- **L521 (Counting Rule):** Never Generate What You Only Need to Count: If the prompt asks *how many* valid configs exist (especially modulo $10^9 + 7$), route to `Mod. 01` (Combinatorics) or `Mod. 06` (Counting DP) — never `Mod. 05` (Backtracking).
- **L549 & L557 (Input-Size Constraint Sieve):** $N \ge 10^9$ / $N = 10^{12}$ $\to$ $O(1)$ closed-form math (`Mod. 01`–`04`, `Mod. 08`).

## False-Friends Disambiguation
- **L575:** Wildcards & colors: Period vs. Counting — `Mod. 02` (residue buckets `i % k`) / `Mod. 09` (KMP) vs. `Mod. 01` (Combinatorics) or `Mod. 06` (Counting DP).
- **L579:** Counting ways vs. Listing all configs — `Mod. 05` (Backtracking) / `Mod. 12` (Bitmask) vs. `Mod. 01` (Formula) or `Mod. 06` (Counting DP).

## Symptom-First Problem Signal Index (L712–721)
| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
|---|---|---|---|
| "arrange $n$ distinct items", "choose $k$ from $n$" | Ordered permutations vs. unordered selections. | $n!$ / $P(n,k)$ / $\binom{n}{k}$ | `Mod. 01` |
| "unique permutations with duplicates" | Identical swaps collapse identical arrangements. | Multiset: $n! / (n_1!\,n_2!\cdots)$ | `Mod. 01` |
| "distribute $n$ identical items into $k$ bins" | Split identical stars with $k-1$ bars. | Stars and Bars: $\binom{n+k-1}{k-1}$ | `Mod. 01` |
| "nobody gets their own item" | Zero fixed points allowed. | Derangements $D_n$ | `Mod. 01` |
| "seating around a circular table" | Rotations count as one arrangement. | Circular: $(n-1)!$ | `Mod. 01` |
| "valid parentheses", "unique BSTs" | Recursive left/right split structure. | Catalan Number $C_n$ | `Mod. 01` |
| "grid paths from $(0,0)$ to $(m,n)$" (no obstacles) | Sequences of right and down steps. | $\binom{m+n}{m}$ | `Mod. 01` |
| "divisible by at least one of these primes" | De-duplicate overlapping sets. | Inclusion-Exclusion (PIE) | `Mod. 01` |
| "partition set into $k$ non-empty groups" | Distinct items into identical non-empty buckets. | Stirling Numbers $S(n,k)$ | `Mod. 01` |
| "$\binom{n}{k} \bmod p$ for many queries" | Precompute factorials and inverse factorials. | Fact + InvFact | `Mod. 01 / 02` |

## Module Registry, Complexity Reference & Triage Practice
- **L853 (Module Registry):** `01. Combinatorics` — Permutations, combinations, Stars & Bars, derangements, Catalan, Stirling, PIE.
- **L888 (Complexity Reference):** Precomputed factorials (`Mod. 01/02`) — $O(N+\log p)$ / $O(1)$, Space $O(N)$, Use When: Many $\binom{n}{k} \bmod p$ queries (prime $p > N$).
- **L1059 (Triage Practice P9):** Stars and Bars with lower bounds $\binom{50-1}{8-1} = \binom{49}{7} = 85{,}900{,}584 \pmod{10^9+7}$ (`Mod. 01` + `Mod. 02`).
