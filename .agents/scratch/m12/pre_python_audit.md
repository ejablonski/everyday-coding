# Pre-Rewrite Python Math Audit — `m12` (`learning_materials/12.bit_manipulation_and_bitmasks.tex`)

Executed on `2026-12-26` against all 14 items in Scholar's `[VERIFY-IN-PYTHON]` Appendix (existing tables, traces, formulas, exercises, Blocker counterexamples, and all proposed Stage-2 expansion theorems/algorithms). Temporary script deleted immediately after execution.

## Summary
- **Total Suites Executed:** `24 / 24` **PASSED**
- **Pre-Existing Scholar `[BLOCKER]` Defects Confirmed Programmatically:** `3 / 3`
  1. **Blocker #1 (Ex 11(2) & L1185 `INT_MAX / 2` overflow claim):** Confirmed `INT_MAX = 2,147,483,647`, `INF = INT_MAX // 2 = 1,073,741,823`, and `INF + INF = 2,147,483,646 = INT_MAX - 1 < INT_MAX`. Signed 32-bit overflow is mathematically impossible with `INT_MAX / 2`.
  2. **Blocker #2 (Missing `$A, B \ge 0$` precondition in Sec. 2.5 & Ex 14):** Confirmed two's complement counterexample `$A = -3, B = 2 \implies A \mathbin{\&} B = 0, A \mid B = -1$`: sum identity holds (`$0 + (-1) = -1 = -3 + 2$`), but `$A \mathbin{\&} B = 0 > -3$` and `$0^2 + (-1)^2 = 1 < 13 = (-3)^2 + 2^2$`. Exhaustive check over `$0 \le A, B < 64$` confirmed `$(A')^2 + (B')^2 - (A^2 + B^2) = 2(A - A')(B - A') \ge 0$` holds for all non-negative pairs.
  3. **Blocker #3 (Sol. 1 one's-complement phrasing):** Confirmed `~13 & 0xFF = 0b11110010`, which equals `$-13$` in one's complement and `$-14$` only when interpreted under two's complement; `-13 & 0xFF = 0b11110011`.

## Detailed Verification Log
1. **Powers of Two Table (`tab:powers_of_two`):** `PASS` — All 32 exact values `$2^0 \dots 2^{31}$`, all 19 three-significant-figure roundings (`$2^{11} \dots 2^{29}$`), and `$2^{31} - 1 = 2{,}147{,}483{,}647$` exact (`0` mismatches).
2. **Binary & 4-bit/8-bit Two's Complement Examples:** `PASS` — `$1011_2 = 11$`, `$101011_2 = 43$`, 4-bit `$1111 = -1, 1101 = -3, 1010 = -6, 1000 = -8$`, `$(\sim 1000_2 + 1) \bmod 16 = 1000_2$`, `$5 + (-3) = +2$`, `$(-2) + (-3) = -5$`.
3. **Bitwise Truth Table (AND/OR/XOR/NOT):** `PASS` — All 4 rows verified.
4. **Lowest Set Bit Isolation:** `PASS` — `$x = 44 \to 4$` + exhaustive check of `$x \mathbin{\&} ((\sim x + 1) \bmod 2^{16})$` over `$[0, 1024]$`.
5. **Brian Kernighan Traces & Power-of-Two:** `PASS` — `$12 \to 8 \to 0$`, `$52 \to 48 \to 32 \to 0$`, exhaustive equivalence with `popcount == 1` over `$[0, 1024]$`.
6. **C++23 `<bit>` `uint8_t` Table & `bit_ceil` UB Bound:** `PASS` — Outputs for `$0, 1, 12, \texttt{0b10110}, \texttt{0b10100}$` exact; `bit_ceil(x) == 256 > 255` for all `$x \in [129, 255]$`.
7. **Prefix XOR Figure (`A = [4, 7, 2, 9, 5, 1]`):** `PASS` — `$P = [0, 4, 3, 1, 8, 13, 12]$`, `$P[2] \oplus P[5] = 14 = 2 \oplus 9 \oplus 5$`.
8. **Column Ledger Ex 5 & Reachability:** `PASS` — Exhaustive BFS over all `11` reachable states of `[2, 6, 5, 8]` confirms global optimum `$15^2 + 6^2 = 261$`; concrete 3-swap path `[2,6,5,8] -> [2,4,7,8] -> [2,4,0,15] -> [0,6,0,15]` verified; Blocker #2 counterexample confirmed.
9. **Submask Enumeration & `$3^N$` Identity:** `PASS` — `$\sum_{k=0}^3 \binom{3}{k} 2^k = 27 = 3^3$`, `$3^{15} = 14{,}348{,}907$`, `$4^{15} = 1{,}073{,}741{,}824$`, `mask = 11` sequence `[11, 10, 9, 8, 3, 2, 1, 0]`, exhaustive check over all `mask in [0, 255]`.
10. **Gosper's Hack:** `PASS` — `$N = 6, K = 3$: $22 \to 25$` (`$c = 2, r = 24, r \oplus \text{set} = 14$`), exhaustive match against brute force for all `$0 \le k \le n \le 12$`, and 64-bit boundaries `$(64, k)$` for `$k \in \{0, 1, 63, 64\}$`.
11. **TSP Arithmetic & Blocker #1:** `PASS` — `$20! = 2{,}432{,}902{,}008{,}176{,}640{,}000$`, 3-city tour `$= 45$`, Blocker #1 confirmed.
12. **Worked Examples 1 & 2:** `PASS` — `[4,1,2,1,2] -> 4`; `[1,2,1,3,2,5] -> (X=6, diff=2, G0=5, G1=3)`.
13. **All 14 Existing Exercise Answers:** `PASS` — Ex 1–14 arithmetic verified; Blocker #3 confirmed.
14. **Proposed Stage-2 Expansions (`14a`–`14k`):**
    - `14a` Dominance Law (`$k = 0 \dots 32$`) & Arithmetic-Bitwise Bridge Identities + overflow-free midpoint over `$[0, 255]^2$`: `PASS`.
    - `14b` Period-4 Consecutive XOR `$0 \oplus \dots \oplus n$` over `$0 \le n \le 1000$`: `PASS`.
    - `14c` Range Bitwise AND `[L, R]` (brute force == Kernighan == `$O(1)$` common prefix) over `$0 \le L \le R < 128$`: `PASS`.
    - `14d` Pairwise Bitwise Sums (`XOR`/`AND`/`OR`) Column Ledger vs. `$O(N^2)$` on `$N = 80$`: `PASS`.
    - `14e` Subarray XOR `== K` (`cnt = 117`) & Parity Bitmask Longest Palindrome-Rearrangeable Substring (`len = 7`) vs. brute force: `PASS`.
    - `14f` Bitwise OR Suffix Monotonicity (Log-Trick vs. `$O(N^2)$`, `cnt = 40`, `max_distinct = 5 <= 7`): `PASS`.
    - `14g` Linear XOR Basis (`insert`, `max_xor = 255`, `rank = 8`, `can_form` over all `$256$` targets vs. `$2^{10}$` subsets): `PASS`.
    - `14h` Binary Gray Code 1-bit transition & inverse recovery over `$0 \le i < 1024$`: `PASS`.
    - `14i` 1D `popcount`-Compressed Assignment DP vs. `$N!$` brute force (`$N = 6$`): `PASS`.
    - `14j` `$O(3^N)$` Submask Partition DP vs. `$O(N \cdot 2^N)$` bin-packing DP (`$N = 8, \text{min\_bins} = 4$`): `PASS`.
    - `14k` SOS DP `$O(N \cdot 2^N)$` vs. `$O(3^N)$` brute-force submask sums (`$N = 10$`): `PASS`.
