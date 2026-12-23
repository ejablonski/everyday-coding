# Module 09 (`m09`) Stage 3A — C++23 Compilation & Live Runtime Test Report

- **Date:** `2026-12-23`
- **Compiler:** `g++ (GCC) 16.2.1 20260810`
- **Verified Output:** `.agents/scratch/m09/stage3/sec5_code.tex` (6 standalone `lstlisting` blocks; strictly ASCII-only; max line width 84 chars; explicit `#include <cstddef>` in all 6 listings; zero `using namespace std;`)
- **Standalone Syntax Flags (per listing):** `g++ -std=c++23 -fsyntax-only -Wall -Wextra -Wconversion -Wsign-conversion -Wshadow -Werror`
- **Runtime Harness Flags:**
  1. `g++ -std=c++23 -O2 -Wall -Wextra -Wconversion -Wsign-conversion -Werror`
  2. `g++ -std=c++23 -O1 -g -fsanitize=address,undefined -Wall -Wextra -Werror`

## Verification Summary Table

| Listing | Components Verified | Standalone Warnings | Line Count / Max Width | Edge Cases & Randomized Brute-Force Stress Tests | Status |
| :--- | :--- | :---: | :---: | :--- | :---: |
| **5.1** | `DoubleHash` (`DEFAULT_B1=311`, `DEFAULT_B2=317`, `randomBases`, `withRandomBases`, `query`, `queryPacked`), `rabinKarpSearch` (`verify=true/false`), `longestCommonPrefix`, `compareSubstrings` | 0 | 145 / 84 | Zero collisions on `"Aa"`/`"BB"`, `"Ag"`/`"BB"`, `"!@"`/`"\"!"`, `"!F"`/`"\"!"` (default & random bases); empty/OOB `std::optional` checks (`{0,0}` vs `std::nullopt`); full byte range `0x00..0xFF` & leading NUL uniqueness; `queryPacked` bijectivity with `std::unordered_set<std::uint64_t>` & `std::ranges::sort`; 400 randomized `rabinKarpSearch` (`verify=true/false`) stress runs vs. brute force; 200 strings x 50 random slice queries (incl. high bytes `0x80..0xFF`) comparing `longestCommonPrefix` & `compareSubstrings` vs. brute force & `std::string_view::compare`. | **PASS** (O2 + ASan/UBSan) |
| **5.2** | `computePi`, `kmpSearch`, `countPrefixOccurrences` | 0 | 62 / 77 | Empty/single-char inputs; `"aaaaa"`, `"ABABC"`, `"AABAAAB"`; `"ABABABC"`/`"ABABC"`; overlapping `"ababa"`/`"aba"` and `"aaaaa"`/`"aa"`; `"abacaba"` prefix counts `[0, 4, 2, 2, 1, 1, 1, 1]`; 500 randomized brute-force stress runs for all three functions. | **PASS** (O2 + ASan/UBSan) |
| **5.3** | `computeZ`, `zSearch` (`z[i] >= m`) | 0 | 47 / 76 | Empty/single-char inputs; `"aabxaab"`, `"aaab"`, `"abacaba"`, `"aaaaa"`; explicit `[B2]` sentinel-collision regressions `zSearch("a#a", "a", '#') == {0, 2}`, `zSearch("a#", "a", '#') == {0}`, `zSearch("##a##a#", "#a#", '#') == {1, 4}`; 500 randomized brute-force stress runs over `"ab#"` alphabet. | **PASS** (O2 + ASan/UBSan) |
| **5.4** | Augmented `Trie` (`pass_count`, `end_count`, `insert`, `erase`, `count_word`, `count_prefix`, `search`, `starts_with`) | 0 | 87 / 82 | Empty string insert/search/count/erase; uppercase/hyphen/digit rejection without corruption; duplicate insertions; absent-word `erase` no-corruption guard; lazy-erase `starts_with` deactivation & re-insertion; 1,500 randomized operations vs. `std::multiset<std::string>`. | **PASS** (O2 + ASan/UBSan) |
| **5.5** | `BitwiseTrie<MAX_BIT=30>` (`empty`, `insert`, `count`, `erase`, `maxXor`), `maxXorSubarray` | 0 | 108 / 81 | Empty-trie `std::nullopt` guard; 4-bit whiteboard trace `{3, 5, 9, 14}` (`maxXor(3)=13`, `maxXor(5)=12`, `maxXor(9)=12`, `maxXor(14)=13`); `{0}`, duplicates + `erase`, `0`, `(1u<<30)-1`, `(1u<<31)-1`, and `BitwiseTrie<31>` with `UINT32_MAX`; 1,200 randomized insert/erase/maxXor ops vs. `std::multiset`; 300 randomized `maxXorSubarray` arrays vs. $O(N^2)$ brute force. | **PASS** (O2 + ASan/UBSan) |
| **5.6** | `manacherRadii`, `longestPalindromeManacher`, `countPalindromicSubstrings`, `isPalindromeSlice` | 0 | 76 / 80 | Empty `""` (`{0}`, count 0, OOB guards), `"a"`, `"aba"`, `"abba"`, `"aaa"` (count 6), `"ababa"` (count 9), `"ababab"` (`[0,1,0,3,0,5,0,5,0,3,0,1,0]`), `"abacaba"`; sentinel `'#'` inside input strings (`"#a#"`, `"a#b"`, `"##a##"`, `"a#"`, `"#a"`); 400 randomized strings verifying `manacherRadii`, `longestPalindromeManacher`, `countPalindromicSubstrings`, and all $(l, r)$ slices of `isPalindromeSlice` vs. brute force. | **PASS** (O2 + ASan/UBSan) |

## Key Invariants & Hygiene Confirmed

- **Zero edits to `learning_materials/`:** All outputs written strictly under `.agents/scratch/m09/stage3/`.
- **Zero sign-conversion / narrowing / UB hazards:** Every standalone listing compiles with 0 warnings under `-std=c++23 -Wall -Wextra -Wconversion -Wsign-conversion -Wshadow -Werror` and passes runtime execution under AddressSanitizer and UndefinedBehaviorSanitizer.
- **Exact extraction parity:** Standalone `.cpp` files tested were extracted directly from `.agents/scratch/m09/stage3/sec5_code.tex` using the exact `lstlisting` regex from `learning_materials/verify_learning_materials.py`.
