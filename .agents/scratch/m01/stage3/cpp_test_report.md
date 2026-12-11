# Stage 3A C++23 Verification & Runtime Test Report (`m01`)

- **Compiler:** `g++ 13.3.0` (`-std=c++23 -Wall -Wextra -Werror`)
- **Standalone Check:** All 8 `lstlisting` blocks extracted verbatim from `.agents/scratch/m01/stage3/sec5_code.tex` and compiled individually with `-fsyntax-only -std=c++23 -Wall -Wextra -Werror` (**0 warnings, 0 errors**).
- **Runtime Harness:** Compiled and executed with `-std=c++23 -Wall -Wextra -Werror -fsanitize=undefined,address -O2` (**UBSan + ASan clean, 0 runtime errors**). Temporary harness `/tmp/m01_cpp_test/` deleted after verification.
- **Hygiene:** Verified 100% strict ASCII, zero `using namespace std`, explicit `#include` headers (including `<cstddef>` wherever `std::size_t`/`std::ptrdiff_t` is used), and `[[nodiscard]]` across all listings.

| Sec | Listing / Symbols | Compiler Flags & Warnings | Runtime Edge Cases & Stress Tests Verified | Status |
| :--- | :--- | :--- | :--- | :--- |
| 5.1 | `generateAllUniquePermutations` | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | Empty `{}` (`0! = 1`), singleton `{42}`, unsorted duplicates `{2, 1, 1}` (`3` unique), all identical `{'a','a','a','a'}`, 4 distinct (`24`, index `13` = `{3,1,4,2}`) | **PASS** |
| 5.2 | `buildPascalTriangle` | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | `max_n < 0`, `mod <= 0`, `max_n == 0`, `mod == 1`, composite `mod = 12`, large `mod = 3'037'000'499` and `mod = 4e18` (`C(60, 30)` exact without addition overflow) | **PASS** |
| 5.3 | `Combinatorics` (`fact`, `invFact`, `nCk`, `nPk`, `catalan`) | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | Constructor guards (`max_n < 0`, `mod < 2`, `max_n >= mod`, `mod > 3'037'000'499`), `max_n == 0`, `catalan(INT_MAX)` (zero `2*n` signed UB), negative wrap-around (`mod = 13, C_6`), cross-check vs Pascal for `mod` in `{1'000'000'007, 998'244'353, 3'037'000'493}`, `fact*invFact === 1`, multiset `MISSISSIPPI` | **PASS** |
| 5.4 | `CombinationGenerator::combine` | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | Negatives, `k > n`, `(0, 0)` & `(5, 0)` -> `{{}}`, `(4, 4)` -> `{{1,2,3,4}}`, `C(4, 2) = 6`, `C(10, 4) = 210` strictly increasing lex order | **PASS** |
| 5.5 | `kthPermutation` (1-based `k`) & `permutationRank` (0-based) | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | Out-of-domain `n` (`0, -5, 21`) and `k` (`0, -1, n!+1`), invalid permutations (`{}`, duplicates, out-of-range), textbook `(4, 14) <-> {3,1,4,2} <-> 13`, exhaustive round-trip `n = 1..6` vs `next_permutation`, `n = 20` boundaries (`1`, `20!`) + 200 randomized `n = 20` round-trips | **PASS** |
| 5.6 | `countDerangements` | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | Negatives, `mod <= 0`, `mod == 1`, `n = 0 -> 1`, `n = 1 -> 0`, exact `D_0..D_10`, `mod = 3'037'000'499`, cross-check `n = 0..200` against PIE formula under `{1'000'000'007, 998'244'353, 3'037'000'493}` | **PASS** |
| 5.7 | `nCkExact` & `nCkLargeNModPrime` | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | `nCkExact`: negatives, `k > n`, `(0,0)`, `(INT_MAX, 0/1/INT_MAX)`, exhaustive match vs Pascal for all `0 <= k <= n <= 60`, `C(66, 33)`. `nCkLargeNModPrime`: validation (`mod < 2`, `mod > 3'037'000'499`, `k >= mod`), `n = 10^12` (`k = 0..3`), `n = mod`, `n = INT64_MAX`, exhaustive cross-check `n <= 100` for 3 primes | **PASS** |
| 5.8 | `countDivisiblePIE` | `-std=c++23 -Wall -Wextra -Werror` (**0 warnings**) | `limit <= 0`, empty divisors, `d <= 0` and `d > limit` ignored, `d = 1`, duplicates & 25 redundant multiples at `limit = 10^18`, non-coprime `{4, 6, 9}` vs brute force, overflow-triggering huge primes at `limit = 10^18`, `limit = INT64_MAX`, `> 20` primes guard, 100 randomized stress tests vs brute force | **PASS** |

## Parity Notes for `prose-writer`

- **Prime modulus bound:** `3'037'000'499` is `floor(sqrt(INT64_MAX))` (composite); the largest prime `<= 3'037'000'499` is `3'037'000'493`. Both `Combinatorics` and `nCkLargeNModPrime` enforce `mod <= 3'037'000'499` to guarantee `(a * b) % mod` never overflows `int64_t`.
- **Factoradic indexing (Sec 5.5):** `kthPermutation(n, k)` takes **1-based** `k` in `[1, n!]` (matching `kthPermutation(4, 14) -> {3, 1, 4, 2}`), decrements `--k` internally to the 0-based factoradic value (`13`), and `permutationRank(perm)` returns the **0-based** rank in `[0, n! - 1]` (`permutationRank({3, 1, 4, 2}) -> 13`, `-1` on invalid input).
