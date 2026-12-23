# Editorial Revision Brief — E3.3 (`m09`: `learning_materials/09.string_algorithms.tex`)

- **Date:** `2026-12-23`
- **Target File:** `learning_materials/09.string_algorithms.tex` (Baseline: `32` pages)
- **Governing Standard:** `.agents/skills/learning-materials/SKILL.md` & Editorial Charter Rules 1–9 (Zero numeric page/subsection caps; crisp 4–5 rendered PDF line paragraphs; "Human explaining to another human at a whiteboard"; 100% Prose-to-Code Parity; print-native prose with zero interactivity wording; strictly platform-agnostic).
- **Stage 3A Decisions:**
  - **`C++ Work Needed: YES`** (`cpp-engineer` runs in Stage 3A)
  - **`Diagram Work Needed: YES`** (`diagram-artist` runs in Stage 3A in parallel with `cpp-engineer`)

---

## Clean-Slate Rewrite Scope (Charter Rule 5)

Preserve the canonical LaTeX visual shell (updated to `canonical_preamble.tex`), `tcolorbox` hierarchy, top-level structure (**Front Matter + Sections 1–9 + Practice Sheet + Solutions + Version History**), `\modlink`/`\idxterm` conventions, and all 6 immutable historical Version History rows.

**Scrap legacy prose outright and write fresh from a clean whiteboard** for the following 6 sections/subsections (plus deep whiteboard elevation of Sections 2.1 and 2.4):
1. **Section 1 (Foundations of String Processing)** — Replace flat textbook opener and 5-bullet dictionary dump with vivid hidden-$O(N)$-cost motivation, substring vs. subsequence contrast, border overlap puzzle, and "photocopy vs. two bookmarks" `std::string_view` intuition.
2. **Section 2.2 (KMP & Prefix Function)** — Rewrite with "refuse to waste already-matched characters" story, explicit self-matching `computePi` construction, Border-Chain Lemma proof, staircase/piggy-bank amortized $O(N)$ proof, and domino-chaining periodicity walkthrough.
3. **Section 2.3 (The Z-Algorithm)** — Rewrite around the "photocopied ribbon" mental model, all 3 distinct Z-box cases, complete mirrored-mismatch $O(N)$ proof, and new TikZ diagram `fig:m09_zbox_mirror`.
4. **Section 2.5 $\to$ Split into 2.6 (Expand Around Center) & 2.7 (Manacher's Algorithm)** — Expand 36-line stub into two spacious lessons: first Expand Around Center ($2N - 1$ centers), then Manacher's "hall of mirrors", explicit sentinel-radius derivation, mirrored-mismatch $O(N)$ proof, new TikZ diagram `fig:m09_manacher_mirror`, $O(N)$ counting / $O(1)$ slice queries / $\le N$ distinct palindromes theorem, and a "Pause & Marvel: One Trick, Two Symmetries" reflection linking Z and Manacher.
5. **New Dedicated Subsection 2.5 (Bitwise Trie: Maximum XOR Pair & Subarray)** — Promote the 3-sentence box to a full whiteboard lesson (1-bit binary alphabet $\{0,1\}$, $\oplus$ definition, greedy MSB-to-LSB proof $2^k > 2^k - 1$, 4-bit hand trace on $\{3, 5, 9, 14\}$, Max XOR Subarray via Prefix XOR `\modlink{m12}{Module~12}`, and standalone Section 5 code).
6. **Section 3 (Key Algorithmic Patterns)** — Scrap 36-line stub and rewrite into 5 spacious cold-problem pattern subsections (Sentinel Reductions, Exact KMP/Z Periodicity vs. Wildcard False-Friend, KMP Border Chains / Prefix Counting / Automaton Bridge, Binary Search + Double Hash for LRS / $O(\log N)$ LCP & Lex Compare / Minimal Cyclic Shift / $O(1)$ Palindrome Hash, and Multi-Pattern Hashing + Beyond Module 09 Horizon).
7. **Section 4 (Worked Examples)** — Scrap recycled filler examples (`"ABABAB"`/`"ABABA"`, `"abacaba"`) and write 6 fresh, non-recycled cold-problem walkthroughs with solver inner monologue and compact `booktabs` state tables where helpful (including Manacher on `"ababab"` exercising real clamping!).

---

## Master Triage Item Index

### Blockers (`[B1]`–`[B7]`)
- **`[B1]` `DoubleHash` Base < Byte Range Deterministic Collision Bug:** Fix `DoubleHash` bases from $B_1 = 31, B_2 = 37$ (which deterministically collide `"Aa"`/`"BB"` and `"!@"`/`"\"!"` under `unsigned char + 1` $\in [1, 256]$) to prime bases strictly $> 256$ (default $B_1 = 311, B_2 = 317$ + optional runtime-randomized base factory in $[257, M - 1]$). Explicitly document preconditions $B > \max_c \operatorname{val}(c)$, $\gcd(B, M) = 1$, and $(M - 1)^2 < 2^{63}$, and bridge Section 2.1's lowercase `c - 'a' + 1` ($B = 31$) to Section 5.1's general-byte `unsigned char + 1` ($B > 256$). *(Sources: Scholar B1, Programmer B1, Naive Reader B1, Human M10; confirmed in `pre_python_audit.md` S3.1–S3.3.)*
- **`[B2]` `zSearch` Sentinel-Collision Missed Matches:** Change `if (z[i] == m)` to `if (z[i] >= m)` (for $i \ge m + 1$) in Section 5.3 `zSearch` so matches are never silently dropped if `sentinel` appears in `text` or `pattern`, and explain why `>= m` is exact in prose. *(Sources: Programmer B2, Scholar m5; confirmed in `pre_python_audit.md` S5.2.)*
- **`[B3]` Rabin-Karp Prose-to-Code Parity & `DoubleHash::queryPacked`:** Bridge $O(1)$-space sliding-window Rabin-Karp (with verification: Las Vegas vs. Monte Carlo) to $O(N)$-space prefix `DoubleHash` in Section 2.1 and Section 5.1. Add `queryPacked(l, r)` returning `std::uint64_t` (`(static_cast<std::uint64_t>(x1) << 32) | static_cast<std::uint64_t>(x2)`, valid since $M_1, M_2 < 2^{30} < 2^{32}$) so Section 3.4's `std::unordered_set<std::uint64_t>` / `std::ranges::sort` instructions compile cleanly. *(Sources: Naive Reader B2 & M8, Programmer M2 & m3, Human M4, Scholar M1 & M5.)*
- **`[B4]` Eliminate Systemic Reference-Sheet Compression, Box Fatigue & Long Paragraph Walls:** Break mechanical `formula -> check -> watchout -> tryitbox` box stacking across Sections 1–4; add warm human narrative bridges between boxes/figures; enforce 4–5 rendered PDF line (~60–80 word) paragraphs everywhere; restore canonical Front Matter banner padding (`12pt`) and `\small\tableofcontents` (`\vspace{2pt}`). *(Sources: Human B1, Visual M3 & M10.)*
- **`[B5]` Clean-Slate Expansion of Expand Around Center & Manacher's Algorithm:** Split Section 2.5 into two spacious subsections with physical "hall of mirrors" intuition, local `notationbox`, explicit $P[i]$ radius definition (excluding center $i$), proof why maximal palindromes end on `'#'`, complete $O(N)$ proof with mirrored-mismatch step, new TikZ figure `fig:m09_manacher_mirror`, `manacherRadii` helper, $O(N)$ palindrome count, $O(1)$ slice check, $\le N$ distinct-palindromes theorem, and "One Trick, Two Symmetries" reflection linking Z and Manacher. *(Sources: Human B2, E2, E3, E6; Naive Reader M6; Scholar M3, E1; Visual M8, M10, E2.)*
- **`[B6]` Promote Bitwise Trie to Dedicated Subsection + Standalone C++23 Implementation:** Give Bitwise Trie its own subsection (Section 2.5) fixing "2-bit alphabet" $\to$ "1-bit (binary) alphabet $\{0,1\}$", defining $\oplus$, stating preconditions $0 \le a_i < 2^W$ and $N \ge 2$, proving greedy MSB-to-LSB optimality ($2^k > 2^k - 1$), tracing 4-bit `{3, 5, 9, 14}` by hand, showing Max XOR Subarray via Prefix XOR (`\modlink{m12}{Module~12}`), stating $O(N \cdot W)$ complexity, and adding standalone Section 5 `BitwiseTrie` (`insert`, `erase`, `maxXor` using unsigned `1u << b` shifts). *(Sources: Human B3; Programmer M1; Naive Reader M5; Scholar M4, E4.)*
- **`[B7]` Clean-Slate Expansion of Section 3 (Key Algorithmic Patterns):** Rewrite Section 3 into 5 full whiteboard subsections covering all sentinel reductions (with $|A|=|B|$ & empty-string note, and full shortest-palindrome proof), exact KMP/Z periodicity vs. wildcard False-Friend (`\modlink{m02}{Module~02}`), KMP border chain + $O(N)$ prefix-occurrence counting + prefix automaton bridge (`\modlink{m06}{Module~06}`), Binary Search + Double Hash (LRS, $O(\log N)$ arbitrary-slice LCP & lex compare, minimal cyclic shift, forward+reverse $O(1)$ palindrome hash), and Multi-Pattern length-bucketed hashing + "Beyond Module 09" Horizon Box (Aho-Corasick, Suffix Array/Automaton). *(Sources: Human B4, E1, E4; Naive Reader M7, E3; Programmer M5, M6, M7, E1, E3; Scholar M5, M6, E2, E3.)*

### Majors (`[M1]`–`[M11]`)
- **`[M1]` Section 1 Clean-Slate Rewrite & Onboarding Polish:** Vivid opener on hidden $O(N)$ string operations; clarify $N(N+1)/2$ non-empty substring *occurrences* (not necessarily distinct) vs. $2^N$ subsequences (`\modlink{m06}{Module~06}`); clarify *non-empty* borders (noting $\varepsilon$ is trivial); add closed `[l..r]` vs. half-open `[l..r)` note and expanded $\binom{23}{2} = 23 \times 22 / 2 = 253$ plus $N^2/2 \approx M \Rightarrow N \approx \sqrt{M}$ bridge in `prereqbox`; "photocopy vs. two bookmarks" analogy for `std::string_view`; warm up `overviewbox`. *(Sources: Human M1, m1, m2, m4; Naive Reader m1, m3; Scholar m1.)*
- **`[M2]` Section 2.1 Rolling Hash Whiteboard Elevation & Anti-Hash Math:** Open with ASCII-sum anagram failure (`"cat"` vs. `"act"`), derive positional base-$B$ weights, explain Birthday Paradox pair-counting $\binom{N}{2} \approx N^2/2$ in prose, state preconditions ($B > \max_c \operatorname{val}(c)$, $\gcd(B, M)=1$, $(M-1)^2 < 2^{63}$), explain fixed-base anti-hash attacks & runtime randomized base defense, and contrast Monte Carlo vs. Las Vegas Rabin-Karp. *(Sources: Human M2, M3, M4; Naive Reader M4; Scholar M1; Programmer E2.)*
- **`[M3]` Section 2.2 KMP Clean-Slate Rewrite:** Teach "refuse to waste matched characters", trace `computePi` self-matching with its own loop invariant, prove the **Border-Chain Lemma**, explain post-match `j = pi[j-1]` for overlapping matches, build the "staircase / piggy-bank" amortized proof (exact $N \ge 2$: $\le N-2$ `while` steps, $\le 2N-3$ comparisons), cite `Figure~\ref{fig:m09_kmp_fallback}` in body text, and derive periodicity $p = N - \pi[N-1]$ ($N \ge 1$) via domino index-chaining + Fine-Wilf intuition. *(Sources: Human M5, M6; Naive Reader M1, M2, M3; Scholar M2; Visual M3.)*
- **`[M4]` Section 2.3 Z-Algorithm Clean-Slate Rewrite:** Teach via "photocopied ribbon" mental model for $[L, R]$, trace all 3 distinct cases ($i > R$, strict interior $Z[i-L] < R-i+1$, boundary hit $Z[i-L] \ge R-i+1$), close the $O(N)$ proof gap with the mirrored-mismatch argument, introduce `(LCP)` on first use, replace unexplained `automaton transitions` jargon with plain English (and substantiate it in Section 3.3), state $|P| \ge 1$ & $i > |P|$ for Z-search, and integrate `Figure~\ref{fig:m09_zbox_mirror}`. *(Sources: Human M7; Naive Reader E2, m2; Scholar M3, M6; Visual E1, m4.)*
- **`[M5]` Section 2.4 Trie Elevation & Augmentation:** Open with live autocomplete & instant dead-end rejection (`"xzq..."`), narrate inserting `"car"`, `"cat"`, `"cart"`, augment nodes with `pass_count` and `end_count` (`count_prefix`, `count_word`, lazy `erase`), explain $\text{nodes} \times \Sigma \times 4$ bytes memory trade-offs vs. `unordered_map`/sorted edges for large $\Sigma$, qualify `insert` as $O(L)$ for constant $\Sigma$ ($O(L \cdot \Sigma)$ for general $\Sigma$), warn against holding references into `nodes_` across `emplace_back()`, and include a brief wildcard DFS (`"c.t"`) walkthrough. *(Sources: Human M8, E5; Programmer M3; Scholar E4, m3.)*
- **`[M6]` Section 4 Clean-Slate Worked Examples (6 Fresh Cold-Problem Walkthroughs):** Guard every `example` with `\Needspace*{10\baselineskip}`, use compact `booktabs` state tables for index-by-index traces, and include: (1) KMP `computePi` + overlapping search + border chain on a fresh string; (2) Rabin-Karp sliding window with wraparound & verification; (3) Z-Algorithm search + Z-box clamping on a fresh trace; (4) Bitwise Trie 4-bit Max XOR trace (`{3, 5, 9, 14}`); (5) Binary Search + Double Hash (longest repeated substring + $O(\log N)$ lex comparison); (6) Manacher on `"ababab"` exercising mirror reuse, extension past $R$, wall clamping ($i=9, 11$), and fixing Scholar M7's strict $i < R$ vs. $i = R$ boundary trace. *(Sources: Human M9; Naive Reader M9, E1; Scholar M7; Visual M4, E3.)*
- **`[M7]` Section 5 C++23 Walkthroughs & Uniform Conventions:** Add warm "reading the tricky lines" walkthroughs before/alongside every listing; enforce `#include <cstddef>` IWYU on all listings; standardize index conventions cleanly (no `-Wsign-conversion` issues); fix `DoubleHash::query` empty-vs-OOB handling; include all 6 standalone templates (`DoubleHash`/`rabinKarpSearch`, KMP + `countPrefixOccurrences`, Z + fixed `zSearch`, augmented `Trie`, `BitwiseTrie`, `manacherRadii` + helpers). *(Sources: Human M10; Programmer m1, m2, m4; Scholar m4.)*
- **`[M8]` Diagram Repairs & 2 New TikZ Diagrams:** Fix `fig:m09_rabin_karp_rolling` and `fig:m09_trie_vector_pool`; rename/verify `fig:m09_kmp_fallback`; build new `fig:m09_zbox_mirror` and `fig:m09_manacher_mirror`. *(Sources: Visual M1, M2, M5, E1, E2; Human E2.)*
- **`[M9]` Exercises & Solutions Quality Overhaul:** Fix Ex 2 Solution (missing inner `% M` AND `+ M`); move Ex 7 into Section 3.1 and add a Section 3.4 Binary Search + Hash drill; eliminate self-spoiled Ex 8 `"aaab"` (use fresh `"ababa"` Z-box clamping bug or `Trie::insert` dangling-reference `Debug` drill, noting `"aaab"` outputs `[0, 2, 2, 2]` if discussed in prose); replace Ex 3/12/13 duplicates (use $M = 13$ in Ex 12 to force wraparound + negative mod guard; replace Ex 13(2) with Bitwise Trie / Manacher $O(1)$ query check; fix Ex 13(3) Solution to cite out-of-bounds `pattern[0]` read first); rewrite Ex 9 (`Triage`) with disguised cold scenarios including False-Friend disambiguation; scrub Section 4 hint leak from Ex 11; tighten Ex 14 Solution ($\pi[j-1] \le j - 1 < j$, $N \ge 2$, $\le N-2$ `while` steps, $\le 2N-3$ comparisons). *(Sources: Human M12; Naive Reader m4; Programmer M8, M9; Scholar M9, M10; Visual M9, m4.)*
- **`[M10]` Section 6 & 7 Triage, Comparison & Complexity Polish:** Add conversational "KMP vs. Z vs. Double Hash Under Pressure" guide in Section 6; fix cyclic rotation (`|A| = |B|`) and border (*proper*, plus Z-array extraction formula) rows; add rows for all new patterns; fix `MSB $\to$ LSB` spacing and `(\sum Z[i] + N)` explanation; replace redundant Section 7 cheat-sheet box with a Pre-Coding String Sanity Checklist; add `\subsection*{Complexity Reference Table}`; widen `Space` (`2.2cm`) and Section 3 `Speedup` (`2.9cm`); qualify expected vs. worst-case and constant-$\Sigma$ complexities. *(Sources: Human M11, m5; Naive Reader m2; Scholar M1, M5, M8, m3; Visual m3.)*
- **`[M11]` Preamble Sync, `\modlink`, `\idxterm`, Label Prefixing, Notation Hygiene, Glossary & Further Reading:** Sync preamble to `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\subsectionbreak` `11\baselineskip`, `notationbox` `\Needspace*{7\baselineskip}`, `hyperref` last, `\whybeat`, `\providecommand{\modlink}[2]{#2}`, synced `\lstset`); convert all plain `Module XX` to `\modlink{mXX}{...}` and change `"jump to"` $\to$ `"turn to"`; prefix all non-`sol:` labels with `m09_`; expand `\idxterm{...}` to 14–18 Title Case, singular, `makeindex`-safe entries (remove raw `$\pi$` from KMP index entry); de-overload `$P$` (`\mathrm{pow}_B[k]` for hash powers, local `notationbox` in Sections 2.1 and 2.7); standardize sentinels to `\texttt{'\#'}`; complete Section 8 Glossary (all missing terms & symbols); convert Section 9 URLs to `\url{https://...}`; append one concise print-native `2026-12-23` Version History row. *(Sources: Visual M5, M6, M7, M8, m1, m2, m4, m5; Scholar m2; Naive Reader m5.)*

### Accepted Expansions (`[E1]`–`[E6]`)
- **`[E1]`** Two new native TikZ diagrams: `fig:m09_zbox_mirror` and `fig:m09_manacher_mirror`.
- **`[E2]`** KMP border chains (`k = pi[k-1]`), $O(N)$ prefix-occurrence counting (`cnt[pi[i-1]] += cnt[i]`), and concise KMP prefix automaton $\operatorname{aut}[i][c]$ DP bridge (`\modlink{m06}{Module~06}`).
- **`[E3]`** Manacher $O(N)$ total palindrome count $\sum \lfloor(P[i]+1)/2\rfloor$, $O(1)$ slice check $P[l+r+1] \ge r - l + 1$, distinct-palindromes $\le N$ proof, and "Pause & Marvel: One Trick, Two Symmetries" reflection linking Z and Manacher.
- **`[E4]`** Binary Search + Double Hash extensions: $O(\log N)$ arbitrary-substring LCP & lexicographical comparison, $O(N \log N)$ minimal cyclic shift, and $O(1)$ forward+reverse palindrome hash.
- **`[E5]`** Trie augmentation (`pass_count`, `end_count`, `count_prefix`, lazy `erase`, wildcard DFS) + standalone `BitwiseTrie` + Max XOR Subarray reduction (`\modlink{m12}{Module~12}`).
- **`[E6]`** Anti-Hash runtime-randomized base idiom (`DoubleHash::withRandomBases`), length-bucketed multi-pattern `DoubleHash`, and concise "Beyond Module 09" Horizon Box (Aho-Corasick, Suffix Array/Automaton).

---

## Stage 3A — C++23 Engineer Worklist (`cpp-engineer`, Template S3-A1)

Write verified standalone C++23 listings to `.agents/scratch/m09/stage3/sec5_code.tex` and live unit-test results to `.agents/scratch/m09/stage3/cpp_test_report.md`. **Never edit `learning_materials/` directly.**

1. **Global Requirements (All 6 Listings):**
   - Explicit `#include` headers (including `#include <cstddef>` for `std::size_t` / `std::ptrdiff_t`), zero `using namespace std;`, `[[nodiscard]]`, zero `-Wall -Wextra -Werror` warnings (and clean under `-Wsign-conversion` or clean explicit indexing).
   - Compile AND run live edge-case + randomized stress unit tests against brute-force oracles inside `<external_temp_dir>` (then delete `<external_temp_dir>`).
2. **Listing 5.1 — `DoubleHash` (Fixed & Randomized Bases), `queryPacked`, `rabinKarpSearch`, and `lcpLength` (`[B1]`, `[B3]`, `[E4]`, `[E6]`):**
   - Default bases strictly $> 256$: `B1 = 311, M1 = 1'000'000'007LL` and `B2 = 317, M2 = 1'000'000'009LL` (documenting $B > 256$, $\gcd(B, M) = 1$, $(M - 1)^2 < 2^{63}$).
   - Provide an optional constructor or static factory `DoubleHash::withRandomBases(std::string_view s)` (seeding `B1, B2` in `[257, M - 1]` via `std::mt19937_64` + `std::chrono::steady_clock`) demonstrating the anti-hash defense cleanly.
   - `query(std::size_t l, std::size_t r)` returning `std::optional<std::pair<std::int64_t, std::int64_t>>` (returning `{0, 0}` for valid empty slice `l == r && r <= n`, and `std::nullopt` for invalid `l > r || r > n`) — OR a `query` with documented precondition + `std::optional` safe variant; keep it crisp and ergonomic for `rabinKarpSearch` and `queryPacked`!
   - `queryPacked(std::size_t l, std::size_t r)` returning `std::optional<std::uint64_t>` (or `std::uint64_t` via `(static_cast<std::uint64_t>(x1) << 32) | static_cast<std::uint64_t>(x2)`) for direct insertion into `std::unordered_set<std::uint64_t>` or `std::ranges::sort`.
   - `rabinKarpSearch(text, pattern, bool verify = true)`: supports both fast Monte Carlo (`verify = false`) and collision-free Las Vegas (`verify = true`, verifying `text.substr(i, m) == pattern`).
   - Include a crisp 10-line `longestCommonPrefix(const DoubleHash& dh, std::string_view s, std::size_t l1, std::size_t r1, std::size_t l2, std::size_t r2)` (or `compareSubstrings`) demonstrating $O(\log N)$ LCP & lexicographical comparison!
   - **Unit Tests:** Verify zero collisions on `"Aa"` vs. `"BB"`, `"Ag"` vs. `"BB"`, `"!@"` vs. `"\"!"`, `"!F"` vs. `"\"!"`, empty strings, full-byte `0x00..0xFF`, `queryPacked` injectivity, `rabinKarpSearch` (both `verify=true/false`) vs. brute force, and `compareSubstrings` vs. `std::string_view::compare` on random slices.
3. **Listing 5.2 — KMP `computePi`, `kmpSearch`, and `countPrefixOccurrences` (`[M3]`, `[E2]`):**
   - `computePi`, `kmpSearch` (preserving overlapping matches via `j = pi[j - 1]`), and `countPrefixOccurrences(std::string_view s)` returning `std::vector<int>` of size `n + 1` where `cnt[len]` is the exact count of occurrences of prefix `s[0..len)` in `s` in $O(N)$.
   - **Unit Tests:** Empty pattern/text, all-identical `"aaaaa"`, `"ABABABC"`/`"ABABC"`, overlapping `"ababa"`/`"aba"`, `"AABAAAB"`, `"abacaba"` prefix counts `[4, 2, 2, 1, 1, 1, 1]`, and randomized stress vs. brute force.
4. **Listing 5.3 — Z-Algorithm `computeZ` and Fixed `zSearch` (`[B2]`, `[M4]`):**
   - `computeZ` and `zSearch(text, pattern, char sentinel = '#')` using `if (z[i] >= m)` (fixing `[B2]`!).
   - **Unit Tests:** `"aabxaab"`, `"aaab"`, `"abacaba"`, `"aaaaa"`, empty pattern/text, AND explicit regression tests `zSearch("a#a", "a", '#') == {0, 2}` and `zSearch("a#", "a", '#') == {0}` plus randomized stress including `'#'` in inputs!
5. **Listing 5.4 — Augmented Flat Vector-Pool `Trie` (`[M5]`, `[E5]`):**
   - `Node` with `std::array<int, 26> next`, `int pass_count = 0`, `int end_count = 0`.
   - Methods: `insert(word)` (validating `'a'..'z'`, never holding a reference across `emplace_back()`), `search(word)`, `starts_with(prefix)`, `count_word(word)`, `count_prefix(prefix)`, and `erase(word)` (checking existence first via `count_word` so failed erases never corrupt `pass_count`!).
   - **Unit Tests:** Empty string `""`, uppercase/hyphen rejection, duplicate insertions, `count_prefix` before/after `erase`, erasing absent word (no corruption), and randomized dictionary stress vs. `std::multiset<std::string>`.
6. **Listing 5.5 — Standalone `BitwiseTrie` (`[B6]`, `[E5]`):**
   - Flat vector-pool binary Trie (`std::array<int, 2> next`, `int pass_count = 0`) parameterized or defaulted to `MAX_BIT = 30` (31 bits, covering $[0, 2^{31}-1]$ using `std::uint32_t` and `(x >> b) & 1u` / `1u << b` — zero signed-shift UB!).
   - Methods: `insert(std::uint32_t x)`, `erase(std::uint32_t x)` (safe existence check), `empty()`, and `maxXor(std::uint32_t x)` returning `std::optional<std::uint32_t>` (returns `std::nullopt` if trie is empty).
   - **Unit Tests:** `{3, 5, 9, 14}` (`maxXor(3)=13`, `maxXor(5)=12`), `{0}`, duplicates + `erase`, `0` and `(1u << 30) - 1`, Max XOR Subarray via prefix XORs vs. $O(N^2)$ brute force on random arrays!
7. **Listing 5.6 — Manacher `manacherRadii`, `longestPalindromeManacher`, `countPalindromicSubstrings`, and `isPalindromeSlice` (`[B5]`, `[E3]`):**
   - `manacherRadii(std::string_view s)` returning `std::vector<int>` of size `2 * n + 1` (for $n \ge 0$; empty `s` returns `{0}` or `{}` consistently documented).
   - `longestPalindromeManacher(std::string_view s)` returning `std::string_view` built on `manacherRadii`.
   - `countPalindromicSubstrings(std::string_view s)` returning `std::int64_t` via $\sum \lfloor (p[i] + 1) / 2 \rfloor$.
   - `isPalindromeSlice(const std::vector<int>& p, std::size_t l, std::size_t r)` (inclusive `[l, r]`, checking `p[l + r + 1] >= static_cast<int>(r - l + 1)` with bounds guard).
   - **Unit Tests:** Empty string, 1-char `"a"`, `"aba"`, `"abba"`, `"aaa"` (count 6), `"ababa"` (count 9), `"ababab"` (radii `[0,1,0,3,0,5,0,5,0,3,0,1,0]`), `"abacaba"`, all slices `isPalindromeSlice` vs. brute force on random strings!

---

## Stage 3A — Diagram Artist Worklist (`diagram-artist`, Template S3-A2)

Write verified `\begin{figure}...\end{figure}` environments to `.agents/scratch/m09/stage3/diagrams.tex` and visual inspection results to `.agents/scratch/m09/stage3/diagram_report.md`. Use ONLY active `complete_study_guide.tex` TikZ libraries (`arrows.meta,positioning,decorations.pathreplacing`) and `canonical_preamble.tex` colors/styles. Render & visually inspect every single figure PNG in `<external_temp_dir>`, iterate until spotless, then delete `<external_temp_dir>`. **Never edit `learning_materials/` directly.**

1. **Fix & Rename `fig:m09_rabin_karp_rolling` (`[M8]`, Visual M1):**
   - Fix `Text $T$:` collision with the left blue border of `Window $W_1$` (shift tape rightward cleanly within `0..15.6cm`).
   - Fix green ingestion arrow (`+ 'd'`) so it does not slice across `Window $W_2$`'s dashed bottom border (anchor eviction/ingestion arrows cleanly to outer borders).
   - Update the bottom Double Hashing card to reflect byte-safe bases `(311, 10^9+7)` and `(317, 10^9+9)` (or note lowercase $31, 37$ vs. full-byte $311, 317$ so it matches `[B1]` with zero contradiction!).
2. **Rename & Verify `fig:m09_kmp_fallback` (`[M8]`, Visual M5):**
   - Rename label from `fig:kmp_fallback` to `fig:m09_kmp_fallback` and render/inspect to verify crisp arrow routing, label clearances, and clean alignment of `P[0..4]` under `T[2..6]`.
3. **Fix & Rename `fig:m09_trie_vector_pool` (`[M8]`, Visual M2):**
   - Increase vertical spacing between Levels 1 and 2 to $\ge 1.85\text{ cm}$ so vertical edge labels (`'a'`, `'o'`) never swallow arrowheads; offset vertical edge labels cleanly off the arrow shaft.
   - Resize/reposition the dashed teal `Shared prefix "ca"` box so it frames nodes `1`–`2` (or node `2` cleanly) without cutting through `'a'`, `'r'`, or `'t'` labels/edges.
   - Update the right-hand struct panel to include `pass_count` and `end_count` (matching Listing 5.4's augmented `Trie::Node`!).
4. **NEW `fig:m09_zbox_mirror` (`[E1]`, Human E2, Visual E1):**
   - Native page-wide (`0..15.6cm`) two-panel TikZ figure using canonical `lmbox`/`lmactive`/`lmaccepted`/`lmpruned` styles:
     - **Top Panel (Mirror Reuse on `"aabxaab"`):** Show prefix copy `S[0..2]` aligned/linked to Z-box `[L=4, R=6]` (`S[4..6]`), highlighting index `i = 5` mapping to photocopy twin `k = i - L = 1` (`Z[1] = 1 < R - i + 1 = 2`), yielding `Z[5] = 1` in $O(1)$.
     - **Bottom Panel (Mandatory Wall Clamping on `"aaab"`):** Show Z-box `[L=1, R=2]` (`"aa"`), index `i = 2` mirroring to `k = 1` (`Z[1] = 2`), red dashed wall at `R = 2` showing unseen `S[3] = 'b'`, clamping `min(R - i + 1, Z[1]) = min(1, 2) = 1` so `"ab"` is never falsely matched against `"aa"`.
5. **NEW `fig:m09_manacher_mirror` (`[E1]`, Human E2, Visual E2):**
   - Native page-wide (`0..15.6cm`) TikZ figure using transformed `"ababab"` ($T = \text{"\#a\#b\#a\#b\#a\#b\#"}$, indices $0 \dots 12$):
     - Show active rightmost palindrome centered at `C = 7` with left edge `2C - R = 2` and right wall `R = 12` (radius `P[7] = 5`).
     - Draw symmetric mirror arc across `C = 7` connecting `i' = 5` (`P[5] = 5`, extending outside left edge `2`) to `i = 9` (`R - i = 3`), visually highlighting why the region past `R = 12` is unverified (red dashed wall) and why `P[9]` must clamp to `min(R - i, P[5]) = min(3, 5) = 3`.
     - Include a concise bottom key showing the index-decoding rule (`start = (i - P[i]) / 2`, `length = P[i]`).

---

## Stage 3B — Prose, Math, Examples, Exercises & Hygiene Worklist (`prose-writer`, Template S3-B)

Integrate `stage3/sec5_code.tex` and `stage3/diagrams.tex` **verbatim** into `learning_materials/09.string_algorithms.tex`. Follow every item `[B1]`–`[B7]`, `[M1]`–`[M11]`, and `[E1]`–`[E6]` above, with special attention to:
1. **Preamble & Front Matter (`[B4]`, `[M1]`, `[M11]`):**
   - Sync preamble to `canonical_preamble.tex` (`headheight=22pt`, `\arraystretch=1.32`, `\subsectionbreak` `11\baselineskip`, `notationbox` `\Needspace*{7\baselineskip}`, `hyperref` last, `\whybeat`, `\providecommand{\modlink}[2]{#2}`, full `\lstset` keyword union).
   - Restore canonical Front Matter banner padding (`12pt`) and `\small\tableofcontents` (`\vspace{2pt}`).
   - Warm up `overviewbox` (4–5 lines max) with a vivid hook; enrich `prereqbox` with closed vs. half-open slice convention, $\binom{23}{2} = 23 \times 22 / 2 = 253$, $N^2/2 \approx M \Rightarrow N \approx \sqrt{M}$, and `\modlink{m02}{Module~02}`, `\modlink{m08}{Module~08}`, `\modlink{m12}{Module~12}`.
2. **Section 1–4 Clean-Slate & Deep Elevation (`[B4]`–`[B7]`, `[M1]`–`[M6]`, `[E1]`–`[E6]`):**
   - Keep every prose paragraph crisp (**4–5 rendered PDF lines, ~60–80 words**); weave natural human narrative bridges between boxes and figures; reference every figure (`Figure~\ref{fig:m09_...}`) in the adjacent prose.
   - Maintain **100% Prose-to-Code Parity** against `stage3/sec5_code.tex` (especially `DoubleHash` bases `311, 317` & `queryPacked`, `zSearch` `>= m`, augmented `Trie`, `BitwiseTrie`, and `manacherRadii`).
   - Add local `notationbox` at every subsection introducing 2+ new symbols (Sections 2.1, 2.2/2.3, 2.5, 2.7), de-overloading `$P$` (`\mathrm{pow}_B[k]` for hash powers).
   - Standardize sentinel literals to `\texttt{'\#'}` (never `\text{`\#'}`).
   - Include a crisp **"Pause & Marvel: One Trick, Two Symmetries"** reflection connecting Z-box shift symmetry and Manacher mirror symmetry.
3. **Section 5–9 & Back Matter (`[M7]`, `[M9]`, `[M10]`, `[M11]`):**
   - Add warm "reading the tricky lines" walkthroughs before/alongside every Section 5 listing.
   - Add "KMP vs. Z vs. Double Hash Under Pressure" in Section 6; fix all lookup table preconditions/rows.
   - Replace Section 7's redundant cheat-sheet box with a Pre-Coding String Sanity Checklist; add `\subsection*{Complexity Reference Table}`; widen `Space` (`2.2cm`) and Section 3 `Speedup` (`2.9cm`).
   - Complete Section 8 Glossary (all core concepts & math symbols); upgrade Section 9 URLs to `\url{https://...}`.
   - Overhaul inline + Practice Sheet exercises (6–8 inline + 6 Practice Sheet drills spanning all 6 modes `Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`) eliminating every duplicate, self-spoiler, hint leak, and solution math bug (`[M9]`).
   - Expand `\idxterm{...}` to **14–18** Title Case, singular, `makeindex`-safe entries (zero raw math inside `\idxterm`).
   - Enforce **zero interactivity wording** (`"jump to"` $\to$ `"turn to"`) and **strictly platform-agnostic prose**.
   - Append one concise, print-native `2026-12-23` row to **Version History** (leaving all 6 prior rows untouched).
4. **Queue for `00.problem_solving_guide.tex` (Record in `stage3/writer_handoff.md` — do NOT edit `00A` now):**
   - Arbitrary-substring LCP / lexicographical comparison / minimal cyclic shift $\to$ Binary Search + Double Hash ($O(\log N)$ / $O(N \log N)$).
   - Maximum XOR subarray $\to$ Prefix XOR (`\modlink{m12}{Mod.~12}`) + Bitwise Trie.
   - Prefix frequency counts / dynamic dictionary erase $\to$ Augmented Flat Vector-Pool Trie (`pass_count` / `end_count`).
   - $O(1)$ arbitrary palindrome slice query / $O(N)$ total palindrome count $\to$ Manacher radii (`P[l+r+1] >= r-l+1`, $\sum \lfloor(P[i]+1)/2\rfloor$) or Forward + Reverse Double Hash.
   - All borders / count all prefix occurrences in $O(N)$ $\to$ KMP border chain + reverse accumulation (`cnt[pi[i-1]] += cnt[i]`).
   - Multi-pattern search $\to$ Length-Bucketed Double Hash / Aho-Corasick horizon note.
