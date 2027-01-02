# Stage 2 Pre-Rewrite Python & C++23 Audit — Module 00B (`m00b`, E5.1)

- **Target File:** `learning_materials/00.cpp_reference.tex` (22-page baseline)
- **Toolchain Verified:** `python3` + `g++ (GCC) 16.2.1 20260810` (`-std=c++23 -Wall -Wextra -Werror -fsanitize=address,undefined`)
- **Baseline `--cpp` Check:** `verify_learning_materials.py --strict-dir --cpp` passed (`cpp_checked=10`, 0 errors, 0 warnings).

---

## 1. `[VERIFY-IN-PYTHON]` Results (8 / 8 Suites Executed)

| # | Check | Result | Findings |
|---|---|---|---|
| 1 | Unsigned wrap-around bounds (`0u - 1u` vs. `0uz - 1uz`, L267) | **BUG CONFIRMED** | `0u - 1u` is 32-bit `4,294,967,295` (`UINT_MAX`); 64-bit wrap `18,446,744,073,709,551,615` ($\approx 1.84 \times 10^{19}$) requires `0uz - 1uz` (`std::size_t`). |
| 2 | `std::vector` capacity-doubling copy sums ($N = 1 \dots 256$, L269, L356–357) | **BUG CONFIRMED** | $N=8 \implies 7$ copies ($<8$), $15$ writes ($<16$); **$N=9 \implies 15$ copies ($>9$!) and $24$ writes ($>18$!)**. True general bound: copies $< 2N$, writes $< 3N$ (tightening to $< N$ copies only when $N$ is a power of $2$). |
| 3 | Strict Weak Ordering fuzzy-tolerance counterexample (L407) | **PASS** | Under `a < b - 1e-6`, $(0, 0.8\times 10^{-6})$ and $(0.8\times 10^{-6}, 1.6\times 10^{-6})$ tie, yet $0 < 1.6\times 10^{-6}$ (violates transitivity of equivalence). |
| 4 | Lazy views pipeline sum (L673) | **PASS** | $\sum_{k=1}^{5}(2k)^2 = 4 + 16 + 36 + 64 + 100 = 220$. |
| 5 | `std::format` specifier outputs (L697, L707–709) | **PASS** | `{:04d}`(75)=`"0075"`, `{:05d}`(42)=`"00042"`, `{:.2f}`(3.14159)=`"3.14"`, `{:>10}`/`{:<10}` width 10, `{:b}`=`"101010"`, `{:x}`=`"2a"`. |
| 6 | `fig:memory_layout` stack offsets & alignments (L746–800) | **PASS** | `0x7ffed8 + 24 == 0x7ffef0`, `+ 8 == 0x7ffef8`, `+ 4 == 0x7ffefc`; 8B/4B stack and 16B heap alignments exact. |
| 7 | `INF`, `<bit>` ops & golden-ratio hash constant (L575–610, L959) | **PASS + NOTE** | `INT64_MAX / 2` overflows `INF + INF + w` for $w \ge 2$ (`INT64_MAX / 4` $\approx 2.31\times 10^{18}$ is safe for `INF + INF + w`); `popcount(0b1011)==3`, `countr_zero(8)==3`, `12 & (~12+1)==4`, `bit_ceil(13)==16`, and `0x9e3779b97f4a7c15 == floor(2^64 / phi)` verified via exact `isqrt`. |
| 8 | Signed midpoint overflow counterexample (L928) | **BUG CONFIRMED** | For `lo = -5e18, hi = 5e18`, `hi - lo = 10^19 > INT64_MAX (9,223,372,036,854,775,807)` $\implies$ signed overflow UB in Listing 9. |

---

## 2. `[VERIFY-IN-CPP]` Results (ASan/UBSan under GCC 16.2.1 `-std=c++23 -Wall -Wextra -Werror`)

| # | Check | Result | Findings |
|---|---|---|---|
| 1 | Literal types (`0u - 1u` vs. `0uz - 1uz`) | **BUG CONFIRMED** | `0u - 1u` has type `unsigned int` (`UINT_MAX`); `0uz - 1uz` has type `std::size_t` (`SIZE_MAX`). |
| 2 | `<bit>` & `<concepts>` standard rules (L567, L910, L1054) | **BUG CONFIRMED** | `std::unsigned_integral<bool>` and `<char8_t>` are `true`, yet `std::popcount` rejects `bool`, `char8_t`, and `int`; `std::byteswap(int32_t)` compiles; `std::bit_width(0u)` returns `int{0}` (LWG 3656); `bit_floor(0u)==0`, `bit_ceil(0u)==1`, `countr_zero(0u)==32`, `rotl(1u,-1)==(1u<<31)`. |
| 3 | Exercise 4(1) `std::size_t i < std::ssize(v) - 1` (L587, L1057) | **BUG CONFIRMED** | On empty `v`, `std::size_t{0} < std::ssize(v) - 1` converts `ptrdiff_t{-1}` to `SIZE_MAX` and evaluates to **`true`**! Safe fixes (`std::ptrdiff_t i`, `i + 1 < v.size()`, `std::cmp_less(i, std::ssize(v) - 1)`) all evaluate to `false`. |
| 4 | `std::midpoint` overflow safety & rounding (L560, L928) | **PASS** | `std::midpoint(-5e18, 5e18) == 0` under UBSan; `std::midpoint(-2, -1) == -2`, `std::midpoint(1, 2) == 1`, `std::midpoint(2, 1) == 2` (always rounds toward first arg). |
| 5 | `std::views` ownership, `ranges::to`, `ranges::dangling` & C++23 views | **PASS** | Rvalue pipe produces move-only (`!copyable`) `owning_view`; `ranges::find(std::vector{1,2}, 2)` returns `std::ranges::dangling`; `views::enumerate`, `views::pairwise`, `views::slide`, and `std::ranges::to<std::vector>()` all compile and execute cleanly on GCC 16.2.1. |
| 6 | Guarded `std::multiset` erase | **PASS** | `if (auto it = ms.find(x); it != ms.end()) ms.erase(it);` erases one copy when present and safely no-ops when absent. |
| 7 | GCC 16.2.1 C++23 header support probe | **ALL SUPPORTED** | `<expected>`, `<mdspan>` (incl. `grid[r, c]`), `<charconv>` (`std::from_chars`), `<print>`, `<ranges>` (`ranges::to`, `views::enumerate`/`pairwise`/`slide`), `0uz`, and deducing `this` all compile and run cleanly under `-std=c++23 -Wall -Wextra -Werror -fsanitize=address,undefined`. |
