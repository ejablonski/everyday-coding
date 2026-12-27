# Stage 3A C++23 Verification & Test Report — Module 15 (`m15`)

- **Artifact:** `.agents/scratch/m15/stage3/sec5_code.tex` (8 standalone `#include`-complete C++23 `lstlisting` blocks)
- **Toolchain:** `g++ (GCC) 16.2.1 20260810`
- **Standalone Syntax Gate:** `g++ -std=c++23 -fsyntax-only -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion`
- **Runtime Sanitizer Gate:** `g++ -std=c++23 -O1 -g -Wall -Wextra -Werror -Wpedantic -Wshadow -Wconversion -Wsign-conversion -fsanitize=address,undefined`
- **Hygiene Gate:** Pure 7-bit ASCII (`0` non-ASCII bytes), zero `using namespace std;`, zero `]` inside `lstlisting` optional bracket headers (100% compatible with `verify_learning_materials.py --cpp`), every code line $\le 81$ chars (ceiling: $85$).
- **Temporary Directory Cleanup:** `/tmp/m15_cpp_test/` deleted and verified absent.

## Per-Listing Verification Matrix

| # | Listing / Label | Lines | Max Width | Standalone Compile | Runtime Edge Cases & Fuzz Coverage | ASan / UBSan |
| :- | :--- | :-: | :-: | :-: | :--- | :-: |
| 5.1 | `EulerTour` (`lst:m15_euler_tour`) | 79 | 74 | PASS (0 warnings) | `N=0,1,2`, invalid `root` (`-1`, `n`), `weights.size()!=adj.size()`, disconnected forest, OOB queries, $N=20{,}000$ skewed chain; 200 random trees vs brute-force DFS | PASS |
| 5.2 | `Tree Diameter & Max Node-Weight Path Sum` (`lst:m15_diameter_and_path_sum`) | 154 | 78 | PASS (0 warnings) | `N=0,1,2`, mismatched `val.size()`, all-negative edges ($D=0$), all-negative node weights `[-5,-2,-8]` (`-2`), mixed `[-5,10,7]` (`12`), $N=20{,}000$ chain; 200 non-negative + 200 signed + 200 node-weight random trees vs brute force | PASS |
| 5.3 | `Rerooting Tree DP & Tree Centers` (`lst:m15_rerooting_and_centers`) | 92 | 74 | PASS (0 warnings) | `N=0,1,2`, disconnected input (`{}`), star, odd/even paths, $N=20{,}000$ chain; 200 random weighted/unweighted trees vs all-pairs BFS sums & eccentricities | PASS |
| 5.4 | `BinaryLifting` (`lst:m15_binary_lifting`) | 146 | 81 | PASS (0 warnings) | `N=0,1,2`, invalid `root` (`-1`, `n` leaving `n_=0`), disconnected forest, OOB `k`, `max_edge_on_path(u,u)==nullopt`, negative edges, $N=20{,}000$ chain; 150 random signed-weighted trees (all pairs & all `k`) vs parent walk | PASS |
| 5.5 | `TreeDiff` (`lst:m15_tree_diff`) | 117 | 78 | PASS (0 warnings) | `N=0,1,2`, invalid `root`, disconnected forest, negative deltas, $N=20{,}000$ chain; 200 random trees $\times$ 60 vertex/edge updates (12,000 updates) vs naive path walks | PASS |
| 5.6 | `Traversals & O(N) Pre+In Reconstruction` (`lst:m15_traversals_reconstruct`) | 133 | 81 | PASS (0 warnings) | Empty `{}`, length mismatch, duplicate keys in `in`, missing key, invalid split, move semantics (`OwnedBinTree`), $N=20{,}000$ left/right skewed chains; 200 random binary trees vs exact Post-Order & Level-Order | PASS |
| 5.7 | `BstTree & Operations` (`lst:m15_bst_operations`) | 110 | 79 | PASS (0 warnings) | Empty tree, `INT_MIN`/`INT_MAX` keys, duplicate insert ignored, deep subtree & `INT_MIN` duplicate violations, absent `bst_lca`, Cases 1/2/3a/3b Hibbard deletion, $N=20{,}000$ skewed chain (`~BstTree()` stack safety); 200 $\times$ 120-op lifecycles (24,000 ops) vs `std::set` & ancestor LCA | PASS |
| 5.8 | `Safe STL Ordered Set & Multiset Utilities` (`lst:m15_stl_ordered_utils`) | 44 | 73 | PASS (0 warnings) | Empty set/multiset, `INT_MIN`/`INT_MAX` bounds, single-copy `erase_one` on duplicates and absent keys; 200 random sets/multisets (45 probes + 20 erasures each) vs linear brute force | PASS |

## Brief Items Satisfied
- **`[B4]`** $O(N)$ expected-time iterative `build_from_pre_in` with hash map, validation, and flat non-recursive destruction (`OwnedBinTree`).
- **`[B5]`** `BinaryLifting` validates `n > 0` and `0 <= root < n` before setting `n_`, uses `depth_.assign(n_, -1)` (`depth_[root] = 0`), and guards invalid/unreachable queries with `std::optional`.
- **`[B6]`** Guarded `erase_one(std::multiset<int>&, int)` eliminating unguarded `ms.erase(ms.find(x))` UB.
- **`[B8]`** Explicit code comment in `BinaryLifting` bridging Section 3's `up[v][k]` to cache-friendly transposed `up_[k][v]`.
- **`[B9]`** Unified `expanded` flag in `iterative_postorder`.
- **`[M4]` / `[M5]` / `[M7]` / `[M8]`** Stack-safe iterative `EulerTour` (with `weights.size() == adj.size()` check and Module 16 wiring comment), iterative `diameter_tree_dp`, weighted Two-BFS with zero unused structured-binding variables, iterative `max_node_path_sum`, single-pass staged-move `bst_erase` + iterative `~BstTree()` + iterative `is_valid_bst` + iterative $O(h)$ `bst_lca`, and guarded STL predecessor/successor/multiset helpers.
- **`[E1]`–`[E4]`** Iterative two-pass `all_nodes_distance_sum`, leaf-peeling `tree_centers`, `BinaryLifting` `weighted_distance` + `max_edge_on_path`, and standalone `TreeDiff` (vertex & edge offline path updates).
