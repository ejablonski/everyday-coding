# Cross-Module Context & Reachability Inventory for `00.problem_solving_guide.tex` (`m00a`)

> **Purpose:** Passed to Persona 4 (`practical-programmer`) in Stage 1 so it can verify that `00.problem_solving_guide.tex` fulfills every routing promise made across the compendium and keeps all 17 topic modules (`01.`–`17.`) plus `00B` reachable.

## 1. Existing Modules in `learning_materials/` (All 19 Monographs)
- `00.problem_solving_guide.tex` (`m00a`) — Problem-Solving Decision Guide (this file)
- `00.cpp_reference.tex` (`m00b`) — Modern C++23 Quick Reference & Idioms
- `01.combinatorics_permutations.tex` (`m01`) — Combinatorics and Permutations
- `02.modular_arithmetic.tex` (`m02`) — Modular Arithmetic
- `03.number_theory.tex` (`m03`) — Number Theory
- `04.sequences_and_series.tex` (`m04`) — Sequences and Series
- `05.recursion_and_backtracking.tex` (`m05`) — Recursion and Backtracking
- `06.dynamic_programming.tex` (`m06`) — Dynamic Programming
- `07.graph_algorithms.tex` (`m07`) — Graph Algorithms
- `08.binary_search.tex` (`m08`) — Binary Search
- `09.string_algorithms.tex` (`m09`) — String Algorithms
- `10.greedy_algorithms.tex` (`m10`) — Greedy Algorithms
- `11.monotonic_stacks_and_queues.tex` (`m11`) — Monotonic Stacks and Queues
- `12.bit_manipulation_and_bitmasks.tex` (`m12`) — Bit Manipulation and Bitmasks
- `13.two_pointers_and_sliding_window.tex` (`m13`) — Two Pointers and Sliding Window
- `14.heaps_and_priority_queues.tex` (`m14`) — Heaps and Priority Queues
- `15.trees_and_bsts.tex` (`m15`) — Trees and Binary Search Trees
- `16.fenwick_and_segment_trees.tex` (`m16`) — Fenwick and Segment Trees
- `17.computational_geometry.tex` (`m17`) — Computational Geometry

## 2. How Other Compendium Files Reference `\modlink{m00a}{...}`
- `learning_materials/00.cpp_reference.tex:1859`:
  > *"When you stare at a blank editor, `\modlink{m00a}{Module~00A}` helps you pick the algorithm; this playbook helps you pick the exact C++23 tools to implement it cleanly on the first pass without falling into silent UB or cache traps."*
- `learning_materials/08.binary_search.tex:319`:
  > *"Companion Chapters: For cold-start problem routing across all 17 topics, see `\modlink{m00a}{Module~00A}`. For modern C++23 ranges, concepts, and `std::midpoint` syntax used in Section 5, see `\modlink{m00b}{Module~00B}`."*
- `learning_materials/08.binary_search.tex:2111`:
  > *"When you face a cold problem statement with zero hints, how do you know within thirty seconds whether binary search is hiding underneath? Run your Binary Search Radar before reaching for heavier tools (for full 17-module routing across all problem families, turn to `\modlink{m00a}{Module~00A}`)."*
- `learning_materials/complete_study_guide.tex:383`:
  > *"Start at `\modlink{m00a}{Module~00A (Problem-Solving Decision Guide)}` to triage an unseen problem, keep `\modlink{m00b}{Module~00B (Modern C++23 Quick Reference)}` handy for language idioms, and turn directly to any of Modules 01--17 for deep intuition, diagrams, worked traces, and pen-and-paper drills."*
- `learning_materials/complete_study_guide.tex:582`:
  > `\includemodule{m00a}{00A. Problem-Solving Decision Guide}{Module 00A: Problem-Solving Decision Guide}{00.problem_solving_guide.tex}`
