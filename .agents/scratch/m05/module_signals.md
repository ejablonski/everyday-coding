# Module 05 (`m05`) Signals & Registry Extract from `learning_materials/00.problem_solving_guide.tex`

Extracted on `2026-12-14` for Stage 1 blind review of `learning_materials/05.recursion_and_backtracking.tex`.

## Triage Funnel & Decision Ladders
- **L330 (Input-Shape Router):** `\modlink{m05}{Mod.~05}` — `List Configs / Prune`
- **L413 (Optimization Fallback, $N \le 20$):** Messy global rules with no reusable state $\to$ `\modlink{m05}{Mod.~05}` (Constraint-Pruned Backtracking).
- **L440 (Feasibility Fallback, $N \le 20$):** Test whether any valid board or assignment exists $\to$ `\modlink{m05}{Mod.~05}` (Constraint-Pruned Backtracking).
- **L472 (Counting/Enumeration Ladder):** `\modlink{m05}{Mod.~05}` (Backtracking; $N \le 20$) | Fixed-$K$ bitmasks or all submasks $\to$ `\modlink{m12}{Mod.~12}` (Gosper / $O(3^N)$).
- **L521 (Anti-Pattern Rule):** Never Generate What You Only Need to Count: if the prompt asks *how many* valid configs exist (especially modulo $10^9 + 7$), route to Mod. 01 or Mod. 06 — never Mod. 05.

## Constraint Sieve & False Friends
- **L542:** $N \le 10$ | $O(N!)$ | Try every permutation (plain backtracking). | Mod. 05
- **L544:** $N \le 20$ | $O(2^N)$ / $O(N \cdot 2^N)$ | Subset backtracking or Bitmask DP ($N \le 18$ for $O(N^2 2^N)$ TSP). | Mod. 05, 06, 12
- **L555–556:** $N = 10^5$ rules out Backtracking (Mod. 05); tiny cap like $N \le 16$–$18$ signals Bitmask DP or Pruned Backtracking (Mod. 05).
- **L579 (False Friend):** Counting ways vs. Listing all configs — if output requires every actual configuration (list of arrays/boards), use Mod. 05 (Backtracking) or Mod. 12 (Bitmask); otherwise Mod. 01 or Mod. 06.

## Symptom-First Signal Index
- **L725:** `"list all subsets / combinations"` ($N \le 20$) | Include/exclude or `start`-index recursion. | Backtracking (Subsets/Combos) | Mod. 05
- **L726:** `"return all permutations"` ($N \le 10$) | Every ordering via `used[]` or `next_permutation`. | Permutation Backtracking | Mod. 05
- **L727:** `"unique subsets/perms with duplicates"` | Sort first; skip equal siblings at the same level. | Sorted Duplicate Pruning | Mod. 05
- **L728:** `"N-Queens"`, `"generate parentheses"`, `"Sudoku"` | Abort partial branches as soon as a rule breaks. | Constraint-Pruned Backtracking | Mod. 05

## Module Registry & Complexity Reference
- **L857 (Module Registry):** `05. Recursion & Backtracking` — Call stack, choose/explore/undo, pruning, subsets, permutations, combinations, N-Queens.
- **L898 (Complexity Reference):** Backtracking Subsets / Perms (Mod. 05) | $O(N \cdot 2^N)$ / $O(N \cdot N!)$ | $O(N)$ | Listing every valid configuration ($N \le 20$).
- **L953 (Glossary):** Backtracking vs. Dynamic Programming vs. Greedy: Backtracking explores and undoes all valid branches; DP caches overlapping subproblems; Greedy commits irreversibly via an Exchange Argument.
