# Module 00B (`m00b`) Signals Extracted from `learning_materials/00.problem_solving_guide.tex` & Compendium Promises

## 1. Module Registry (`learning_materials/00.problem_solving_guide.tex`, L852)
- `\modlink{m00b}{00. C++ Reference}` | Modern C++17/20/23 containers, ranges, `<bit>`, `<concepts>`, views, memory layout, and UB traps.

## 2. Other `00.problem_solving_guide.tex` Mentions & Related C++ Notes
- **L241 (Amortized Analysis note):** `std::vector::push_back` as canonical example of $O(1)$ amortized growth.
- **L693, L812, L931:** Routes directly to `std::gcd`/`std::lcm`, `std::set`, and STL idioms alongside algorithmic modules.

## 3. Compendium Cross-References Relying on `\modlink{m00b}{Module~00B}`
- **`complete_study_guide.tex` (L383, L440, L583):** Track 0 Always-Open Reference (`00B. Modern C++23 Quick Reference`) for modern C++23 language idioms used across Modules 01--17.
- **`08.binary_search.tex` (L319, L388, L1509):** Relies on `00B` for `std::ranges`, `<concepts>`, and `std::midpoint` (including overflow safety and rounding toward first argument).
- **`11.monotonic_stacks_and_queues.tex` (L315, L1812):** Relies on `00B` for `std::vector` vs. `std::deque` / `std::stack` backing and memory locality, plus zero-copy `std::span` and `std::string_view`.
- **`12.bit_manipulation_and_bitmasks.tex` (L1719):** Relies on `00B` for `std::bitset<M>` container details.
- **`16.fenwick_and_segment_trees.tex` (L1714):** Relies on `00B` for `std::span`, `std::optional`, `std::ranges`, and C++20/23 `<concepts>`.
- **`17.computational_geometry.tex` (L334, L500):** Relies on `00B` for strict weak ordering rules (irreflexive, asymmetric, transitive) in `std::sort` and custom comparators.
