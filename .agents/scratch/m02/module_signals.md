# Module 02 (`m02`) Signals Extracted from `learning_materials/00.problem_solving_guide.tex`

## Routing & Flowchart Mentions
- **L292:** `Wildcard Mod Period` -> Mod. 02
- **L300:** `Mod Pow, Inv, CRT` -> Mod. 02
- **L422:** `Wildcards, clocks, or CRT -> Mod. 02 (Mod. Buckets)`
- **L486:** `Mod. 01 (Combinatorics) + Mod. 02 (Mod. Inverses if mod (10^9+7))`
- **L522:** Repeating periods and divisors (`Mod. 02` / `Mod. 03`) often flip `T -> F -> T` (non-monotonic; test divisors or iterate `k` directly instead of Binary Search).
- **L546:** `N <= 5,000` -> `O(N^2)` naive period checks (`Mod. 02`).
- **L557:** `N = 10^12` -> `O(log N)` Fast Exp (`Mod. 02`).

## Disambiguation & Triage Rows
- **L575:** Wildcards & colors: Period vs. Counting -> smallest valid period `k` (existence) -> `Mod. 02` (Mod. residue buckets `i % k`).
- **L576:** Exact KMP period vs. Modular buckets -> wildcards break KMP borders -> `Mod. 02` (Group indices `i % k`).
- **L577:** Binary Search on `k` vs. Testing periods/divisors -> non-monotonic `can_do(k)` -> `Mod. 02` / `Mod. 03` (Iterate `k` or test divisors of `N`).
- **L589, L608–609, L620:** Worked Triage Example — sequence with `?` wildcards and repeating period -> `Mod. 02` (Modular Residue-Class Buckets `i % k`, detect bucket conflicts; pair with `Mod. 03` if `k` must divide `N`).

## Symptom-First Signal Index Rows
- **L664:** `"repeating pattern"`, `"shortest period"`, `"wildcards ?"`, `"wrap-around buckets"` | Positions `i mod k` share one symbol; wildcards break KMP borders. | Residue-Class Buckets (`i % k`) | `Mod. 02`
- **L683:** `"answer modulo 10^9 + 7"` | Reduce every intermediate step to prevent overflow. | Modular `+, -, *` (`% MOD`) | `Mod. 02`
- **L684:** `"circular array"`, `"ring buffer"`, `"wrap-around index"` | Index wraps around after reaching `N`. | `((idx + step) % N + N) % N` | `Mod. 02`
- **L685:** `"compute a^b mod m"` (`b <= 10^18`) | Repeated squaring halves exponent each step. | Binary Exponentiation `O(log b)` | `Mod. 02`
- **L686:** `"divide inside modular arithmetic"` | Multiply by modular inverse `a^{-1} mod m`. | Fermat (`m` prime) / Ext. Euclid | `Mod. 02`
- **L687:** `"x ≡ r_i (mod m_i) for several i"` | Align independent periodic remainders / clocks. | Chinese Remainder Theorem | `Mod. 02`
- **L688:** `"cycles"`, `"repeated state transitions f(f(x))"` | Skip huge step counts via period length or find loop entry in `O(1)` RAM. | Cycle Period / Floyd Tortoise & Hare | `Mod. 02 / 13`
- **L721:** `"C(n, k) mod p for many queries"` | Precompute factorials and inverse factorials. | Fact + InvFact | `Mod. 01 / 02`

## Module Registry & Complexity Reference
- **L854:** `02. Modular Arithmetic` | Clock arithmetic, overflow safety, binary exponentiation, inverses, Ext. Euclid, CRT.
- **L888:** Precomputed factorials (`01/02`) | `O(N + log p)` / `O(1)` | `O(N)` | Many `C(n, k) mod p` queries (prime `p > N`).
- **L889:** Binary exponentiation (`02`) | `O(log b)` | `O(1)` | Large power `a^b mod m`.
- **L890:** Modular inverse / Ext. Euclid (`02`) | `O(log m)` | `O(1)` | Division modulo `m` (coprime).
- **L891:** Residue-class period check (`02`) | `O(N)` per `k` | `O(k)` | Wildcard / periodic bucket consistency mod `k`.
- **L951:** Glossary: **Residue-Class Periodicity (`i % k`)** — Grouping sequence indices by remainder modulo `k` so all tiles `i, i+k, i+2k, ...` fall in the same bucket — works cleanly even when `?` wildcards break KMP borders (`Mod. 02`).
- **L1059, L1063:** Triage Practice Drills P9 (Stars and Bars mod `10^9+7`) and P10 (Modular Residue-Class Buckets `i % k` over divisors of `N`).
