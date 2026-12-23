# Stage 3B Writer Handoff — `m09` (`learning_materials/09.string_algorithms.tex`)

- **Date:** `2026-12-23`
- **Role:** Prose & Teaching Writer (`prose-writer`, Clean Context)
- **Updated Target:** `learning_materials/09.string_algorithms.tex`
- **Pre-Stage-4 Automated Verification:** `python3 learning_materials/verify_learning_materials.py learning_materials/09.string_algorithms.tex --strict-dir --cpp` -> **PASS (`cpp_checked=6`, 0 errors, 0 warnings)**; verbatim parity confirmed for all 6 listings in `.agents/scratch/m09/stage3/sec5_code.tex` and all 5 figures in `.agents/scratch/m09/stage3/diagrams.tex`; 14/14 `tryitbox` <-> `sol:ex*` parity confirmed; 34/34 non-solution labels prefixed with `m09_`; 18 `makeindex`-safe `\idxterm` entries; zero interactivity wording in visible prose.

---

## 1. Clean-Slate Rewritten Sections (Charter Rule 5)

The following sections/subsections were discarded and written fresh from a blank whiteboard (preserving canonical visual shell, `tcolorbox` hierarchy, verified TikZ diagrams, and immutable Version History rows):
1. **Section 1 (`sec:m09_foundations` — Foundations of String Processing):** Opened with hidden-$O(L)$ cost of innocent `==`/`.substr()`, contrasted $N(N+1)/2$ substring occurrences vs. distinct substrings vs. $2^N$ subsequences (`\modlink{m06}{Module~06}`), motivated non-empty proper borders via repeating-banner overlap, and taught `std::string_view` via the "photocopying a page vs. placing two bookmarks" analogy.
2. **Section 2.2 (`sec:m09_kmp` — KMP & Prefix Function):** Rewritten around "refuse to waste characters you already matched," Border-Chain Lemma proof, self-matching `computePi` epiphany + loop invariant, post-match `j = pi[j - 1]` overlap preservation, staircase/piggy-bank amortized $O(N)$ proof ($\le N-2$ `while` steps, $\le 2N-3$ logical comparisons for $N \ge 2$), explicit `Figure~\ref{fig:m09_kmp_fallback}` integration, and domino-chaining periodicity derivation (+ Fine--Wilf note).
3. **Section 2.3 (`sec:m09_z_algo` — The Z-Algorithm):** Rewritten around the "photocopied ribbon" mental model, explicit LCP definition, all 3 distinct Z-box cases (outside, strict interior, wall clamping), complete match-and-mismatch $O(N)$ proof ($\le 2N-2$ comparisons), sentinel-safe `Z[i] >= |P|` rule, and `Figure~\ref{fig:m09_zbox_mirror}` integration.
4. **Section 2.5 (`sec:m09_bitwise_trie` — NEW Dedicated Bitwise Trie Subsection):** Promoted from 3-sentence box to full whiteboard lesson: 1-bit binary alphabet $\{0,1\}$, $\oplus$ definition, preconditions $0 \le a_i < 2^W$ and $N \ge 2$, greedy MSB-to-LSB optimality proof ($2^k > 2^k - 1$), 3-bit warm-up trace on `{2, 5, 6}`, Maximum XOR Subarray via Prefix XOR (`\modlink{m12}{Module~12}`), and unsigned-shift / empty-prefix `watchoutbox`.
5. **Sections 2.6 & 2.7 (`sec:m09_expand_center` & `sec:m09_manacher` — Split Expand Around Center & Manacher's Algorithm):** Replaced 36-line stub with two full subsections: Expand Around Center ($2N-1$ centers, counting `"abba"`, $O(N^2)$ failure on `"aaa...a"`), then Manacher's sentinel parity proof (why maximal palindromes end on `\texttt{'\#'}` and `start = (i - P[i])/2`), "hall of mirrors" 3-case invariant, `Figure~\ref{fig:m09_manacher_mirror}`, complete $O(N)$ match+mismatch proof, plain-English `formulabox` translation, three $P$-array superpowers ($O(N)$ count $\sum \lfloor(P[i]+1)/2\rfloor$, $O(1)$ slice check $P[l+r+1] \ge r-l+1$, $\le N$ distinct palindromes theorem), and **"Pause & Marvel: One Trick, Two Symmetries"** box linking Z and Manacher.
6. **Section 3 (`sec:m09_patterns` — Key Algorithmic Patterns):** Scrapped 36-line stub and rewrote into 5 cold-problem pattern subsections (`3.1` Sentinel Reductions with $|A|=|B|$ & full shortest-palindrome proof; `3.2` Exact Periodicity vs. Wildcard False-Friend `\modlink{m02}{Module~02}`; `3.3` KMP Border Chains, $O(N)$ Prefix Counting on `"abacaba"`, and Prefix Automaton DP bridge `\modlink{m06}{Module~06}`; `3.4` Binary Search + Double Hash for LRS/LCS, $O(\log N)$ LCP & Lex Compare, $O(N \log N)$ Minimal Cyclic Shift, and $O(1)$ Forward+Reverse Palindrome Hash; `3.5` Length-Bucketed Multi-Pattern Double Hash + "Beyond Module 09" Horizon Box).
7. **Section 4 (`sec:m09_examples` — Worked Examples):** Scrapped recycled examples (`"ABABAB"`/`"ABABA"`, `"abacaba"`) and wrote 6 fresh cold-problem walkthroughs guarded with `\Needspace*{10\baselineskip}` and compact `booktabs` state tables.

*(Sections 2.1 and 2.4 also received deep whiteboard elevation for narrative hooks, ASCII-sum anagram failure, Birthday Paradox prose math, byte-safe preconditions, anti-hash defense, Trie augmentation `pass_count`/`end_count`/lazy `erase`, memory trade-offs, and wildcard DFS.)*

---

## 2. Checklist Mapping (`[B1]`–`[B7]`, `[M1]`–`[M11]`, `[E1]`–`[E6]`)

| ID | Status | Summary of Implementation |
|---|---|---|
| `[B1]` | Done | Integrated verbatim Listing 5.1 with `DEFAULT_B1 = 311, DEFAULT_B2 = 317` ($> 256$) + `randomBases()`/`withRandomBases()`; bridged Section 2.1's lowercase `c - 'a' + 1` ($B=31$) to full-byte `unsigned char + 1` ($B > 256$) with explicit `"Aa"`/`"BB"` ($2{,}144$) collision proof and all 3 preconditions ($B > \max_c \operatorname{val}(c)$, $\gcd(B,M)=1$, $(M-1)^2 < 2^{63}$). |
| `[B2]` | Done | Integrated verbatim Listing 5.3 using `if (z[i] >= m)` for `i >= m + 1`; explained in Section 2.3 and Section 5.3 why `>= m` prevents dropped matches on sentinel collision while staying $100\%$ exact. |
| `[B3]` | Done | Added explicit Section 2.1 bridge contrasting $O(1)$-space sliding-window Rabin-Karp (Las Vegas vs. Monte Carlo) and $O(N)$-space prefix `DoubleHash`; documented `queryPacked(l, r)` 64-bit packing ($M_1, M_2 < 2^{30} < 2^{32}$) matching Section 3.4 and Listing 5.1. |
| `[B4]` | Done | Broke mechanical box stacking across Sections 1–4 with human narrative bridges and 4–5 line paragraphs; restored canonical Front Matter banner padding (`top=12pt, bottom=12pt`) and `\vspace{2pt}` + `\small\tableofcontents`. |
| `[B5]` | Done | Split Section 2.5 into full Sections 2.6 (Expand Around Center) & 2.7 (Manacher's Algorithm) with local `notationbox`, parity proof, `fig:m09_manacher_mirror`, complete $O(N)$ proof, $P$-array superpowers, and "Pause & Marvel" reflection. |
| `[B6]` | Done | Promoted Bitwise Trie to dedicated Section 2.5 fixing "2-bit" -> "1-bit (binary) alphabet $\{0,1\}$", defining $\oplus$, proving $2^k > 2^k - 1$, showing Max XOR Subarray (`\modlink{m12}{Module~12}`), and integrating verbatim Listing 5.5 (`BitwiseTrie` & `maxXorSubarray`). |
| `[B7]` | Done | Rewrote Section 3 into 5 full subsections (`3.1`–`3.5`) covering all sentinel reductions, periodicity vs. wildcard False-Friend, border chains / prefix counting / prefix automaton, BS + Double Hash suite, and length-bucketed multi-pattern hashing + Beyond Module 09 Horizon Box. |
| `[M1]` | Done | Rewrote Section 1; warmed `overviewbox`; enriched `prereqbox` with closed `[l..r]` vs. half-open `[l..r)` slices, expanded $\binom{23}{2} = 23 \times 22 / 2 = 253$ and $N^2/2 \approx M \Rightarrow N \approx \sqrt{M}$, and `\modlink` to Modules 02, 08, 12. |
| `[M2]` | Done | Elevated Section 2.1 with ASCII-sum anagram failure (`"cat"` vs. `"act"`), Birthday Paradox pair-counting in prose, 3 preconditions, anti-hash randomized base defense, and Las Vegas vs. Monte Carlo contrast. |
| `[M3]` | Done | Clean-slate rewrote Section 2.2 with Border-Chain Lemma, `computePi` self-matching, staircase/piggy-bank proof, `Figure~\ref{fig:m09_kmp_fallback}` citation, post-match overlap `j = pi[j-1]`, and domino periodicity + Fine--Wilf intuition. |
| `[M4]` | Done | Clean-slate rewrote Section 2.3 with photocopied-ribbon model, all 3 Z-box cases, complete match+mismatch $O(N)$ proof, first-use LCP definition, plain-English table entry referencing Section 3.3, $|P| \ge 1$ & $i > |P|$, and `Figure~\ref{fig:m09_zbox_mirror}`. |
| `[M5]` | Done | Elevated Section 2.4 with autocomplete dead-end hook (`"xzq"`), `"car"`/`"cat"`/`"cart"` narration, `pass_count`/`end_count`/lazy `erase`, dangling-reference `emplace_back` warning, concrete byte math + $O(L)$ vs. $O(L \cdot \Sigma)$ qualification, and wildcard DFS walkthrough. |
| `[M6]` | Done | Clean-slate rewrote Section 4 into 6 fresh, non-recycled cold-problem examples with `\Needspace*{10\baselineskip}` and `booktabs` state tables (Ex 4.1 KMP `"abaacabaabaab"`/`"abaab"` + periodicity; Ex 4.2 RK `"dabcba"`/`"cba"` $M=13$ spurious hit + negative wraparound; Ex 4.3 Z `"aba#abababa"`; Ex 4.4 Bitwise Trie `{3,5,9,14}` + subarray `[3,6,12,7]`; Ex 4.5 BS+Hash `"bananab"` LRS + lex compare; Ex 4.6 Manacher `"ababab"` exercising strict $i < R$ vs. $i = R$ and wall clamping at $i=9, 11$). |
| `[M7]` | Done | Added warm "Reading the tricky lines" walkthroughs before all 6 verbatim Stage-3A C++23 listings in Section 5 (`cpp_checked=6`, 0 warnings). |
| `[M8]` | Done | Integrated all 5 verified Stage-3A TikZ figures verbatim (`fig:m09_rabin_karp_rolling`, `fig:m09_kmp_fallback`, `fig:m09_zbox_mirror`, `fig:m09_trie_vector_pool`, `fig:m09_manacher_mirror`), each referenced in prose. |
| `[M9]` | Done | Overhauled all 14 exercises & solutions: fixed Ex 2 solution (both inner `% M` and `+ M`); refreshed Ex 3 periods (`"XYZXYZXYZ"`/`"XYZXYZX"`); refreshed Ex 4 Z-trace (`"abaababa"`); upgraded Ex 5 to augmented Trie `erase`/`count_prefix`; upgraded Ex 6 with $O(1)$ slice check; moved Ex 7 to Section 3.1; added Section 3.4 BS+Hash drill as Ex 8; overhauled Ex 9 (`Triage` with Wildcard False-Friend), Ex 10 (`Debug`: KMP `j=0` + unclamped Z on fresh `"ababa"`), Ex 11 (scrubbed Section 4 hint leak), Ex 12 (wraparound + negative guard on `"badc"` $M=13$), Ex 13 (replaced duplicate Trie check with `isPalindromeSlice` & empty `BitwiseTrie::maxXor`; fixed empty-pattern solution to cite OOB `pattern[0]` read first), and Ex 14 (tight $N \ge 2$, $\le N-2$ `while` steps, $\le 2N-3$ comparisons + witness `"aaab"`). |
| `[M10]` | Done | Added conversational "KMP vs. Z vs. Double Hash Under Pressure" in Section 6; fixed rotation (`|A|=|B|`), proper border (+ Z extraction), `MSB $\to$ LSB` spacing, and $\sum Z[i] + N$ explanation; added all new rows; replaced redundant Section 7 cheat-sheet box with 5-point Pre-Coding String Sanity Checklist; added `\subsection*{Complexity Reference Table}` with widened `Space` (`2.2cm`) and Section 3 `Speedup` (`2.9cm`) and qualified expected/worst-case/constant-$\Sigma$ complexities. |
| `[M11]` | Done | Synced preamble (`headheight=22pt`, `\arraystretch=1.32`, `\subsectionbreak` `11\baselineskip`, `notationbox` `\Needspace*{7\baselineskip}`, `hyperref` last, `\whybeat`, `\providecommand{\modlink}[2]{#2}`, synced `\lstset`); converted all cross-module references to `\modlink{mXX}{...}` and `"jump to"` -> `"turn to"`; prefixed all 34 non-`sol:` labels with `m09_`; expanded `\idxterm` to 18 Title Case `makeindex`-safe entries (zero raw math); de-overloaded `$P$` via `\mathrm{pow}_B[k]` + local `notationbox`es; standardized sentinels to `\texttt{'\#'}`; completed Section 8 Glossary; upgraded Section 9 URLs to `\url{https://...}`; appended concise print-native `2026-12-23` Version History row (all 6 prior rows untouched). |
| `[E1]`–`[E6]` | Done | All six accepted expansions fully integrated across Sections 2, 3, 4, 5, 6, 7, 8, and exercises. |

---

## 3. Newly Added Calculations, Traces & Examples for Stage-4 Python Auditing

Stage-4 Scholar / Python Auditor should independently verify the following newly authored numerical calculations and traces:
1. **Section 2.1:**
   - `"cat"` ($2{,}934$) vs. `"act"` ($1{,}074$) under `c - 'a' + 1`, $B = 31, M = 10^9 + 7$.
   - Deterministic byte collision under $B = 31$, `unsigned char + 1`: `H("Aa") = 66*31 + 98 = 2144 == 67*31 + 67 = H("BB")`.
   - Birthday Paradox: $\binom{23}{2} = 253$; $\binom{10^5}{2} \approx 5 \times 10^9$; $1 - e^{-5} \approx 99.3\%$; double hash risk $\approx 5 \times 10^{-9}$.
2. **Section 2.5:** 3-bit Bitwise Trie warm-up on $\{2, 5, 6\}$ (`maxXor(2) = 7` via $2 \oplus 5$).
3. **Section 2.6:** Expand Around Center count on `"abba"` $= 6$.
4. **Section 3.3:** `countPrefixOccurrences("abacaba")` $= [0, 4, 2, 2, 1, 1, 1, 1]$ (1-indexed lengths $1..7$: `[4, 2, 2, 1, 1, 1, 1]`).
5. **Section 4 Worked Examples (All 6 Fresh):**
   - **Ex 4.1:** `computePi("abaab") = [0,0,1,1,2]`, `kmpSearch("abaacabaabaab", "abaab") = [5, 8]` (2-hop fallback at $i=4$: $4 \to 1 \to 0$); periodicity of `"abaaba"` ($p=3$, exact) vs. `"abaabaab"` ($p=3$, $8 \bmod 3 = 2$).
   - **Ex 4.2:** Rabin-Karp on `T = "dabcba"`, `P = "cba"`, $B = 10, M = 13$: $B^2 \bmod 13 = 9$, $H(\text{"cba"}) = 9$; Window 0 (`"dab"`) $= 9$ (spurious hit); Window 1 (`"abc"`) raw evict $-1 \to 12 \to 3 \to 6$; Window 2 (`"bcb"`) raw evict $-3 \to 10 \to 9 \to 11$; Window 3 (`"cba"`) $= 9$ (true match at index 3).
   - **Ex 4.3:** `computeZ("aba#abababa") = [0,0,1,0,3,0,3,0,3,0,1]`, matches at text indices `0, 2, 4`.
   - **Ex 4.4:** 4-bit Bitwise Trie on `{3, 5, 9, 14}` (`maxXor(3) = 13`, `maxXor(5) = 12`) + prefix XORs of `[3, 6, 12, 7]` $= [0, 3, 5, 9, 14]$, max subarray XOR $= 14$ (`A[0..3]`).
   - **Ex 4.5:** `"bananab"` LRS $= \text{"ana"}$ (length $3$, indices $1$ and $3$; binary search `mid = 3, 5, 4`); `compareSubstrings` on `"ananab"` vs. `"anab"` gives `LCP = 3`, `'n' > 'b'`, returns `+1`.
   - **Ex 4.6:** `manacherRadii("ababab") = [0,1,0,3,0,5,0,5,0,3,0,1,0]`, total count $= 12$, `isPalindromeSlice(p, 1, 5) = true`, `isPalindromeSlice(p, 0, 3) = false`, clamping at $i = 9$ and $i = 11$, strict $i < R$ vs. $i = R$ at $i = 2, 12$.
6. **Exercises (`ex1`–`ex14`):**
   - `ex1`: `"aaaa"` has $10$ non-empty substring occurrences and $4$ distinct substrings.
   - `ex3`: `"XYZXYZXYZ"` ($\pi[8]=6, p=3$, yes) and `"XYZXYZX"` ($\pi[6]=4, p=3$, no).
   - `ex4`: `computeZ("abaababa") = [0,0,1,3,0,3,0,1]` with box updates $[2,2], [3,5], [5,7]$.
   - `ex5`: Augmented Trie after `insert("cat"), insert("cart"), insert("cat"), erase("car"), erase("cat")` -> `count_word("car")=0, count_word("cat")=1, count_prefix("ca")=2, starts_with("car")=true`, 6 nodes.
   - `ex6`: `"aaa"` count $6$, `"ababa"` count $9$; `"abba"` $P[4]=4 \ge 2$ (true), $P[3]=1 < 3$ (false).
   - `ex8`: `"mississippi"` slices `[1..7)` vs `[4..10)` -> `mid = 3, 5, 4`, `LCP = 4`, `'s' > 'p'` -> `+1`.
   - `ex10(2)`: Unclamped Z on `"ababa"` outputs `[0,0,3,0,3]` vs true `[0,0,3,0,1]`.
   - `ex12`: Rolling hash slide on `"badc"` ($B=10, M=13, L=2$): `"ba" -> 8`, `"ad" -> 1`, `"dc"` raw evict `1 - 10 = -9` (`+13 -> 4`) `-> 4`.
   - `ex13`: `"aaaaa"` count $= 15$; `"ababab"` `isPalindromeSlice(P, 2, 4) = true`, `(0, 3) = false`.
   - `ex14`: Tight `computePi` bound for $N \ge 2$: $\le N - 2$ `while` steps, $\le 2N - 3$ logical comparisons, witness `"aaab"` ($N = 4$, $2$ `while` steps).

---

## 4. Pending `00.problem_solving_guide.tex` Sync Queue (For Coordinator / Phase E5.2)

Do NOT edit `00.problem_solving_guide.tex` now; append these 6 new `m09` signal/routing entries to the Pending Sync Queue:
1. **Arbitrary-substring LCP / lexicographical comparison / minimal cyclic shift** -> Binary Search + Prefix Double Rolling Hash (`longestCommonPrefix` / `compareSubstrings`, $O(\log N)$ per query / $O(N \log N)$ minimal shift) -> `\modlink{m09}{Module~09}`.
2. **Maximum XOR subarray** -> Prefix XOR (`\modlink{m12}{Module~12}`) + Bitwise Trie (`maxXorSubarray`, $O(N \cdot W)$) -> `\modlink{m09}{Module~09}`.
3. **Prefix frequency counts / dynamic dictionary word deletion** -> Augmented Flat Vector-Pool Trie (`pass_count`, `end_count`, lazy `erase`, $O(L)$ per op) -> `\modlink{m09}{Module~09}`.
4. **$O(1)$ arbitrary palindrome slice query / $O(N)$ total palindrome count** -> Manacher radii (`P[l+r+1] >= r-l+1`, $\sum \lfloor(P[i]+1)/2\rfloor$) or Forward + Reverse Double Hash -> `\modlink{m09}{Module~09}`.
5. **All borders / count occurrences of every prefix in $O(N)$ / pattern-avoiding string DP** -> KMP border chain (`k = pi[k-1]`), reverse accumulation (`cnt[pi[i-1]] += cnt[i]`), and KMP Prefix Automaton ($\operatorname{aut}[i][c]$) -> `\modlink{m09}{Module~09}`.
6. **Multi-pattern search ($K$ patterns, total length $S$)** -> Length-Bucketed Double Hash ($O(N\sqrt{S} + S)$) or Aho-Corasick Automaton horizon note -> `\modlink{m09}{Module~09}`.
