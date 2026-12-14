## Reviewer Report: The Scholar — learning_materials/05.recursion_and_backtracking.tex

### [BLOCKER]
- **Location:** Lines 1231, 1245 (and Line 1170) | **Issue/Proposal:** Direct space-complexity contradiction: Line 1231 defines table space as auxiliary working space ("call stack + state buffer + lookup flags"), and Line 1245 claims $O(n)$ for N-Queens, yet `solve_n_queens` (Line 1170) allocates an $n \times n$ `board` state buffer (`std::vector<std::string>(sz, std::string(sz, '.'))`), consuming $\Theta(n^2)$ auxiliary space. | **Fix/Justification:** Either update Line 1245 to $O(n^2)$ (noting $O(n)$ is achievable by storing a 1D `queen_col[row]` array and materializing the $n \times n$ board only at the base case), or refactor `solve_n_queens` to use a 1D column vector.

### [MAJOR]
- **Location:** Lines 1245, 1144–1162 | **Issue/Proposal:** N-Queens time complexity is listed as "$O(n!)$ worst" without justification, yet `backtrack_queens` loops over all $n$ columns at every node and copies an $n \times n$ board ($O(n^2)$) per solution. | **Fix/Justification:** From column uniqueness alone, the tree has $\sum_{r=0}^n \frac{n!}{(n-r)!} \le e \cdot n!$ nodes, giving $O(n \cdot n!)$ (plus $O(n^2 \cdot Q(n))$ output copying); state $O(n \cdot n!)$ or explicitly justify how diagonal pruning lowers the node count.
- **Location:** Lines 1314, 1388 | **Issue/Proposal:** Unsound pruning in Exercise 9(1): the prompt says "$n = 15$ integers" (allowing negatives, unlike Part (2)'s "positive integers"), yet Solution 9(1) prescribes "sum pruning". Naive `current_sum > T` pruning fails with negatives (e.g., `nums = [-5, -3]`, $T = -8$ has root sum $0 > -8$ and prunes the valid subset). | **Fix/Justification:** Restrict Exercise 9(1) to positive (or non-negative) integers, or state in Solution 9(1) that prefix-sum pruning is only sound on sorted non-negative tails (or with suffix min/max bounds).
- **Location:** Lines 420–426 | **Issue/Proposal:** Law 2 ("moves the state strictly closer to a base case") is mathematically insufficient for termination without a well-founded ordering (e.g., $n \mapsto n - 2$ from odd $n$ skips `n == 0`), and Law 3 ("combine the smaller subproblem's return value") excludes `void` state-mutating backtracking functions. | **Fix/Justification:** Require a strictly decreasing non-negative integer measure (ranking function) reaching a covered base set, and broaden Law 3 to include combining return values or mutating shared state.
- **Location:** Lines 1233–1247 | **Issue/Proposal:** Canonical complexity bounds in Section 7 ($O(k \cdot \binom{n}{k})$ for Combinations, $O(n \cdot n!)$ for Permutations, $O(n \cdot C_n)$ for Generate Parentheses) are stated in the table without prose justification. | **Fix/Justification:** Add concise prose derivations: Combinations achieves $O(k \cdot \binom{n}{k})$ (for $k \ge 1$) *only* because tail pruning guarantees every call reaches a leaf (unpruned is $O(2^n)$); Permutations pays $O(n)$ per internal node scanning `used[]` plus $O(n)$ per leaf copy; Generate Parentheses copies $C_n$ length-$2n$ leaves with zero dead ends.
- **Location:** Lines 583–589 | **Issue/Proposal:** The Generate Parentheses prefix rules ($\text{open} < n$, $\text{close} < \text{open}$) are motivated by $n = 1, 2$ examples, but *sufficiency* is never proved—leaving unproved why no valid prefix ever leads to a dead end. | **Fix/Justification:** Add a 2-sentence proof: any prefix with $0 \le \text{close} \le \text{open} \le n$ completes validly by appending $(n - \text{open})$ `'('` then $(n - \text{close})$ `')'`; also note $n = 0$ yields $C_0 = 1$ (`{""}`).
- **Location:** Lines 1341–1343, 1411–1413 | **Issue/Proposal:** Solution 14's complement-pairing proof ("$2^{n-1}$ pairs" of size $n$) omits the precondition $n \ge 1$; at $n = 0$, $\emptyset = U \setminus \emptyset$ is self-complementary and $2^{-1} = 1/2$ is not an integer pair count. | **Fix/Justification:** State $n \ge 1$ for the pairing bijection (giving $n \cdot 2^{n-1}$ copied elements) and note $n = 0$ trivially copies $0$ elements in $O(1)$ time.
- **Location:** Lines 329, 348, 429, 1353 | **Issue/Proposal:** Off-by-one ambiguity in depth $d$: Line 329 defines $d$ as "number of steps [edges] from root to leaf", whereas Line 348 defines $d$ as "maximum live frames on the stack [nodes = edges + 1]", causing `power(2, 4)` to have 4 steps vs. 5 frames (Sol. 1). | **Fix/Justification:** Distinguish tree edge-depth $d$ from peak live stack frames ($d + 1$) consistently across the prereqbox, Section 1 notation box, and Fig. 1.

### [EXPANSION]
- **Location:** Lines 694–736 | **Issue/Proposal:** Duplicate-skipping rules (Subsets II `i > start` and Permutations II `!used[i-1]`) are traced on $n = 3$ examples without a general soundness/completeness argument or multiset cardinality formulas. | **Fix/Justification:** Add a concise canonical-representative proof (each unique multiset subset/permutation is emitted in strict left-to-right index order of equal elements), state exact counts $\prod_j (m_j + 1)$ and $\frac{n!}{\prod_j m_j!}$, and contrast `!used[i-1]` (zero dead ends) vs. `used[i-1]` ($n+1$ vs. $2^n$ nodes on $n$ identical elements).
- **Location:** Lines 414–426 | **Issue/Proposal:** Section 1 warns about stack overflow without introducing *tail recursion* or the formal *induction–recursion duality*. | **Fix/Justification:** Add a compact subsection contrasting non-tail `n * fac(n - 1)` ($O(n)$ frames) against tail-recursive accumulator form (`fac(n - 1, acc * n)`, directly convertible to an $O(1)$-space loop), and note that proving a recursive function correct mirrors mathematical induction.
- **Location:** Lines 547–575 | **Issue/Proposal:** The Universal Template (Section 2.2) only shows leaf-recording backtracking (`if (is_complete)` + `return`), and Branch-and-Bound (Section 2.3) only mentions "positive edge weights". | **Fix/Justification:** Note the preorder/every-node recording variant used in Subsets (Section 5.3), and state the general soundness criterion for Branch-and-Bound: an *admissible* lower-bound estimator (never overestimates remaining cost; non-negative edge weights are a special case).

### [MINOR]
- **Location:** Lines 319–323, 1242 | **Issue/Proposal:** The formula $\binom{n}{k} = \frac{n!}{k!(n-k)!}$ omits the integer precondition $0 \le k \le n$ (and $\binom{n}{k} = 0$ otherwise); Table 7's $O(k \cdot \binom{n}{k})$ evaluates to $O(0)$ at $k = 0$. | **Fix/Justification:** State $0 \le k \le n$ on Line 320 and write $O(1 + k \cdot \binom{n}{k})$ (or note $k \ge 1$) in Section 7.
- **Location:** Lines 461, 504 | **Issue/Proposal:** Fibonacci gives $\phi \approx 1.618$ without its exact closed form or exact call count. | **Fix/Justification:** Write $\phi = \frac{1 + \sqrt{5}}{2} \approx 1.618$ and note the exact call count $T(n) = 2F_{n+1} - 1$ ($T(4) = 9$, matching Fig. 2).
- **Location:** Lines 331, 1384 | **Issue/Proposal:** Unsigned wrap-around states $2^{64} - 1$ unconditionally for `std::size_t`. | **Fix/Justification:** Qualify as "$2^{64} - 1$ on 64-bit platforms (`SIZE_MAX`)".
- **Location:** Lines 1206, 1270 | **Issue/Proposal:** Line 1206 compares a dimensionless integer ($2^{100}$) to a time duration ("exceeds the age of the universe"); Line 1270 conflates "Subset" with "Power Set" in one glossary entry. | **Fix/Justification:** Write "$2^{100}$ operations at $10^9$/sec exceeds the age of the universe", and separate *Subset* (one selection) from *Power Set* (the set of all $2^n$ subsets).
- **Location:** Lines 360, 1329 | **Issue/Proposal:** Line 360 says "pushes four sticky notes downward ... and unwinds upward", opposite to Fig. 1's visual arrows; Exercise 12's prompt omits the strictly-positive candidate precondition (`nums[i] > 0`, since `0` causes infinite recursion). | **Fix/Justification:** Align Line 360's wording with Fig. 1 (pushes upward onto the stack, unwinds downward) and state strictly positive candidates in Exercise 12's prompt.

---

### [VERIFY-IN-PYTHON] Appendix
The Coordinator must independently verify the following numerical traces, identities, and exercise answers in Python during Stage 2 & Stage 4:

1. **Combinatorial Tables & Overflow Bounds (Lines 317–324, 443–457, 528, 534, 668, 885):**
   - $2^n$ and $n!$ for $n \in \{0, 3, 5, 10, 15, 20\}$; $9! = 362{,}880$; $12! = 479{,}001{,}600$; $20! \le 2^{63} - 1 < 21!$.
   - $\binom{4}{2} = 6$, $\binom{6}{3} = 20$.
   - Catalan numbers $C_n = \frac{1}{n+1}\binom{2n}{n}$ for $n \in \{0, 1, 2, 3, 8\}$ ($1, 1, 2, 5, 1430$); $2^6 = 64$, $2^{16} = 65{,}536$.
2. **Recursion-Tree Node & Call Counts (Lines 438–440, 461–510):**
   - Binary subset tree nodes ($n = 3$): $\sum_{k=0}^3 2^k = 15 = 2^4 - 1$.
   - Permutation tree nodes ($n = 3$): $\sum_{k=0}^3 \frac{3!}{(3-k)!} = 1 + 3 + 6 + 6 = 16$.
   - Repetition tree leaves ($n = 3$): $3^3 = 27$.
   - Naive `fib(4)`: total calls $= 2F_5 - 1 = 9$; call frequencies `fib(2)`: 2, `fib(1)`: 3, `fib(0)`: 2.
3. **Worked Examples & Algorithm Traces (Lines 591–648, 703–722, 748–871, 1073–1177):**
   - Generate Parentheses ($n = 2$): pruned tree has exactly 5 pruned branches and 2 valid leaves (`"(())"`, `"()()"`).
   - Generate Parentheses ($n = 3$): 5 strings in exact lexicographical order (`((()))`, `(()())`, `(())()`, `()(())`, `()()()`).
   - Subsets of `[1, 2]`: binary include/exclude order (`[]`, `[2]`, `[1]`, `[1, 2]`) vs. `start`-index preorder (`[]`, `[1]`, `[1, 2]`, `[2]`).
   - Subsets II on `[1, 2, 2]`: 6 unique subsets in exact visit order (`[]`, `[1]`, `[1, 2]`, `[1, 2, 2]`, `[2]`, `[2, 2]`) and exactly 2 skipped `(start, i)` pairs: `(1, 2)` and `(0, 2)`.
   - Permutations of `[1, 2, 3]`: all 6 orderings in lexicographical order.
   - Permutations II on `[1, 1, 2]`: 3 unique permutations (`[1, 1, 2]`, `[1, 2, 1]`, `[2, 1, 1]`), plus node-count comparison of `!used[i-1]` vs. `used[i-1]` on `[1, 1, 2]` and `[1, 1, 1, 1]`.
   - Combinations with tail pruning `max_pick = n - need + 1`: output matches $\binom{n}{k}$ for all $0 \le k \le n \le 6$ (and returns `{}` for $k > n$).
   - N-Queens: diagonal IDs $d_1 = r - c + n - 1$ and $d_2 = r + c$ cover $[0, 2n - 2]$ ($2n - 1$ values); exact solution counts $Q(1) = 1$, $Q(2) = 0$, $Q(3) = 0$, $Q(4) = 2$ (`[1, 3, 0, 2]` and `[2, 0, 3, 1]`), $Q(8) = 92$, $Q(13) = 73{,}712$.
4. **Pen-and-Paper Exercise Answers (Lines 1352–1413):**
   - Ex. 1: `power(2, 4) = 16`, peak 5 frames.
   - Ex. 2: $2{,}097{,}152 / 128 = 16{,}384$.
   - Ex. 4: `backtrack_subsets` on `[1, 2]` without `pop_back()` emits `[[], [1], [1, 2], [1, 2, 2]]`.
   - Ex. 7: `combinations(6, 4)` with `current.size() == 1` gives `max_pick = 4`.
   - Ex. 8: `(2 * 0 - 1) mod 2^64 = 18,446,744,073,709,551,615`.
   - Ex. 11: `(row=0, col=3)` gives `row - col = -3`; shifted range $[0, 6]$, length 7 for $n = 4$.
   - Ex. 13: `subsets({})` $\to$ `[[]]`, `combinations(3, 0)` $\to$ `[[]]`, `combinations(3, 5)` $\to$ `[]`, `solve_n_queens(2)` and `(3)` $\to$ `[]`.
   - Ex. 14: Sum of subset lengths for $n = 3$ is $12 = 3 \cdot 2^2$; verify $\sum_{k=0}^n k \binom{n}{k} = n \cdot 2^{n-1}$ for $n = 0..10$.
