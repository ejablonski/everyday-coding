# Existing `00.problem_solving_guide.tex` Signal & Registry Extract for `m09` (`09.string_algorithms.tex`)

Extracted verbatim from `learning_materials/00.problem_solving_guide.tex` during Stage 1 Pre-Flight (`2026-12-22`).

## 1. Input Router & Goal Ladders
- **L291 (Input Router, Row 1):**
  `Mod. 09 — KMP, Z, Hash, Trie`
- **L422 (Goal B1 — Feasibility/Period):**
  `Exact string (no wildcards) -> Mod. 09 (KMP/Z) | Wildcards, clocks, or CRT -> Mod. 02 (Mod. Buckets) | Primes/GCD/LCM -> Mod. 03`
- **L499 (Goal D1 — Queries):**
  `Sums/2D/batch -> Mod. 04 | XOR -> Mod. 12 | Strings/Trie -> Mod. 09 | Tree LCA/subtrees -> Mod. 15 | Nearest walls -> Mod. 11 | 2D PIP/hulls -> Mod. 17`

## 2. False-Friends Disambiguation & Cold-Start Walkthroughs
- **L575:** `Wildcards & colors: Period vs. Counting` — If asking for smallest valid period `k` (existence) rather than how many valid colorings exist -> `Mod. 02 (Mod. residue buckets i % k) / Mod. 09 (exact KMP)` vs. `Mod. 01 / Mod. 06`.
- **L576:** `Exact KMP period vs. Modular buckets` — Are `?` wildcards absent so character equality is transitive (`a=b, b=c => a=c`)? -> `Mod. 09 (KMP border p = N - pi[N-1] in O(N))` vs. `Mod. 02 (Group indices i % k; wildcards break KMP borders!)`.
- **L608–618:** Walkthrough contrasts wildcard periodic tiling (`Mod. 02`) against exact-match KMP borders (`Mod. 09`).
- **L1058 (Triage Practice P8):** Exact period with no wildcards -> **KMP Prefix Function** testing `p = N - pi[N-1]` (shortest exact period is `p` if `N mod p = 0`, else `N`; `Mod. 09`).

## 3. Symptom-First Problem Signal Index (L665–668)
- `"all occurrences of P in T"`, `"exact repeating period"` (no wildcards) -> Linear substring search or border period `p = N - pi[N-1]` -> **KMP ($\pi$-array) / Z-Algorithm** -> `Mod. 09`
- `"compare many substrings in O(1)"` -> Collision-safe two-prime polynomial hashes -> **Double Rolling Hash** -> `Mod. 09`
- `"prefix lookup"`, `"autocomplete"`, `"max XOR pair"` -> Shared prefix tree over alphabet or bits `{0, 1}` -> **Flat Vector-Pool / Bitwise Trie** -> `Mod. 09`
- `"longest palindromic substring"` ($N \le 10^5$) -> Linear mirror reuse across all centers -> **Manacher's Algorithm ($O(N)$)** -> `Mod. 09`

## 4. Module Registry (L861)
- `09. String Algorithms`: Double rolling hash (Rabin-Karp), KMP ($\pi$-array), Z-algorithm, Tries, Manacher's palindromes.

## 5. Master Complexity Reference (L912–915)
- `Double Rolling Hash (09)`: $O(N)$ / $O(1)$ time | $O(N)$ space | Collision-safe $O(1)$ substring comparison.
- `KMP / Z-Algorithm (09)`: $O(N + M)$ time | $O(M)$ / $O(N + M)$ space | Exact pattern search, periods, suffix LCPs.
- `Trie Insert / Search (09)`: $O(L)$ time | $O(\text{nodes} \cdot \Sigma)$ space | Dictionary prefix search and bitwise max XOR.
- `Manacher's Algorithm (09)`: $O(N)$ time | $O(N)$ space | Longest palindromic substring in linear time.
