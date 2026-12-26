# Module 12 (`m12`) Signals Extracted from `learning_materials/00.problem_solving_guide.tex`

## Step 1: Input-Shape Router (`fig:input_router`)
- **Row 2 (Numbers, Primes, Mod & Bits):** `\modlink{m12}{Mod.~12}` — *XOR, Masks, Bits* (L303)
- **Row 4 (Sorted Data & Live Ranges):** `\modlink{m12}{Mod.~12}` — *Static Prefix XOR* (L321)

## Step 2: Goal Decision Ladders (`fig:goal_opt_feas`, `fig:goal_count_query`)
- **Goal A (Optimization / Feasibility, L409):** `$N \le 20$ subsets -> \modlink{m12}{Mod.~12} (Bitmask)`
- **Goal C (Counting / Enumeration, L472):** `Fixed-$K$ bitmasks or all submasks -> \modlink{m12}{Mod.~12} (Gosper / $O(3^N)$)`
- **Goal D (Queries, L499):** `XOR -> \modlink{m12}{Mod.~12}`

## Step 3: Constraint Sieve & False Friends
- **L543:** `$N \le 15$` | `$O(3^N)$` | Submask enumeration DP over all subsets. | `Mod. 12, Mod. 06`
- **L544:** `$N \le 20$` | `$O(2^N)$ / $O(N \cdot 2^N)$` | Subset backtracking or Bitmask DP (`$N \le 18$` for `$O(N^2 2^N)$` TSP). | `Mod. 05, Mod. 06, Mod. 12`
- **L548:** `$N \le 10^8$` | `$O(N)$` (tiny constant) | Single linear pass, bit operations, or simple sieve. | `Mod. 03, Mod. 04, Mod. 12`
- **L556:** Walkthrough note: `$N = 16$` on an assignment or routing prompt -> Bitmask DP (`Mod. 06 + Mod. 12`).
- **L579:** False Friend: *Counting ways vs. Listing all configs* -> `Mod. 05` (Backtracking) or `Mod. 12` (Bitmask) vs. `Mod. 01`/`Mod. 06`.

## Symptom-First Problem Signal Index
- **L695:** `"every element twice except one/two"` | Duplicate pairs cancel via `$A \oplus A = 0$`. | XOR + LSB Partition (`$x \mathbin{\&} -x$`) | `Mod. 12`
- **L696:** `"range XOR sum"` on static array | Prefix self-cancellation `$P[L] \oplus P[R+1]$`. | 1D Prefix XOR Array | `Mod. 12`
- **L697:** `"all sub-configurations"` (`$N \le 15$`) | Enumerate valid submasks across all masks. | Submask Loop (`$O(3^N)$`) | `Mod. 12`
- **L698:** `"all $K$-element subsets"`, `"visit $N \le 20$ cities"` | Fixed-cardinality masks or subset state DP. | Gosper's Hack / Bitmask DP | `12 / 06`
- **L699:** `"repeated &/|"`, `"appears 3x except one"` | Bit columns operate independently without carry. | Column Ledger Accounting | `Mod. 12`
- **L787:** `"visit every node once"` (`$N \le 20$`) | Track visited set as integer mask + last node. | Bitmask DP | `06 / 12`

## Module Registry, Complexity Reference & Glossary
- **L864 (Module Registry):** `12. Bit Manipulation` — Two's complement, `$x \mathbin{\&} (-x)$`, Kernighan, `<bit>`, Prefix XOR, Column Ledger, `$O(3^N)$` submasks, Gosper, TSP.
- **L903 (Complexity):** `Bitmask DP / TSP (06/12)` | `$O(N^2 \cdot 2^N)$` | `$O(N \cdot 2^N)$` | Permutation/subset optimization (`$N \le 18$`).
- **L920 (Complexity):** `Prefix XOR Range Query (12)` | `$O(N)$` build, `$O(1)$` query | `$O(N)$` | Static subarray XOR queries.
- **L921 (Complexity):** `All-Submasks Loop (12)` | `$O(3^N)$` | `$O(1)$` iter / `$O(2^N)$` DP | Sub-partition DP over all subsets (`$N \le 15$`).
- **L922 (Complexity):** `Column Ledger Accounting (12)` | `$O(B \cdot N)$` | `$O(B)$` | Carry-free per-bit counting (`$B \in \{32, 64\}$`).
- **L958 (Glossary):** Bitmask / Two's Complement / Self-Inverse.
- **L1045 (Triage Drill P1):** `$N = 16 \Rightarrow O(N \cdot 2^N)$` -> Bitmask DP (`Mod. 06 + Mod. 12`).
