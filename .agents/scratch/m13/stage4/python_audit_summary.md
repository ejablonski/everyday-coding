# Full Post-Rewrite Python Math Audit — `m13` (`learning_materials/13.two_pointers_and_sliding_window.tex`)

Executed on `2026-12-26` independently verifying all retained and newly authored numerical examples, diagrams, formulas, and exercises in the Stage-3B rewritten monograph.

## Result: **35 / 35 Checks PASSED (0 Failures)**

| # | Scope Verified | Status |
|---:|---|---|
| 1 | Prereq closed-window lengths (`[2,4]->3`, `[3,3]->1`, empty `L=R+1->0`) | PASS |
| 2 | Pair counts `C(4,2)=6`, `C(10^5,2)=4,999,950,000` | PASS |
| 3 | Sec. 1.2 Burst Shrink (`[1,1,1,1,1,1,1,1,10]`, sum `<=10`: `8` shrinks at `R=8`, total `17 <= 18`) | PASS |
| 4 | Sec. 2.1 & `fig:m13_converging_grid` (`[1,3,4,6,8,11], T=10` -> 5-step staircase to `(2,3)`) | PASS |
| 5 | Sec. 2.1 Bulk pairs `<= 10` (`[1,3,4,6,8,11]` -> `7` vs. brute force) | PASS |
| 6 | Sec. 2.1 Valid triangles (`[2,3,4,5]` -> `3` vs. brute force) | PASS |
| 7 | Sec. 2.1 Duplicate multiplicity pairs summing to `6` (`[1,2,2,3,3,3,4,4,5]` -> `1*1 + 2*2 + C(3,2) = 8`) | PASS |
| 8 | Sec. 2.2 Three-Sum trace (`[-2,-2,-1,0,0,2,2]` -> `{(-2,0,2)}`) | PASS |
| 9 | Ex. 4.1 Three-Sum (`[-2,0,0,2,2,-2,1,-1]` -> `{(-2,0,2), (-1,0,1)}`) | PASS |
| 10 | Sec. 2.3 Container 4-wall experiment (`[1,5,4,3]` -> `6`) | PASS |
| 11 | Sec. 2.3 Container Watch-Out (`[1,8,2,3]` -> true `6` vs. taller-wall bug `3`) | PASS |
| 12 | Ex. 4.2 Container (`[1,8,6,2,5,4,8,3,7]` -> `49` at `(1,8)`) | PASS |
| 13 | Sec. 2.3 Rain Water warm-up (`[2,0,3,1,2]` -> `3` vs. brute force) | PASS |
| 14 | `fig:m13_trapping_rainwater` & Ex. 4.3 (`[4,2,0,3,2,5]` -> `0+2+4+1+2+0 = 9` vs. brute force) | PASS |
| 15 | Sec. 2.4 Dedup overwrite bug (`[1,1,1,2,2], k=2`: `A[w-2] -> [1,1,2,2]` (`w=4`), buggy `A[r-2] -> [1,1,2]` (`w=3`)) | PASS |
| 16 | Sec. 2.5 Half-open Dutch Flag (`[2,1,0,2,0]` -> `[0,0,1,2,2]` in 5 steps) | PASS |
| 17 | `fig:m13_dutch_flag` & Ex. 12 Half-open Dutch Flag (`[2,0,2,1,1,0]` -> `[0,0,1,1,2,2]` in 6 steps) | PASS |
| 18 | Half-open Dutch Flag all-`2`s (`[2,2,2]` -> `[2,2,2]` in 3 steps, zero unsigned underflow) | PASS |
| 19 | Sec. 2.6 Interval Intersection (`{[0,2],[5,10],[13,23]} \cap {[1,5],[8,12],[15,24]} = {[1,2],[5,5],[8,10],[15,23]}`) | PASS |
| 20 | Sec. 2.7 Floyd speed `1 & 3` counterexample (`0->1->2->3->4->1`: meet at `t=2`, node `2`, Phase 2 never collides) | PASS |
| 21 | `fig:m13_floyd_cycle` (`mu=2, lam=4`: meet `t=4` at `4`, entry `2`, `K=100 -> 4`) | PASS |
| 22 | Ex. 4.4 Floyd Duplicate (`[2,6,4,1,3,1,5]`: `mu=4, lam=3`, meet `t=6` at `5`, entry `1`) | PASS |
| 23 | Ex. 13 Floyd (`mu=3, lam=5`: meet `t=5` at `5`, entry `3`, `K=100 -> 5`) | PASS |
| 24 | Sec. 3.1 Anagrams (`"aab"/"ab" -> [1]`, `"cbaebabacd"/"abc" -> [0, 6]`) | PASS |
| 25 | `fig:m13_fixed_window` Complementary (`[2,1,5,1,3,2], K=2`: total `14`, min inner `9`, max outer `5`) | PASS |
| 26 | Sec. 3.1 Circular window (`[5,-2,3,4], K=3` -> max sum `12`) | PASS |
| 27 | Sec. 3.2 Template A at most `1` zero (`[1,0,1,1,0,0,1]` -> max len `4`) | PASS |
| 28 | Sec. 3.2 `"abba"` `last_plus_one` jump (`std::max -> 2` vs. buggy missing `std::max -> 3`) | PASS |
| 29 | Sec. 3.2 Non-shrinking high-water-mark (`"AABCAA", K=1` -> `3` vs. brute force) | PASS |
| 30 | Sec. 3.3 `"ABBC"/"ABC"` (`"ABBC"`, len `4`) & Ex. 4.5 `"ADOBECODEBANC"/"ABC"` (`"BANC"`, len `4`) | PASS |
| 31 | Ex. 4.7A Disguised Cards (`[6,2,3,4,7,2,1,7,1], K=3`: total `33`, min inner-6 `19`, max outer `14`) | PASS |
| 32 | Ex. 4.7B Product `< 100` (`[10,5,2,6]` -> per-`R` `[1,2,2,3]`, sum `8`) | PASS |
| 33 | Ex. 4 Move Zeros (`[0,3,0,1,5,0,2]`: stable `[3,1,5,2,0,0,0]`, unstable `[2,3,5,1,0,0,0]` in `3` swaps) | PASS |
| 34 | Ex. 6 Fresh Template B (`[1,0,4,2,1,5,1], sum >= 6` -> best len `2`) | PASS |
| 35 | Ex. 7 Fresh Exact/At-Least `2` Distinct (`[2,1,2,3,2]`: `atMost(2)=11, atMost(1)=5, exact(2)=6, atLeast(2)=10`) | PASS |
