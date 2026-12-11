# Stage 4 Post-Rewrite Independent Python Math Audit — `m01` (`01.combinatorics_permutations.tex`)

**Date:** 2026-12-11
**Result:** **32 / 32 suites PASS, 0 FAIL** (every baseline and newly added numerical trace, formula identity, worked example, and exercise solution independently verified in Python).

## Verified Suites
1. **Prereqbox:** `10! = 3,628,800`, `20! < 2^63 - 1 < 21!`, `\sum_{i=1}^4 i^2 = 30`, `7!/4! = 210`, `\lceil 13/12 \rceil = 2`, `\lceil 25/12 \rceil = 3`.
2. **Sec 1.1 (3-digit even distinct-digit numbers):** Brute-force count `328` == `72 + 256` (`9*8*1 + 8*8*4`).
3. **Sec 1.2 (Pigeonhole subarray sum divisible by `n`):** `a = [2, 5, 1, 6]`, `n = 4` -> prefix sums `[0, 2, 7, 8, 14]`, mods `[0, 2, 3, 0, 2]`, subarrays `[2, 5, 1] = 8`, `[5, 1, 6] = 12`.
4. **Sec 1.3 (Complementary counting direct vs. complement):** `225 + 26 + 1 = 252 = 900 - 648`.
5. **Sec 2.1 (Permutations, Repetition & Adjacency):** `P(10,3) = 720`, `3^4 = 81` vs. `4^3 = 64`, 5 friends together `4! * 2! = 48` + apart `3! * P(4,2) = 72` = `120 = 5!`.
6. **Sec 2.2 (Multiset):** `"MISSISSIPPI" = 11! / (4! 4! 2! 1!) = 34,650`.
7. **Sec 2.3 (Derangements & Partial Derangements):** `D_0..D_5 = [1, 0, 1, 2, 9, 44]`; `\sum_{k=0}^4 C(4,k) D_{4-k} = 9 + 8 + 6 + 0 + 1 = 24 = 4!`.
8. **Sec 2.5 (Factoradic Telescoping, Unranking & Ranking):** `\sum_{i=0}^3 i * i! = 23 = 4! - 1`; `k = 13` (14th perm) `<->` `3142` (`2*3! + 0*2! + 1*1! + 0*0! = 13`).
9. **Sec 2.6 (Binomial Identities):** Vandermonde (`0 <= m, n <= 8`), Hockey-Stick (`0 <= r <= n <= 9`), Symmetry, Pascal verified exhaustively.
10. **Sec 2.7 (Manhattan Lattice Paths & Waypoint Avoidance):** `(0,0)->(3,2) = C(5,3) = 10`; avoiding `(1,1)` = `10 - C(2,1)*C(3,2) = 10 - 6 = 4`.
11. **Sec 2.8 (Binomial Theorem & Parity):** Even-size subset sum == odd-size subset sum == `2^(n-1)` for `1 <= n <= 10`.
12. **Sec 2.9 (Stars & Bars, Lower Bounds, Gaps):** 4 scoops/3 flavors `C(6,2) = 15`; cookies `C(9,2) = 36` vs. `3^7 = 2,187`; lower bounds `(2,1,1)` -> `C(8,2) = 28`; non-adjacent `k=3` from `n=6` -> `C(4,3) = 4`.
13. **Sec 2.10 (PIE, Derangements & Bitmask Table):** `[1, 60]` divisible by `2, 3, 5` -> `44` (coprime `16`), 7-mask sum `30+20-10+12-6-4+2 = 44`; `D_4 = 9`.
14. **Sec 2.11 (Catalan):** `C_0..C_6 = [1, 1, 2, 5, 14, 42, 132]`.
15. **Sec 2.12 (Stirling 2nd Kind, Bell, Surjections PIE):** `S(4,2) = 7`, `B_3 = 5`, `B_4 = 15` (matches `\sum C(3,k) B_k`), `B_10 = 115,975`; surjections `n=4, k=2` -> `16 - 2 = 14 = 2! * S(4,2)`.
16. **Sec 3 (Combinatorial DP — Unsigned Stirling 1st Kind):** `c(3, 1..3) = [2, 3, 1]`, `c(4, 2) = 11`, row sum `6 + 11 + 6 + 1 = 24 = 4!`.
17. **Sec 4 (Worked Examples 4.1–4.6):**
    - Ex 4.1 Committee: `1287 - 56 - 350 = 881` == direct `560 + 280 + 40 + 1`.
    - Ex 4.2 Secret Santa: `D_4 = 9`; exactly 1 fixed point among 5 = `C(5,1) * D_4 = 45`.
    - Ex 4.3 Upper-bounded Stars & Bars (`x1+x2+x3=10, 0<=xi<=4`): brute-force `6` == PIE `66 - 63 + 3 = 6`.
    - Ex 4.4 4-Key BSTs: `C_4 = 14`.
    - Ex 4.5 Cron PIE (`[1, 120]` div by `4, 6, 9`): brute-force `47` == `(30+20+13) - (10+3+6) + 3 = 47` (quiet `73`).
    - Ex 4.6 4-Building Skyline: `c(4, 2) = 11`.
18. **Sec 5.3 (Inverse-Factorial Sweep & Lucas's Theorem):** `M = 7, i = 2` -> `6 * 3 mod 7 = 4`, `2! * 4 mod 7 = 1`; Lucas `C(12,7) mod 5 = C(2,1)*C(2,2) = 2` (`792 mod 5 = 2`); `C(10,3) mod 5 = C(2,0)*C(0,3) = 0` (`120 mod 5 = 0`).
19. **Sec 7 (Integer Partitions):** `p(5, 2) = 2` (`4+1`, `3+2`).
20. **Exercises 1–14 (including upgraded Ex 4, Ex 5, Ex 6, Ex 12):**
    - Ex 1 (`15, 8, 3250`), Ex 2 (`1, 1, 3; 1, 6`), Ex 3 (`2341`, trap `2413`).
    - **Ex 4 (upgraded):** Part 1 `C(11,2) = 55`; Part 2 (`x1+x2+x3 <= 10`) brute-force `286` == `C(13,3) = 286`.
    - **Ex 5 (upgraded):** `[1, 100]` div by `4, 6, 9`: brute-force `39` == `(25+16+11) - (8+2+5) + 2 = 39` (none `61`).
    - **Ex 6 (upgraded):** Change-free `$5/$10` booth (`n=4`) `C_4 = 14 = C(8,4) - C(8,3)`.
    - Ex 7–11, 13–14: all match baseline verified answers (`dp[3][2]=4`, overflow at `i=13`, `84/24/7`, `[[1,2]]`, `35/18/17`, boundaries, `[1,4,10,20]`).
    - **Ex 12 (upgraded):** `D_5 = 44`, `44/120 = 11/30 ~ 0.3667` (`|1/e - 11/30| < 0.0013`), Part 2 `C(5,1)*D_4 = 45`.
