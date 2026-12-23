# Stage-4 Full Independent Python Math Audit — `m09` (`learning_materials/09.string_algorithms.tex`)

- **Date:** `2026-12-23`
- **Scope:** Independently verified every numerical example, trace, probability calculation, formula identity, diagram annotation, and exercise solution (`ex1`–`ex14`) in the revised `learning_materials/09.string_algorithms.tex` (both existing and newly authored). Temporary Python audit script was executed outside the repository and deleted immediately afterward.
- **Overall Result:** **32 / 32 suites PASS** (1 minor tightness note on S3.3 documented below for `post-scholar` review).

## Suite-by-Suite Verification Results

| Suite | Section / Target | Result | Verified Exact Values |
|---|---|---|---|
| **S1.1** | Sec 2.1 `"cat"` vs. `"act"` ($B=31, M=10^9{+}7$) | **PASS** | $H(\text{"cat"}) = 2{,}934$; $H(\text{"act"}) = 1{,}074$. |
| **S1.2** | Sec 2.1 Base-10 prefix subtraction | **PASS** | $12{,}345 - 12 \times 10^3 = 345$. |
| **S1.3** | Sec 2.1 & Prereq Birthday Paradox + Double Hash | **PASS** | $\binom{23}{2} = 253$; $\binom{10^5}{2} = 4{,}999{,}950{,}000 \approx 5 \times 10^9$; single-hash $1 - e^{-N^2/(2M_1)} = 99.33\%$; double-hash $N^2/(2 M_1 M_2) = 5.000 \times 10^{-9}$. |
| **S1.4** | Sec 2.1 Deterministic byte collision ($B=31$) | **PASS** | With `unsigned char + 1`: $H(\text{"Aa"}) = 66 \cdot 31 + 98 = 2{,}144 = 67 \cdot 31 + 67 = H(\text{"BB"})$. |
| **S1.5** | Sec 2.1 64-bit product headroom | **PASS** | $(M_2 - 1)^2 + 256 = 1{,}000{,}000{,}016{,}000{,}000{,}320 < 2^{63} - 1 \approx 9.22 \times 10^{18}$. |
| **S1.6** | Sec 2.1 Prefix subtraction identity (all slices) | **PASS** | Verified $(H[r] - (H[l] \cdot B^{r-l}) \bmod M + M) \bmod M$ matches direct byte hash on every slice of mixed-byte string ($B_1 = 311, M_1 = 10^9{+}7$). |
| **S2.1** | Sec 2.2 KMP periodicity (`"ABABAB"`, `"ABABA"`, `"ABABC"`, `"ABABAC"`) | **PASS** | $\pi(\text{"ABABAB"}) = [0,0,1,2,3,4]$ ($p=2$, exact); $\pi(\text{"ABABA"}) = [0,0,1,2,3]$ ($p=2, 5 \bmod 2 = 1$); $\pi(\text{"ABABC"}) = [0,0,1,2,0]$; $\pi(\text{"ABABAC"}) = [0,0,1,2,3,0]$ (2-hop fallback $3 \to 1 \to 0$). |
| **S2.2** | Sec 2.3 & Fig `m09_zbox_mirror` (`"aabxaab"`, `"aaab"`) | **PASS** | $Z(\text{"aabxaab"}) = [0,1,0,0,3,1,0]$; $Z(\text{"aaab"}) = [0,2,1,0]$; unclamped bug on `"aaab"` outputs $[0,2,2,2]$. |
| **S2.3** | Sec 2.4 Trie byte math & Sec 2.5 Bitwise Trie warm-up | **PASS** | $28 \times 4 = 112$ bytes/node ($\approx 56\text{ MB}$ at $5 \times 10^5$ nodes); $\{2,5,6\}$ gives $\operatorname{maxXor}(2) = 7 = 2 \oplus 5$; $14 \oplus 13 = 3 < 15 = 14 \oplus 1$. |
| **S2.4** | Sec 2.6 Expand Around Center `"abba"` | **PASS** | $2(4) - 1 = 7$ centers, $4 + 2 = 6$ palindromic substrings. |
| **S3.1** | Sec 3.1 Shortest palindrome `"aacecaaa"` | **PASS** | $\pi(\text{"aacecaaa\#aaacecaa"})[16] = 7 \implies \text{"aaacecaaa"}$. |
| **S3.2** | Sec 3.3 Border chain & prefix counts `"abacaba"` | **PASS** | $\pi = [0,0,1,0,1,2,3]$, borders $[3, 1]$, `cnt[1..7] = [4,2,2,1,1,1,1]` (matches brute force). |
| **S3.3** | Sec 3.5 Distinct pattern lengths ($S = 2 \times 10^5$) | **PASS (Note)** | Exact tight integer max solving $d(d+1)/2 \le 200{,}000$ is $d = 631$ ($199{,}396 \le 200{,}000 < 200{,}028 = 632 \cdot 633 / 2$). Text's *"at most $632$"* (from $d < \sqrt{2S} \approx 632.46$) is a valid upper bound, though $631$ is tighter. |
| **S4.1** | Worked Example 4.1 (KMP + Periodicity) | **PASS** | $\pi(\text{"abaab"}) = [0,0,1,1,2]$; matches in `"abaacabaabaab"` $= [5, 8]$ (2-hop fallback $4 \to 1 \to 0$ at $i=4$); `"abaaba"` ($p=3$, yes) vs. `"abaabaab"` ($p=3, 8 \bmod 3 = 2$, no). |
| **S4.2** | Worked Example 4.2 (Rabin-Karp $B=10, M=13$) | **PASS** | $10^2 \bmod 13 = 9$, $H(\text{"cba"}) = 9$; W0 `"dab" = 9` (spurious hit); W1 `"abc"` raw evict $-1 \to 12 \to 3 \to 6$; W2 `"bcb"` raw evict $-3 \to 10 \to 9 \to 11$; W3 `"cba" = 9` (true match idx 3). |
| **S4.3** | Worked Example 4.3 (Z-Algo `"aba#abababa"`) | **PASS** | $Z = [0,0,1,0,3,0,3,0,3,0,1]$, matches at text indices $[0, 2, 4]$. |
| **S4.4** | Worked Example 4.4 (4-bit Bitwise Trie & Subarray) | **PASS** | $\{3,5,9,14\}$: $\operatorname{maxXor}(3) = 13 = 3 \oplus 14$, $\operatorname{maxXor}(5) = 12 = 5 \oplus 9$. Subarray $[3,6,12,7]$: prefix XORs $[0,3,5,9,14]$, max subarray XOR $= 14$ ($A[0..3]$; omitting $0$ caps at $13$). |
| **S4.5** | Worked Example 4.5 (BS + Double Hash `"bananab"`) | **PASS** | LRS upper-mid trace $[3, 5, 4] \to 3$ (`"ana"` at indices $1, 3$). LCP of `"ananab"` vs. `"anab"`: upper-mid trace $[2, 3, 4] \to 3$, `'n' > 'b'` $\implies +1$. |
| **S4.6** | Worked Example 4.6 (Manacher `"ababab"`) | **PASS** | $P = [0,1,0,3,0,5,0,5,0,3,0,1,0]$, total count $= 12$ (matches brute force), `isPalindromeSlice(1, 5) = true`, `(0, 3) = false`, wall clamps at $i=9$ (init $3$) & $i=11$ (init $1$), boundary $i=R$ at $i=2, 12$. |
| **S5.1** | Ex 1 (Borders & Substrings) | **PASS** | Borders of `"abracadabra"`: `["a", "abra"]`; `"aaaa"` has $10$ substring occurrences and $4$ distinct substrings. |
| **S5.2** | Ex 2 (C++ negative modulo counterexample) | **PASS** | With C++ truncating `%`: `(50 - 300 + 97) % 97 = -56 < 0`, proving inner `% M` is required alongside `+ M`. |
| **S5.3** | Ex 3 (`"AABAAAB"`, `"XYZXYZXYZ"`, `"XYZXYZX"`) | **PASS** | $\pi(\text{"AABAAAB"}) = [0,1,0,1,2,2,3]$ (non-zero fallback at $i=5$); `"XYZXYZXYZ"` $\pi[8]=6, p=3$ (yes); `"XYZXYZX"` $\pi[6]=4, p=3, 7 \bmod 3 = 1$ (no). |
| **S5.4** | Ex 4 (`computeZ("abaababa")`) | **PASS** | $Z = [0,0,1,3,0,3,0,1]$, Z-box updates $[2,2], [3,5], [5,7]$, all 7 case labels exact. |
| **S5.5** | Ex 5 (Augmented Trie ops + ASCII offsets) | **PASS** | After ops: `count_word("car")=0`, `count_word("cat")=1`, `count_prefix("ca")=2`, `starts_with("car")=true`, `nodes_.size()=6`; `'A'-'a' = -32`, `'-'-'a' = -52`. |
| **S5.6** | Ex 6 (Manacher counts, mirror & $O(1)$ slice) | **PASS** | `"aaa"` $= 6$, `"ababa"` $= 9$; mirror of $7$ across $C=5$ is $3$, $\min(10-7, 3) = 3$; `"abba"` $P[4]=4 \ge 2$ (`true`), $P[3]=1 < 3$ (`false`). |
| **S5.7** | Ex 7 (Missing sentinel in `P + T`) | **PASS** | $Z(\text{"a" + "aa"}) = [0,2,1]$ ($Z[1] = 2 > |P| = 1$); $Z(\text{"aba" + "ba"})[2] = 3$. |
| **S5.8** | Ex 8 (BS + Double Hash `"mississippi"`) | **PASS** | `[1..7) = "ississ"` vs. `[4..10) = "issipp"`: upper-mid trace $[3, 5, 4] \to \text{LCP} = 4$, `'s' > 'p'` $\implies +1$. |
| **S5.9** | Ex 10 (KMP `j=0` & unclamped Z on `"ababa"`) | **PASS** | KMP true matches `[0, 2]` vs. `j=0` bug `[0]`; true $Z(\text{"ababa"}) = [0,0,3,0,1]$ vs. unclamped bug `[0,0,3,0,3]`. |
| **S5.10** | Ex 11 (Shortest palindrome append `"abcb"`) | **PASS** | $\pi(\text{"bcba\#abcb"})[8] = 3 \implies \text{"abcba"}$. |
| **S5.11** | Ex 12 (Rolling hash slide `"badc"`, $B=10, M=13$) | **PASS** | `"ba" = 8`, `"ad" = 1`, `"dc"` raw evict $1 - 10 = -9 \xrightarrow{+13} 4 \to 1 \to 4$ (matches $43 \bmod 13 = 4$). |
| **S5.12** | Ex 13 (Boundary inputs `"aaaaa"`, `"ababab"`) | **PASS** | `"aaaaa"`: $\pi=[0,1,2,3,4]$, $Z=[0,4,3,2,1]$, max radius $5$, count $15$; `"ababab"`: `isPalindromeSlice(P, 2, 4) = true` (`"aba"`), `(0, 3) = false` (`"abab"`). |
| **S5.13** | Ex 14 (Tight KMP `computePi` bound) | **PASS** | Exhaustive check over all $2^N$ binary strings for $N = 2 \dots 12$: exact max `while` steps $= N - 2$ and exact max comparisons $= 2N - 3$; witness `"aaab"` ($N = 4$) hits $2$ `while` steps and $5$ comparisons. |
