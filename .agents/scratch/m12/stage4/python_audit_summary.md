# Stage 4 Post-Rewrite Python Math Audit Summary — `m12` (`learning_materials/12.bit_manipulation_and_bitmasks.tex`)

Executed on `2026-12-26` against every numerical claim, formula check, diagram trace, worked example (`Ex. 4.1`–`4.7`), and exercise answer (`ex1`–`ex14`) in the Stage-3B rewritten `learning_materials/12.bit_manipulation_and_bitmasks.tex`. Temporary audit script deleted immediately after execution.

## Result
- **Total Suites Executed:** **`22 / 22` PASSED (`0` failures)**

## Suite-by-Suite Verification Log
1. **Sec. 1.1 Binary & Dominance Law:** `$101011_2 = 43$`; `$\sum_{i=0}^{k-1} 2^i = 2^k - 1$` verified for `$k = 1 \dots 32$` (`[1, 3, 7, 15]` for `$k = 1 \dots 4$`); `$2^{24} = 16 \cdot 2^{20} = 16{,}777{,}216$`. `PASS`
2. **Sec. 1.2 4-Bit Two's Complement Odometer:** `$1111_2 = -1$`; `$+5 + (-3) \equiv +2 \pmod{16}$`; `$(-2) + (-3) \equiv -5 \pmod{16}$`; `$+3 \to 1101_2$`, `$+6 \to 1010_2$`, `$-8 = 1000_2 \xrightarrow{\sim + 1} 1000_2$` (`$-8 \equiv +8 \pmod{16}$`). `PASS`
3. **Sec. 2.1 Primitives, Range Mask & Arithmetic Shift:** On `$x = 10 = 1010_2$`: `test(1)=1`, `set(2)=14`, `clear(3)=2`, `toggle(0)=11`; range mask `((1<<3)-1)<<2 = 28`; `(-5) >> 1 = -3` (`11111011_2 -> 11111101_2`) vs. truncating `-5 / 2 = -2`. `PASS`
4. **Sec. 2.2 LSB Isolation:** `$44 = 00101100_2 \to \sim 44 = 11010011_2 \to -44 = 11010100_2 \to 44 \mathbin{\&} (-44) = 4$`; exhaustive unsigned `x & (~x + 1)` over `$[0, 1024]$`. `PASS`
5. **Sec. 2.3 Kernighan & Range Bitwise AND:** `$12 \to 8 \to 0$`; `$[26, 30]$`: `$30 \to 28 \to 24 = 26 \mathbin{\&} 27 \mathbin{\&} 28 \mathbin{\&} 29 \mathbin{\&} 30$`; exhaustive agreement between Kernighan and `$O(1)$` common-prefix formula over `$0 \le L \le R < 128$`. `PASS`
6. **Sec. 2.4 C++23 `<bit>` `uint8_t` Table:** Outputs for `0, 1, 12` exact (`(8,8,0,0,1)`, `(7,0,1,1,1)`, `(4,2,4,8,16)`); `bit_ceil(128) = 128`, `bit_ceil(129) = 256 > 255` (smallest UB input). `PASS`
7. **Sec. 2.5 XOR Invariants, Two-Unique, Period-4 & Prefix XOR:** `[4,1,2,1,2] -> 4`; `[7,3,7,5] -> X=6, diff=2 -> {5, 3}`; Period-4 `$f(0 \dots 7) = [0, 1, 3, 0, 4, 1, 7, 0]$` verified against brute force for `$n = 0 \dots 499$`; `$A = [4,7,2,9,5,1] \to P = [0,4,3,1,8,13,12]$`, `$P[2] \oplus P[5] = 14$`. `PASS`
8. **Sec. 2.6 Midpoint, Pairwise XOR & Negative Counterexample:** `$(13 \mathbin{\&} 6) + ((13 \oplus 6) \gg 1) = 9$`; Pairwise XOR on `[1, 3, 5] = 12`; negative counterexample `$A = -3, B = 2 \implies A' = 0, B' = -1$, $0^2 + (-1)^2 = 1 < 13$`. `PASS`
9. **Sec. 2.7 Bitwise Log-Trick OR:** `$A = [1, 2, 4, 2], T = 6$` step-by-step suffix lists exact, total `$= 3$` matching brute force. `PASS`
10. **Sec. 2.8 Linear XOR Basis:** `[5, 7, 2]` -> `basis[2]=5, basis[1]=2`, `rank=2`, `max_xor=7`. `PASS`
11. **Sec. 3.1–3.3 Set Ops, `$3^N$`, Gosper & Gray Code:** `$S_1 = 5, S_2 = 6$` (union `7`, inter `4`, diff `1`, symdiff `3`, comp `10`); `$\sum_{k=0}^3 \binom{3}{k} 2^k = 27 = 3^3$`; Gosper `$22 \to 25$`; Gray `$N = 3$`: `[0,1,3,2,6,7,5,4]`, decode `6 -> 4`. `PASS`
12. **Sec. 3.4–3.6 Assignment, SOS DP & `std::bitset`:** Assignment `$N = 2$` `[[5,2],[3,8]] -> 5`; SOS DP `[1,2,3,4] -> [1,3,4,10]`; `std::bitset` subset sums on `[2,3,5]` `= {0,2,3,5,7,8,10}`. `PASS`
13. **Ex. 4.1 (Two-Unique with Negatives):** `[5,-2,5,3,-2,-6]` -> `$X = 11111001_2$`, `diff = 1`, uniques `{3, -6}`. `PASS`
14. **Ex. 4.2 (26-Bit Parity Palindrome):** `"xabacb"` -> longest palindrome-rearrangeable substring `"abacb"`, length `5`. `PASS`
15. **Ex. 4.3 (Column Ledger Bit Migration):** `[2,6,5,8] -> [2,4,7,8] -> [2,4,0,15] -> [0,6,0,15]`, `$15^2 + 6^2 = 261$`. `PASS`
16. **Ex. 4.4 (Linear XOR Basis):** `[12, 10, 6, 15]` -> `basis[3]=12, basis[2]=6, basis[1]=3`, `rank=3`, `max_xor=15`, `can_form(9)=true`, `can_form(4)=false`, `$2^3 = 8$` distinct XORs. `PASS`
17. **Ex. 4.5 (1D Assignment DP):** `[[9,2,7],[6,4,3],[5,8,1]]` -> full table `[0,9,2,8,7,12,5,9]`, optimal `= 9` matching `$3!$` brute force. `PASS`
18. **Ex. 4.6 (4-City TSP DP, synced to `fig:m12_tsp_bitmask_dp`):** `dp[15][1]=13 (+4=17)`, `dp[15][2]=12 (+2=14)`, `dp[15][3]=10 (+4=14)`, optimal `= 14` matching brute force. `PASS`
19. **Ex. 4.7 (`$O(3^N)$` Bin Packing):** `$w = [2, 4, 3, 5], C = 7$` -> greedy first-fit `= 3` bins vs. Submask DP `= 2` bins. `PASS`
20. **Exercises `ex1`–`ex4`:** `-13 = 11110011_2` (`+13+(-13) = 0`, `+20+(-13) = +7`); `12 & -12 = 4`, `40 & -40 = 8`; `$5 \oplus \dots \oplus 10 = f(10) \oplus f(4) = 15$`; buggy insert-before-query on `[3, 3], target = 0` returns `3` instead of `1`. `PASS`
21. **Exercises `ex6`–`ex7`:** `$3^2 = 9$` pairs; Gosper `$7 \to 11 \to 13$`; Gray `$G(3) = 2, G(4) = 6, G(3) \oplus G(4) = 4 = 2^2$`. `PASS`
22. **Exercises `ex10`, `ex13`, `ex14`:** `[5, -3, 5, 5]` 4-bit mod-3 columns `[4, 0, 4, 1] -> -3`; `A = [3,1,4,6,2] -> P = [0,3,2,6,0,2]` (`range_xor(1,3)=3`, `range_xor(2,4)=0`), `[4,2,4,6,2,3] -> {6, 3}`; `$A=6, B=5 -> A'=4, B'=7$`, `$65 - 61 = 4 = 2(2)(1)$`. `PASS`
