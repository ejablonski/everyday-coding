# Stage 3B Prose & Teaching Writer Handoff — `m12` (`learning_materials/12.bit_manipulation_and_bitmasks.tex`)

- **Target Updated:** `learning_materials/12.bit_manipulation_and_bitmasks.tex`
- **Automated Verification (`--strict-dir --cpp`):** `[PASS] learning_materials/12.bit_manipulation_and_bitmasks.tex (cpp_checked=5): 0 error(s), 0 warning(s)`
- **Parity Checks:**
  - `5/5` C++23 listings embedded **verbatim** from `.agents/scratch/m12/stage3/sec5_code.tex`
  - `6/6` TikZ figures embedded **verbatim** from `.agents/scratch/m12/stage3/diagrams.tex` + `2` preserved figures (`fig:m12_bit_anatomy`, `fig:m12_twos_complement_lsb`) = `8` total figures, all referenced via `\ref{...}`
  - `57` labels (`m12_` prefix on all non-`sol:` labels; all figure/table labels referenced)
  - `14/14` exercises (`8` inline + `6` Practice Sheet) spanning all 6 modes (`Trace`, `Debug`, `Twist`, `Edge Cases`, `Triage`, `Derive`) with `14` matched solutions + 1-line `\trapnote{...}`
  - `19` Title Case `makeindex`-safe `\idxterm{...}` entries; `\modlink` targets: `m00b, m01, m02, m04, m05, m06, m09, m16`
  - `0` interactivity words, `0` platform names, `8` Version History rows (`7` preserved verbatim + `1` new `2026-12-26` row)

---

## 1. Clean-Slate Rewritten Sections (Rule 5)

Preserved the canonical visual/LaTeX shell (synced verbatim to `.agents/skills/learning-materials/references/canonical_preamble.tex`), `fig:m12_bit_anatomy`, `fig:m12_twos_complement_lsb`, and all 7 historical Version History rows. Rewrote from a blank whiteboard:
- **Front Matter:** `overviewbox` (64-switch parallel hardware curiosity hook) and `prereqbox` (4-bit visual index ruler, set notation decoder, `\modlink{m01}`/`\modlink{m02}` hooks, precedence & unsigned wraparound warnings).
- **Section 1 (`1.1`–`1.2`):** Balance-scale puzzle, Dominance Law ($\sum_{i=0}^{k-1} 2^i = 2^k - 1$), mental anchors ($2^{10}/2^{20}/2^{30}$), and 4-bit binary car odometer model for Two's Complement.
- **Section 2 (`2.1`–`2.8`):** Operators/mental models & logical vs. arithmetic shifts; blank-page $x \mathbin{\&} (-x)$ whiteboard discovery + unsigned negation bridge; Kernighan + $x=0$ trap + set-bit iteration + Range Bitwise AND; `<bit>` hardware toolkit (`BitUnsigned`, `bit_width` cast, `bit_ceil` UB bound); XOR invariants + Two-Unique Partitioning + Period-4 XOR + Prefix XOR + Subarray XOR $= K$; Arithmetic-Bitwise Bridge + Column Ledger (Mod-$K$ with `std::bit_cast`, Pairwise Bitwise Sums, Bit-Migration reachability & optimality proofs + $A, B \ge 0$ guard); Bitwise Log-Trick; Linear XOR Basis over $\mathbb{F}_2$.
- **Section 3 (`3.1`–`3.6`):** Bitmask subset ops + `full_mask ^ mask` trap + 26-bit character/parity masks; $O(3^N)$ submask enumeration (masked countdown + no-skip proof) + Submask Partition DP (`sub > 0` guard); Gosper's Hack (binary `next_permutation` intuition, colexicographical order, $N=64$ guards) + Binary Gray Code (1-bit LSB proof + telescoping inverse); Bitmask DP (ascending topological order, 1D `popcount` Assignment DP, 2D TSP with 4-city state-collapse trace); $O(N \cdot 2^N)$ SOS DP (outer-`bit` loop guard); `std::bitset<N>` word-level parallelism.
- **Section 4 (`Ex 4.1`–`4.7`):** Replaced legacy filler/duplicates with 7 zero-duplication cold-problem worked examples narrated with solver inner monologue.
- **Section 5 (`5.1`–`5.5`):** Warm explanatory bridge prose preceding each of the 5 verbatim `sec5_code.tex` listings.
- **Sections 6, 7, 8 & Practice Sheet / Solutions:** Cold-start triage sieve + 16-row pattern matrix, 19-row `xltabular` complexity reference (`\endhead`, no outer `center`), 26-term + 9-symbol Glossary, rebalanced 14 drills across all 6 modes with disguised cold-start Triage scenarios.

---

## 2. Revision Brief Ledger Mapping (`[B1]`–`[B6]`, `[M1]`–`[M17]`, `[E1]`–`[E6]`)

| ID | Status | Implementation Summary |
| :--- | :---: | :--- |
| `[B1]` | DONE | `ex1` strictly 8-bit two's complement + modular addition; LSB drill moved to `ex2` after Sec. 2.2; Two-Unique taught in Sec. 2.5, Column Ledger mod-$K$ in Sec. 2.6, 1D `popcount` Assignment DP in Sec. 3.4 before any drill tests them. |
| `[B2]` | DONE | `TravellingSalesperson::solve` upgraded via verbatim Listing 5.5 (`int64_t`, `INF = max()/4`, 1D flattened `dp[mask*n+u]`, `mask += 2`, `n <= 18`, `std::optional`); `ex11(2)` updated to `INF = INT_MAX` so `dp[mask][u] + cost[u][v]` genuinely triggers signed overflow UB. |
| `[B3]` | DONE | Explicit $A, B \in \mathbb{Z}_{\ge 0}$ precondition in Sec. 2.6, `watchoutbox`, Ex. 4.3, `ex14`, and `sol:ex14` `\trapnote` (with negative counterexample $A = -3, B = 2 \implies 0^2 + (-1)^2 = 1 < 13$). |
| `[B4]` | DONE | Fixed `sol:ex1` `\trapnote`: `~13 = 11110010_2` is exact one's complement of $-13$, evaluating to $-14$ when interpreted in two's complement. |
| `[B5]` | DONE | Listing 5.2 `PrefixXorQueryEngine<BitUnsigned T = uint64_t>` uses wrap-free `right >= prefix_.size() - 1U` and returns `std::optional<T>`; Sec. 2.5 `formulabox` states $0 \le L \le R < N$; tested in `ex12(2)`. |
| `[B6]` | DONE | Listing 5.1/5.2/5.4 use strict `BitUnsigned` concept (excluding `bool`/`charN_t`), guard `k >= bit_digits<T>()`, and apply explicit `static_cast<T>`; explained in Sec. 2.1, 2.4, and 5.1. |
| `[M1]` | DONE | Verbatim `canonical_preamble.tex` sync (`headheight=22pt`, `hyperref` last, `\providecommand{\modlink}[2]{#2}`, `\whybeat`, `11\baselineskip`, `\arraystretch=1.32`); all non-`sol:` labels `m12_`-prefixed; all figures/tables `\ref`'d; 8 `\modlink` targets; 19 `\idxterm` entries. |
| `[M2]` | DONE | Rewrote `overviewbox` with $O(1)$ 64-switch hardware curiosity hook; added 4-bit visual index ruler table to `prereqbox`. |
| `[M3]` | DONE | Sec. 1.1 balance-scale puzzle, Dominance Law, $2^{10}/2^{20}/2^{30}$ anchors; Sec. 1.2 4-bit odometer model, $+5+(-3)=+2$, $(-2)+(-3)=-5$, $-8 \equiv +8 \pmod{16}$, exact signed domain vs. universal modular congruence, glossed parity/one's complement/$\equiv$. |
| `[M4]` | DONE | Sec. 2.1 physical mental models (AND/OR/XOR/NOT), 4-bit traces on $x = 10$, bit-range masks `((1ULL << len) - 1) << pos`, unsigned `<<` mod $2^W$, logical vs. arithmetic right shift (`-5 >> 1 == -3` vs. `-5 / 2 == -2`), precedence + narrow promotion `watchoutbox`. |
| `[M5]` | DONE | Sec. 2.2 blank-page $x \mathbin{\&} (-x)$ discovery, unsigned modulo-$2^W$ negation bridge (`~val + T{1}`), `\modlink{m16}{Module~16}` Fenwick Tree link, "$O(1)$ bitwise operations" phrasing. |
| `[M6]` | DONE | Sec. 2.3 unsigned precondition, $0 \le K \le \lfloor \log_2 x \rfloor + 1 \le W$ bound, prominent $x = 0$ power-of-two `watchoutbox`, sparse set-bit iteration idiom (`countr_zero` + `m &= m - 1`), and Range Bitwise AND. |
| `[M7]` | DONE | Sec. 2.4 `POPCNT`/`TZCNT`/`LZCNT` hardware narrative, width-dependent vs. width-independent table (`tab:m12_cpp_bit_header`), `static_cast<int>(std::bit_width(x)) - 1` + $x=0$ underflow warning, `bit_ceil` $x \le 2^{W-1}$ UB bound, `BitUnsigned` explanation. |
| `[M8]` | DONE | Sec. 2.5 light-switch/cipher hook, Two-Unique Partitioning ($a \ne b$ + twin-glue proof), Period-4 XOR, concrete Prefix XOR $P = [0, 4, 3, 1, 8, 13, 12]$ (`\modlink{m04}`, `\modlink{m16}`), Subarray XOR $= K$. |
| `[M9]` | DONE | Sec. 2.6 Column Ledger mod-$K$ with unsigned bit-31 `std::bit_cast` safety, all 4 pairs in $\{0,1\}^2$, plain-English convex definition, 3-line reachability sweep + exchange optimality proof, `fig:m12_column_ledger`. |
| `[M10]` | DONE | Sec. 3.1 concrete 4-topping example, `uint64_t` ($N \le 64$) vs. $2^N$ DP ($N \le 20$) distinction, 4-bit set-ops trace ($0101_2, 0110_2$), $2^N$ loop, `full_mask ^ mask` vs. `~mask` `watchoutbox`, glossed Cardinality, 26-bit character/parity masks. |
| `[M11]` | DONE | Sec. 3.2 cargo-truck hook, glued-shut masked countdown model, 2-sentence immediate-predecessor no-skip proof, main-prose loop + `if (sub == 0) break;`, `\modlink{m01}` Binomial link, and full $O(3^N)$ Submask Partition DP (`sub > 0` self-loop warning). |
| `[M12]` | DONE | Split into Sec. 3.3 (Gosper's Hack binary `next_permutation` intuition, `countr_zero`, $1 \le K < N \le 64$, `r == 0` wrap, ascending numerical/colexicographical order, `ex7` + Binary Gray Code) and Sec. 3.4 (Bitmask DP: `\modlink{m06}`, ascending topological order, 1D Assignment $N \le 20$, 2D TSP $N \le 18$ with 4-city trace synced to `fig:m12_tsp_bitmask_dp`). |
| `[M13]` | DONE | Scrapped Ex 4.1/4.3/4.4; authored 7 zero-duplication cold-problem worked examples (Two-Unique negatives, 26-Bit Parity Palindrome, Column Ledger with explicit 3-swap path `[2,6,5,8] -> [2,4,7,8] -> [2,4,0,15] -> [0,6,0,15]`, Linear XOR Basis, 1D Assignment DP, 4-City TSP DP, $O(3^N)$ Bin Packing DP). |
| `[M14]` | DONE | Embedded all 5 standalone `sec5_code.tex` listings verbatim with explanatory guard-by-guard bridge prose. |
| `[M15]` | DONE | Sec. 6 explains Meet-in-the-Middle (`\modlink{m05}`), splits Static Prefix XOR / Subarray XOR $= K$ / Dynamic Fenwick XOR (`\modlink{m16}`), 1D Assignment ($N \le 20$) / 2D TSP ($N \le 18$), Linear XOR Basis / Bitwise Trie (`\modlink{m09}`); Sec. 7 uses 19-row `xltabular` with `\endhead` and no outer `center`. |
| `[M16]` | DONE | Embedded upgraded `fig:m12_kernighan_strip`, `fig:m12_prefix_xor`, `fig:m12_submask_lattice`; wove narrative bridges between all boxes; rebalanced 8 inline + 6 Practice Sheet drills across all 6 modes with disguised Triage (`ex9`), precedence/`sub == 0`/bit-31/`INF = INT_MAX` bugs, removed "without loss of generality" in `ex14`. |
| `[M17]` | DONE | Sec. 8 Glossary now defines all 26 Core Concepts and 9 Mathematical Symbol groups listed in `[M17]`. |
| `[E1]`–`[E6]` | DONE | All 6 expansion items fully integrated: Dominance Law + Arithmetic-Bitwise Bridge & midpoint (`[E1]`), Range AND + Period-4 XOR + Log-Trick (`[E2]`), Subarray XOR $= K$ + 26-bit masks (`[E3]`), Pairwise Bitwise Sums + Linear XOR Basis (`[E4]`), Binary Gray Code + SOS DP + `std::bitset<N>` (`[E5]`), and all 6 verified Stage-3A TikZ figures (`[E6]`). |

---

## 3. Numerical Calculations, Worked Examples & Exercise Answers for Stage-4 Python Audit

Every numerical claim added or modified in `12.bit_manipulation_and_bitmasks.tex` (already verified via Python during Stage 3B):
1. **Sec. 1.1:** $101011_2 = 43_{10}$; Dominance Law sums $k = 1 \dots 4$ ($1, 3, 7, 15 = 2^k - 1$); $2^{24} = 2^4 \cdot 2^{20} \approx 16 \times 10^6$.
2. **Sec. 1.2 (4-bit two's complement):** $1111_2 = -1$; $+5 + (-3) = 0101_2 + 1101_2 \equiv 0010_2 = +2 \pmod{16}$; $(-2) + (-3) = 1110_2 + 1101_2 \equiv 1011_2 = -5 \pmod{16}$; $+3 \to -3$ ($1101_2$), $+6 \to -6$ ($1010_2$); $-8 = 1000_2 \xrightarrow{\sim + 1} 1000_2$ ($-8 \equiv +8 \pmod{16}$).
3. **Sec. 2.1:** On $x = 10 = 1010_2$: `test(1)=true`, `set(2)=14`, `clear(3)=2`, `toggle(0)=11`; range mask `len=3, pos=2 -> 0011100_2 = 28`; arithmetic shift `(-5) >> 1 = -3` (`11111011_2 >> 1 = 11111101_2`) vs. `-5 / 2 = -2`.
4. **Sec. 2.2:** $x = 44\,(00101100_2) \to \sim x = 11010011_2 \to -x = 11010100_2 \to x \mathbin{\&} (-x) = 4 = 2^2$.
5. **Sec. 2.3:** Kernighan $12 \to 8 \to 0$; Range Bitwise AND $[26, 30]$: $30 \to 28 \to 24$.
6. **Sec. 2.5:** Single unique $[4,1,2,1,2] \to 4$; Two-Unique $[7,3,7,5] \to X = 6, \text{diff} = 2 \to \{5, 3\}$; Period-4 $f(0 \dots 7) = [0, 1, 3, 0, 4, 1, 7, 0]$; Prefix XOR $A = [4, 7, 2, 9, 5, 1] \to P = [0, 4, 3, 1, 8, 13, 12]$, $P[2] \oplus P[5] = 3 \oplus 13 = 14$.
7. **Sec. 2.6:** Overflow-free midpoint $A = 13, B = 6$: $(13 \mathbin{\&} 6) + ((13 \oplus 6) \gg 1) = 4 + 5 = 9 = \lfloor 19 / 2 \rfloor$; Pairwise XOR on $[1, 3, 5] = 12$; Sum-of-squares counterexample on negatives $A = -3, B = 2 \implies A' = 0, B' = -1$, $0^2 + (-1)^2 = 1 < 13$.
8. **Sec. 2.7:** Log-Trick OR subarray count on $A = [1, 2, 4, 2]$, $T = 6$: steps `[(1,1)]`, `[(2,1),(3,1)]`, `[(4,1),(6,1),(7,1)]`, `[(2,1),(6,2),(7,1)]`, total $= 3$.
9. **Sec. 2.8:** Linear XOR Basis on $[5, 7, 2]$: `basis[2] = 5, basis[1] = 2`, `rank = 2`, `max_xor = 7`.
10. **Sec. 3.1–3.6:** Set ops on $S_1 = 5\,(0101_2), S_2 = 6\,(0110_2)$: union $7$, intersection $4$, diff $1$, symdiff $3$, complement $10$; $N = 3$ Binomial submask sum $1 + 6 + 12 + 8 = 27 = 3^3$; Gosper $N = 6, K = 3$: $22 \to c = 2, r = 24, \text{diff} = 14, \text{tail} = 1 \to 25$; Gray $N = 3$: $[0, 1, 3, 2, 6, 7, 5, 4]$, decode $6 \to 6 \oplus 3 \oplus 1 = 4$; Assignment $N = 2$ `[[5,2],[3,8]]` $\to 5$; 4-City TSP `c(0,1)=4, c(0,2)=2, c(0,3)=4, c(1,2)=5, c(1,3)=3, c(2,3)=8`: Path A $= 17$, Path B $= 10$, closed tour $= 14$; SOS DP $f = [1, 2, 3, 4] \to [1, 3, 3, 7] \to [1, 3, 4, 10]$; `std::bitset` subset sums on `[2, 3, 5]` $= \{0, 2, 3, 5, 7, 8, 10\}$.
11. **Section 4 Worked Examples:**
    - **Ex. 4.1:** `[5, -2, 5, 3, -2, -6]` $\to X = 11111001_2$, $\text{diff} = 1$, uniques $\{3, -6\}$.
    - **Ex. 4.2:** `"xabacb"` $\to$ longest palindrome-rearrangeable substring `"abacb"`, length $5$.
    - **Ex. 4.3:** `[2, 6, 5, 8] -> [2, 4, 7, 8] -> [2, 4, 0, 15] -> [0, 6, 0, 15]`; column counts $[1, 2, 2, 1] \to v_1 = 15, v_2 = 6$, $15^2 + 6^2 = 261$.
    - **Ex. 4.4:** `[12, 10, 6, 15]` $\to$ `basis[3]=12, basis[2]=6, basis[1]=3`, `rank=3`, `max_xor=15`, `can_form(9)=true`, `can_form(4)=false`, $2^3 = 8$ distinct XORs.
    - **Ex. 4.5:** `cost = [[9,2,7],[6,4,3],[5,8,1]]` $\to$ `dp = {000:0, 001:9, 010:2, 100:7, 011:8, 101:12, 110:5, 111:9}`, min $= 9$.
    - **Ex. 4.6:** 4-City TSP full table: `dp[1111][1]=13` (+4=17), `dp[1111][2]=12` (+2=14), `dp[1111][3]=10` (+4=14), optimal $= 14$.
    - **Ex. 4.7:** Bin packing $w = [2, 4, 3, 5], C = 7$: greedy first-fit $= 3$ bins; Submask DP $= 2$ bins (`{2, 5}`, `{4, 3}`).
12. **Exercises `ex1`–`ex14`:**
    - `ex1`: $-13 = 11110011_2$; $+13+(-13) \equiv 0$, $+20+(-13) \equiv +7 \pmod{256}$.
    - `ex2`: $12 \mathbin{\&} (-12) = 4$; $40 \mathbin{\&} (-40) = 8$.
    - `ex3`: `uint8_t` `<bit>` outputs on $0, 1, 12$; smallest `bit_ceil` UB input $= 129$.
    - `ex4`: $5 \oplus \dots \oplus 10 = f(10) \oplus f(4) = 11 \oplus 4 = 15$; buggy swap on `[3, 3], target = 0` returns $3$ instead of $1$.
    - `ex5`: Triage (`Column Ledger Pairwise XOR`, `Bitwise Log-Trick`, `Linear XOR Basis`).
    - `ex6`: $N = 2$ total pairs $= 9 = 3^2$; `sub == 0` self-loop `mask ^ 0 == mask`.
    - `ex7`: Gosper $7 \to 11 \to 13$; Gray $G(3) = 2\,(010_2), G(4) = 6\,(110_2)$, $G(3) \oplus G(4) = 4 = 2^2$.
    - `ex8`: Three C++ bit bugs (`1 << 35`, `x & 1 == 0`, `INT32_MIN` negation).
    - `ex9`: Triage (1D `popcount` Assignment DP $O(N \cdot 2^N)$; 26-Bit Parity Bitmask $O(26 \cdot N)$; Column Ledger mod 3 $O(32 \cdot N)$).
    - `ex10`: `[5, -3, 5, 5]` in 4-bit two's complement $\to$ col sums $(1, 4, 0, 4) \bmod 3 = (1, 1, 0, 1) \to -3$.
    - `ex11`: Debug (`uint32_t sub >= 0` infinite loop; `INF = INT_MAX` signed overflow UB; signed `1 << 31`).
    - `ex12`: Edge cases (`false`, `5`; `optional{7U}` vs. `nullopt`; `1` call with `0ULL`; `optional{0}`; `nullopt`).
    - `ex13`: $A = [3, 1, 4, 6, 2] \to P = [0, 3, 2, 6, 0, 2]$, `range_xor(1,3) = 3`, `range_xor(2,4) = 0`; `[4, 2, 4, 6, 2, 3] \to \{6, 3\}$.
    - `ex14`: $A = 6, B = 5 \to A' = 4, B' = 7$, $4^2 + 7^2 = 65 > 61$, gain $= 2(A - A')(B - A') \ge 0$ for $A, B \ge 0$; negative counterexample $A = -3, B = 2$.

---

## 4. Items to Append to Pending `00.problem_solving_guide` Sync Queue (Phase E5.2)

*(Note: `learning_materials/00.problem_solving_guide.tex` was NOT edited in this stage.)*

- **`m12` — Signal Index additions:**
  - *Subarray XOR equals $K$* $\to$ Prefix XOR + Frequency Hash Map ($P[L] = P[R+1] \oplus K$, `freq[0] = 1`), $O(N)$ expected $\to$ `\modlink{m12}{Module~12}`.
  - *Subarray bitwise OR / AND equals (or closest to) $T$* $\to$ Bitwise Log-Trick ($\le B + 1$ distinct suffix OR/AND values per endpoint), $O(B \cdot N)$ $\to$ `\modlink{m12}{Module~12}`.
  - *Maximum XOR of any subset / subset XOR reachability / count distinct subset XORs* $\to$ Linear XOR Basis over $\mathbb{F}_2$ (one pivot per MSB; $2^{\text{rank}}$ span), $O(B \cdot N)$ $\to$ `\modlink{m12}{Module~12}` (distinct from Bitwise Trie max-XOR of a *pair* in `\modlink{m09}{Module~09}`).
  - *Disjoint lowercase strings / longest palindrome-rearrangeable substring* $\to$ 26-Bit Character Presence or Parity Bitmask (`maskA & maskB == 0` / exact + 26 single-bit flips), $O(1)$ / $O(26 \cdot N)$ $\to$ `\modlink{m12}{Module~12}`.
  - *Range Bitwise AND $[L, R]$ / Consecutive XOR $0 \oplus \dots \oplus N$* $\to$ Common binary prefix (`bit_width(L ^ R)`) / Period-4 closed form, $O(1)$ $\to$ `\modlink{m12}{Module~12}`.
  - *Sum of pairwise XOR / AND / OR over all $i < j$ / single element among $K$ copies (including negatives)* $\to$ Column Ledger ($O(B \cdot N)$, unsigned `std::bit_cast` for bit 31) $\to$ `\modlink{m12}{Module~12}`.
  - *1-bit adjacent ordering of $2^N$ states* $\to$ Binary Gray Code $G(i) = i \oplus (i \gg 1)$, $O(1)$ $\to$ `\modlink{m12}{Module~12}`.
  - *Worker-to-task assignment ($N \le 20$) vs. Hamiltonian tour TSP ($N \le 18$) vs. Subset Partition ($N \le 15$) vs. All-Submask Sums ($N \le 20$)* $\to$ 1D `popcount` Assignment DP ($O(N \cdot 2^N)$) / 2D TSP DP ($O(N^2 \cdot 2^N)$) / Submask Partition DP ($O(3^N)$) / SOS DP ($O(N \cdot 2^N)$) $\to$ `\modlink{m12}{Module~12}`.
  - *0/1 Subset Sum up to $S \le 10^5$ or dense graph common neighbors / triangles* $\to$ `std::bitset<M>` word-level parallelism ($O(N \cdot M / 64)$) $\to$ `\modlink{m12}{Module~12}`.
- **`m12` — Constraint Sieve update:** Sync exact Bitmask DP caps in `00.problem_solving_guide.tex`: Submask Partition DP $N \le 15$ ($O(3^N)$), 2D TSP Bitmask DP $N \le 18$ ($O(N^2 \cdot 2^N)$), 1D `popcount` Assignment DP & SOS DP $N \le 20$ ($O(N \cdot 2^N)$), Meet-in-the-Middle $N \le 40$ (`\modlink{m05}{Module~05}`).
