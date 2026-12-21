# Project Euler — Awards

Personal workflow and full problem tracker for four **Project Euler Awards**: **Easy Prey**, **As Easy As Pi**, **Fibonacci Fever**, and **Prime Obsession**.

Total unique problems across all four awards: **91** (**12** solved, **79** prepared and unsolved).

---

## Git Workflow (Clean `master` + `WIP` Commits)

Matching the `leetcode/dsa_quest` shelf workflow, **`projecteuler/awards`** stores all prepared (unsolved) problem scaffolds so that `master` only ever receives **one clean, passing commit per solved problem**.

### 1. Start a Problem on Its Own Short-Lived Branch

Branch off `master` (not `projecteuler/awards`) and pull **only** the problem folder you are about to solve:

```bash
git switch master
git switch -c pe-14
git checkout projecteuler/awards -- ProjectEuler/14.longest_collatz_sequence/
```

Register the test file in `ProjectEuler/CMakeLists.txt`, then build and run just that problem's tests:

```bash
cmake --build build --target ProjectEulerSolutions
./build/ProjectEuler/ProjectEulerSolutions "[14]"
```

Commit freely as you work across sessions (`WIP` commits are fine—this branch will be squashed):

```bash
git add -A
git commit -m "WIP: Collatz memoization"
```

### 2. Land the Finished Solution on `master` (Single Clean Commit)

Once your tests pass and your answer is accepted on Project Euler, squash-merge into `master` and delete the temporary branch:

```bash
git switch master
git merge --squash pe-14
git commit -m "Add ProjectEuler 14 - Longest Collatz Sequence"
git branch -D pe-14
```

### 3. Update Progress / Cleanup

- Optionally check off the completed problem in `PROJECT_EULER_AWARDS.md` on `projecteuler/awards` (or delete the shelf branch once all awards are earned: `git branch -D projecteuler/awards`).
- Note: Unsolved scaffolds do **not** include final Project Euler answers (to avoid spoilers and respect Project Euler's policy). Replace the placeholder check in `*_tests.cpp` with your own example/verification assertions as you solve each problem.
- Nine problems (`22, 42, 59, 67, 79, 83, 89, 99, 107`) include their official Project Euler input `.txt` file directly inside the problem folder.

---

## Awards Progression

| Award | Progress | Notes |
| :--- | :---: | :--- |
| **Easy Prey** | 12 / 50 | Snapshot of the 50 easiest problems (sorted by Level ascending) on 2026-12-21 |
| **As Easy As Pi** | 1 / 11 | Digits of $\pi = 3.14159265358979323846\dots$ grouped as `3, 14, 15, 92, 65, 35, 89, 79, 32, 38, 46` |
| **Fibonacci Fever** | 6 / 13 | Includes both `233` ($F_{13}$) and `377` (13th distinct positive ID) to cover either indexing rule |
| **Prime Obsession** | 5 / 50 | First 50 prime problem IDs (`2` through `229`); any 50 prime IDs count |

---

## Easy Prey

*(Snapshot taken 2026-12-21 from Archives sorted by Level ascending. Difficulty rankings can shift over time.)*

- [x] **1.** [6. Sum Square Difference](https://projecteuler.net/problem=6) — `ProjectEuler/6.sum_square_difference`
- [x] **2.** [2. Even Fibonacci Numbers](https://projecteuler.net/problem=2) — `ProjectEuler/2.even_fibonacci_numbers`
- [ ] **3.** [16. Power Digit Sum](https://projecteuler.net/problem=16) — `ProjectEuler/16.power_digit_sum`
- [ ] **4.** [20. Factorial Digit Sum](https://projecteuler.net/problem=20) — `ProjectEuler/20.factorial_digit_sum`
- [x] **5.** [9. Special Pythagorean Triplet](https://projecteuler.net/problem=9) — `ProjectEuler/9.special_pythagorean_triplet`
- [x] **6.** [7. 10 001st Prime](https://projecteuler.net/problem=7) — `ProjectEuler/7.10_001st_prime`
- [x] **7.** [1. Multiples of 3 or 5](https://projecteuler.net/problem=1) — `ProjectEuler/1.multiples_of_3_and_5`
- [x] **8.** [3. Largest Prime Factor](https://projecteuler.net/problem=3) — `ProjectEuler/3.largest_prime_factor`
- [x] **9.** [5. Smallest Multiple](https://projecteuler.net/problem=5) — `ProjectEuler/5.smallest_multiple`
- [ ] **10.** [36. Double-base Palindromes](https://projecteuler.net/problem=36) — `ProjectEuler/36.double_base_palindromes`
- [ ] **11.** [52. Permuted Multiples](https://projecteuler.net/problem=52) — `ProjectEuler/52.permuted_multiples`
- [x] **12.** [4. Largest Palindrome Product](https://projecteuler.net/problem=4) — `ProjectEuler/4.largest_palindrome_product`
- [ ] **13.** [42. Coded Triangle Numbers](https://projecteuler.net/problem=42) — `ProjectEuler/42.coded_triangle_numbers`
- [ ] **14.** [48. Self Powers](https://projecteuler.net/problem=48) — `ProjectEuler/48.self_powers`
- [ ] **15.** [34. Digit Factorials](https://projecteuler.net/problem=34) — `ProjectEuler/34.digit_factorials`
- [x] **16.** [10. Summation of Primes](https://projecteuler.net/problem=10) — `ProjectEuler/10.summation_of_primes`
- [ ] **17.** [22. Names Scores](https://projecteuler.net/problem=22) — `ProjectEuler/22.names_scores`
- [ ] **18.** [30. Digit Fifth Powers](https://projecteuler.net/problem=30) — `ProjectEuler/30.digit_fifth_powers`
- [ ] **19.** [37. Truncatable Primes](https://projecteuler.net/problem=37) — `ProjectEuler/37.truncatable_primes`
- [ ] **20.** [33. Digit Cancelling Fractions](https://projecteuler.net/problem=33) — `ProjectEuler/33.digit_cancelling_fractions`
- [ ] **21.** [53. Combinatoric Selections](https://projecteuler.net/problem=53) — `ProjectEuler/53.combinatoric_selections`
- [ ] **22.** [28. Number Spiral Diagonals](https://projecteuler.net/problem=28) — `ProjectEuler/28.number_spiral_diagonals`
- [ ] **23.** [29. Distinct Powers](https://projecteuler.net/problem=29) — `ProjectEuler/29.distinct_powers`
- [ ] **24.** [45. Triangular, Pentagonal, and Hexagonal](https://projecteuler.net/problem=45) — `ProjectEuler/45.triangular_pentagonal_and_hexagonal`
- [ ] **25.** [43. Sub-string Divisibility](https://projecteuler.net/problem=43) — `ProjectEuler/43.sub_string_divisibility`
- [ ] **26.** [39. Integer Right Triangles](https://projecteuler.net/problem=39) — `ProjectEuler/39.integer_right_triangles`
- [ ] **27.** [56. Powerful Digit Sum](https://projecteuler.net/problem=56) — `ProjectEuler/56.powerful_digit_sum`
- [x] **28.** [8. Largest Product in a Series](https://projecteuler.net/problem=8) — `ProjectEuler/8.largest_product_in_a_series`
- [ ] **29.** [46. Goldbach's Other Conjecture](https://projecteuler.net/problem=46) — `ProjectEuler/46.goldbachs_other_conjecture`
- [ ] **30.** [40. Champernowne's Constant](https://projecteuler.net/problem=40) — `ProjectEuler/40.champernownes_constant`
- [ ] **31.** [35. Circular Primes](https://projecteuler.net/problem=35) — `ProjectEuler/35.circular_primes`
- [ ] **32.** [14. Longest Collatz Sequence](https://projecteuler.net/problem=14) — `ProjectEuler/14.longest_collatz_sequence`
- [ ] **33.** [97. Large Non-Mersenne Prime](https://projecteuler.net/problem=97) — `ProjectEuler/97.large_non_mersenne_prime`
- [ ] **34.** [92. Square Digit Chains](https://projecteuler.net/problem=92) — `ProjectEuler/92.square_digit_chains`
- [ ] **35.** [59. XOR Decryption](https://projecteuler.net/problem=59) — `ProjectEuler/59.xor_decryption`
- [ ] **36.** [55. Lychrel Numbers](https://projecteuler.net/problem=55) — `ProjectEuler/55.lychrel_numbers`
- [ ] **37.** [27. Quadratic Primes](https://projecteuler.net/problem=27) — `ProjectEuler/27.quadratic_primes`
- [ ] **38.** [47. Distinct Primes Factors](https://projecteuler.net/problem=47) — `ProjectEuler/47.distinct_primes_factors`
- [ ] **39.** [12. Highly Divisible Triangular Number](https://projecteuler.net/problem=12) — `ProjectEuler/12.highly_divisible_triangular_number`
- [x] **40.** [13. Large Sum](https://projecteuler.net/problem=13) — `ProjectEuler/13.large_sum`
- [ ] **41.** [41. Pandigital Prime](https://projecteuler.net/problem=41) — `ProjectEuler/41.pandigital_prime`
- [ ] **42.** [49. Prime Permutations](https://projecteuler.net/problem=49) — `ProjectEuler/49.prime_permutations`
- [x] **43.** [25. $1000$-digit Fibonacci Number](https://projecteuler.net/problem=25) — `ProjectEuler/25.1000_digit_fibonacci_number`
- [ ] **44.** [73. Counting Fractions in a Range](https://projecteuler.net/problem=73) — `ProjectEuler/73.counting_fractions_in_a_range`
- [ ] **45.** [99. Largest Exponential](https://projecteuler.net/problem=99) — `ProjectEuler/99.largest_exponential`
- [ ] **46.** [62. Cubic Permutations](https://projecteuler.net/problem=62) — `ProjectEuler/62.cubic_permutations`
- [ ] **47.** [38. Pandigital Multiples](https://projecteuler.net/problem=38) — `ProjectEuler/38.pandigital_multiples`
- [ ] **48.** [112. Bouncy Numbers](https://projecteuler.net/problem=112) — `ProjectEuler/112.bouncy_numbers`
- [ ] **49.** [21. Amicable Numbers](https://projecteuler.net/problem=21) — `ProjectEuler/21.amicable_numbers`
- [ ] **50.** [32. Pandigital Products](https://projecteuler.net/problem=32) — `ProjectEuler/32.pandigital_products`

---

## As Easy As Pi

*(Digits of $\pi$: `3 . 14 15 92 65 35 89 79 32 38 46`.)*

- [x] **1.** [3. Largest Prime Factor](https://projecteuler.net/problem=3) — `ProjectEuler/3.largest_prime_factor`
- [ ] **2.** [14. Longest Collatz Sequence](https://projecteuler.net/problem=14) — `ProjectEuler/14.longest_collatz_sequence`
- [ ] **3.** [15. Lattice Paths](https://projecteuler.net/problem=15) — `ProjectEuler/15.lattice_paths`
- [ ] **4.** [92. Square Digit Chains](https://projecteuler.net/problem=92) — `ProjectEuler/92.square_digit_chains`
- [ ] **5.** [65. Convergents of $e$](https://projecteuler.net/problem=65) — `ProjectEuler/65.convergents_of_e`
- [ ] **6.** [35. Circular Primes](https://projecteuler.net/problem=35) — `ProjectEuler/35.circular_primes`
- [ ] **7.** [89. Roman Numerals](https://projecteuler.net/problem=89) — `ProjectEuler/89.roman_numerals`
- [ ] **8.** [79. Passcode Derivation](https://projecteuler.net/problem=79) — `ProjectEuler/79.passcode_derivation`
- [ ] **9.** [32. Pandigital Products](https://projecteuler.net/problem=32) — `ProjectEuler/32.pandigital_products`
- [ ] **10.** [38. Pandigital Multiples](https://projecteuler.net/problem=38) — `ProjectEuler/38.pandigital_multiples`
- [ ] **11.** [46. Goldbach's Other Conjecture](https://projecteuler.net/problem=46) — `ProjectEuler/46.goldbachs_other_conjecture`

---

## Fibonacci Fever

*(Historically up through `144`; later updated to 13 Fibonacci numbers. Both `233` and `377` are prepared so you're covered regardless of whether `1` is counted once or twice.)*

- [x] **1.** [1. Multiples of 3 or 5](https://projecteuler.net/problem=1) — `ProjectEuler/1.multiples_of_3_and_5`
- [x] **2.** [2. Even Fibonacci Numbers](https://projecteuler.net/problem=2) — `ProjectEuler/2.even_fibonacci_numbers`
- [x] **3.** [3. Largest Prime Factor](https://projecteuler.net/problem=3) — `ProjectEuler/3.largest_prime_factor`
- [x] **4.** [5. Smallest Multiple](https://projecteuler.net/problem=5) — `ProjectEuler/5.smallest_multiple`
- [x] **5.** [8. Largest Product in a Series](https://projecteuler.net/problem=8) — `ProjectEuler/8.largest_product_in_a_series`
- [x] **6.** [13. Large Sum](https://projecteuler.net/problem=13) — `ProjectEuler/13.large_sum`
- [ ] **7.** [21. Amicable Numbers](https://projecteuler.net/problem=21) — `ProjectEuler/21.amicable_numbers`
- [ ] **8.** [34. Digit Factorials](https://projecteuler.net/problem=34) — `ProjectEuler/34.digit_factorials`
- [ ] **9.** [55. Lychrel Numbers](https://projecteuler.net/problem=55) — `ProjectEuler/55.lychrel_numbers`
- [ ] **10.** [89. Roman Numerals](https://projecteuler.net/problem=89) — `ProjectEuler/89.roman_numerals`
- [ ] **11.** [144. Laser Beam Reflections](https://projecteuler.net/problem=144) — `ProjectEuler/144.laser_beam_reflections`
- [ ] **12.** [233. Lattice Points on a Circle](https://projecteuler.net/problem=233) — `ProjectEuler/233.lattice_points_on_a_circle` *(13th term $F_{13}$)*
- [ ] **13.** [377. Sum of Digits - Experience #13](https://projecteuler.net/problem=377) — `ProjectEuler/377.sum_of_digits_experience_13` *(13th distinct positive ID)*

---

## Prime Obsession

*(First 50 prime problem IDs. On Project Euler, any 50 prime-numbered problems qualify.)*

- [x] **1.** [2. Even Fibonacci Numbers](https://projecteuler.net/problem=2) — `ProjectEuler/2.even_fibonacci_numbers`
- [x] **2.** [3. Largest Prime Factor](https://projecteuler.net/problem=3) — `ProjectEuler/3.largest_prime_factor`
- [x] **3.** [5. Smallest Multiple](https://projecteuler.net/problem=5) — `ProjectEuler/5.smallest_multiple`
- [x] **4.** [7. 10 001st Prime](https://projecteuler.net/problem=7) — `ProjectEuler/7.10_001st_prime`
- [ ] **5.** [11. Largest Product in a Grid](https://projecteuler.net/problem=11) — `ProjectEuler/11.largest_product_in_a_grid`
- [x] **6.** [13. Large Sum](https://projecteuler.net/problem=13) — `ProjectEuler/13.large_sum`
- [ ] **7.** [17. Number Letter Counts](https://projecteuler.net/problem=17) — `ProjectEuler/17.number_letter_counts`
- [ ] **8.** [19. Counting Sundays](https://projecteuler.net/problem=19) — `ProjectEuler/19.counting_sundays`
- [ ] **9.** [23. Non-Abundant Sums](https://projecteuler.net/problem=23) — `ProjectEuler/23.non_abundant_sums`
- [ ] **10.** [29. Distinct Powers](https://projecteuler.net/problem=29) — `ProjectEuler/29.distinct_powers`
- [ ] **11.** [31. Coin Sums](https://projecteuler.net/problem=31) — `ProjectEuler/31.coin_sums`
- [ ] **12.** [37. Truncatable Primes](https://projecteuler.net/problem=37) — `ProjectEuler/37.truncatable_primes`
- [ ] **13.** [41. Pandigital Prime](https://projecteuler.net/problem=41) — `ProjectEuler/41.pandigital_prime`
- [ ] **14.** [43. Sub-string Divisibility](https://projecteuler.net/problem=43) — `ProjectEuler/43.sub_string_divisibility`
- [ ] **15.** [47. Distinct Primes Factors](https://projecteuler.net/problem=47) — `ProjectEuler/47.distinct_primes_factors`
- [ ] **16.** [53. Combinatoric Selections](https://projecteuler.net/problem=53) — `ProjectEuler/53.combinatoric_selections`
- [ ] **17.** [59. XOR Decryption](https://projecteuler.net/problem=59) — `ProjectEuler/59.xor_decryption`
- [ ] **18.** [61. Cyclical Figurate Numbers](https://projecteuler.net/problem=61) — `ProjectEuler/61.cyclical_figurate_numbers`
- [ ] **19.** [67. Maximum Path Sum II](https://projecteuler.net/problem=67) — `ProjectEuler/67.maximum_path_sum_ii`
- [ ] **20.** [71. Ordered Fractions](https://projecteuler.net/problem=71) — `ProjectEuler/71.ordered_fractions`
- [ ] **21.** [73. Counting Fractions in a Range](https://projecteuler.net/problem=73) — `ProjectEuler/73.counting_fractions_in_a_range`
- [ ] **22.** [79. Passcode Derivation](https://projecteuler.net/problem=79) — `ProjectEuler/79.passcode_derivation`
- [ ] **23.** [83. Path Sum: Four Ways](https://projecteuler.net/problem=83) — `ProjectEuler/83.path_sum_four_ways`
- [ ] **24.** [89. Roman Numerals](https://projecteuler.net/problem=89) — `ProjectEuler/89.roman_numerals`
- [ ] **25.** [97. Large Non-Mersenne Prime](https://projecteuler.net/problem=97) — `ProjectEuler/97.large_non_mersenne_prime`
- [ ] **26.** [101. Optimum Polynomial](https://projecteuler.net/problem=101) — `ProjectEuler/101.optimum_polynomial`
- [ ] **27.** [103. Special Subset Sums: Optimum](https://projecteuler.net/problem=103) — `ProjectEuler/103.special_subset_sums_optimum`
- [ ] **28.** [107. Minimal Network](https://projecteuler.net/problem=107) — `ProjectEuler/107.minimal_network`
- [ ] **29.** [109. Darts](https://projecteuler.net/problem=109) — `ProjectEuler/109.darts`
- [ ] **30.** [113. Non-bouncy Numbers](https://projecteuler.net/problem=113) — `ProjectEuler/113.non_bouncy_numbers`
- [ ] **31.** [127. abc-hits](https://projecteuler.net/problem=127) — `ProjectEuler/127.abc_hits`
- [ ] **32.** [131. Prime Cube Partnership](https://projecteuler.net/problem=131) — `ProjectEuler/131.prime_cube_partnership`
- [ ] **33.** [137. Fibonacci Golden Nuggets](https://projecteuler.net/problem=137) — `ProjectEuler/137.fibonacci_golden_nuggets`
- [ ] **34.** [139. Pythagorean Tiles](https://projecteuler.net/problem=139) — `ProjectEuler/139.pythagorean_tiles`
- [ ] **35.** [149. Maximum-sum Subsequence](https://projecteuler.net/problem=149) — `ProjectEuler/149.maximum_sum_subsequence`
- [ ] **36.** [151. A Preference for A5](https://projecteuler.net/problem=151) — `ProjectEuler/151.a_preference_for_a5`
- [ ] **37.** [157. Base-10 Diophantine Reciprocal](https://projecteuler.net/problem=157) — `ProjectEuler/157.base_10_diophantine_reciprocal`
- [ ] **38.** [163. Cross-hatched Triangles](https://projecteuler.net/problem=163) — `ProjectEuler/163.cross_hatched_triangles`
- [ ] **39.** [167. Investigating Ulam Sequences](https://projecteuler.net/problem=167) — `ProjectEuler/167.investigating_ulam_sequences`
- [ ] **40.** [173. Hollow Square Laminae I](https://projecteuler.net/problem=173) — `ProjectEuler/173.hollow_square_laminae_i`
- [ ] **41.** [179. Consecutive Positive Divisors](https://projecteuler.net/problem=179) — `ProjectEuler/179.consecutive_positive_divisors`
- [ ] **42.** [181. Grouping Two Different Coloured Objects](https://projecteuler.net/problem=181) — `ProjectEuler/181.grouping_two_different_coloured_objects`
- [ ] **43.** [191. Prize Strings](https://projecteuler.net/problem=191) — `ProjectEuler/191.prize_strings`
- [ ] **44.** [193. Squarefree Numbers](https://projecteuler.net/problem=193) — `ProjectEuler/193.squarefree_numbers`
- [ ] **45.** [197. A Recursively Defined Sequence](https://projecteuler.net/problem=197) — `ProjectEuler/197.a_recursively_defined_sequence`
- [ ] **46.** [199. Iterative Circle Packing](https://projecteuler.net/problem=199) — `ProjectEuler/199.iterative_circle_packing`
- [ ] **47.** [211. Divisor Square Sum](https://projecteuler.net/problem=211) — `ProjectEuler/211.divisor_square_sum`
- [ ] **48.** [223. Almost Right-angled Triangles I](https://projecteuler.net/problem=223) — `ProjectEuler/223.almost_right_angled_triangles_i`
- [ ] **49.** [227. The Chase](https://projecteuler.net/problem=227) — `ProjectEuler/227.the_chase`
- [ ] **50.** [229. Four Representations Using Squares](https://projecteuler.net/problem=229) — `ProjectEuler/229.four_representations_using_squares`
