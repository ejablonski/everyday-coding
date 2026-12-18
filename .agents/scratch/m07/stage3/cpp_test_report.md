# Stage 3A C++23 Verification & Runtime Test Report — Module 07 (`m07`)

- **Output Listings File:** `.agents/scratch/m07/stage3/sec5_code.tex` (14 standalone `lstlisting` blocks)
- **Compiler:** `g++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`
- **Standalone Check Flags:** `g++ -std=c++23 -fsyntax-only -Wall -Wextra -Werror` (**14/14 PASS, 0 warnings**)
- **Runtime Test Flags:** `g++ -std=c++23 -O2 -Wall -Wextra -Werror -fsanitize=undefined,address` (**14/14 PASS, 0 warnings, 0 UBSan/ASan errors**)
- **Hygiene:** Explicit `#include` headers in every listing, zero `using namespace std`, `[[nodiscard]]` on value-returning APIs, safe `INF = std::numeric_limits<std::int64_t>::max() / 2`, zero unused headers, temporary test artifacts deleted.

## Portability Note for `prose-writer`

Because the verification toolchain is GCC 13.3.0 (`g++ -std=c++23`), two C++23 features not yet supported in GCC 13 (`this auto& self` deducing `this` and `std::ranges::iota`) were written in portable form:
- Listings 6 (`has_directed_cycle`) and 12 (`kruskal_mst`) use the zero-overhead generic self-passing lambda idiom `[&](auto& self, ...)` with an inline comment noting C++23 deducing `this` (`this auto& self`) on GCC 14+/Clang 18+/MSVC.
- Listings 11 (`DisjointSetUnion`) and 12 (`kruskal_mst`) use `std::iota(v.begin(), v.end(), 0)` from `<numeric>` (avoiding unused `<algorithm>` in Listing 11).

## Listing Verification Matrix

| # | Listing / Symbols | Standalone (`-Wall -Wextra -Werror`) | Runtime Edge Cases Tested (`UBSan + ASan`) | Status |
|---|---|---|---|---|
| 1 | `breadth_first_search` + `reconstruct_path` | 0 warnings | `V=0`, `V=-3`, invalid `source`/`target`, short `adj`, `V=1`, disconnected graph, unreachable target, $10^5$-node path graph + full path reconstruction | **PASS** |
| 2 | `multi_source_bfs` (`[B1]`) | 0 warnings | `V=0`, `V=-2`, short `adj`, empty sources (`all -1`), multiple sources, duplicate sources, out-of-range sources, disconnected components | **PASS** |
| 3 | `zero_one_bfs` (`[E1]`) | 0 warnings | `V=0`, `V=-1`, invalid `source`, `V=1`, weight-0 front-push overriding weight-1 back-push, unreachable `INF`, $10^5$-node alternating 0/1 path | **PASS** |
| 4 | `count_grid_islands` | 0 warnings | Empty grid, `{ {}}`, `1x1` water/land, 4x4 diagonal-separation case, non-mutating check, $1 \times 10^5$ snake island (iterative stack safety) | **PASS** |
| 5 | `label_connected_components` (`[M4]`, `[M12]`) | 0 warnings | `V=0`, `V=-5`, short `adj`, `V=1`, 3 disconnected components, deep $10^5$-node path graph (iterative `std::stack` stack safety) | **PASS** |
| 6 | `has_directed_cycle` (`[M3]`, `[M12]`) | 0 warnings | `V=0`, `V=-4`, `V=1` acyclic, `V=1` self-loop cycle, diamond DAG (Black cross-edge safe), disconnected component cycle, 5-node DAG with cross-edge | **PASS** |
| 7 | `kahn_topological_sort` + `dag_shortest_path` (`[M5]`, `[E2]`) | 0 warnings | `V=-1` (`nullopt`), `V=0` (`{}`), `V=1`, cyclic graph (`nullopt`), valid DAG order check, DAG shortest paths with negative weights + unreachable `INF`, $10^5$-node negative-weight DAG chain | **PASS** |
| 8 | `dijkstra` (`[B3]`, `[M6]`) | 0 warnings | `V=0`, `V=-1`, invalid `source`, `V=1`, re-relaxation + stale heap discard, 64-bit weights ($> 2^{31}$), unreachable `INF`, `parent` path reconstruction | **PASS** |
| 9 | `shortest_path_with_k_skips` (`[B2]`) | 0 warnings | `V=0`, `V=-1`, `max_skips=-1`, `source==target`, unreachable (`-1`), `K=0`, `K=1`, `K=2`, `K=3`, `K > path length` | **PASS** |
| 10 | `is_bipartite` | 0 warnings | `V=-1` (`nullopt`), `V=0` (`{}`), `V=1`, valid $C_4$ partition check, disconnected graph with $C_3$ odd cycle in 2nd component (`nullopt`) | **PASS** |
| 11 | `DisjointSetUnion` (`[M8]`, `[M12]`) | 0 warnings | `n=0`, `n=-5`, `unite` return value on duplicate edge, `connected`, `component_size`, `component_count`, $10^5$-node union chain | **PASS** |
| 12 | `kruskal_mst` (`[M8]`) | 0 warnings | `V=0` (`nullopt`), `V=-3` (`nullopt`), `V=1` (`0`), connected graph (`7`), disconnected graph (`nullopt`), negative edge weights (`-8`) | **PASS** |
| 13 | `bellman_ford` (`[B5]`, `[E4]`) | 0 warnings | `V=0`, `V=-2`, invalid `source`, `V=1`, reverse-order negative edge without cycle, unreachable negative cycle (ignored), $n=70$ reachable negative cycle with $-10^{18}$ weights (clamping + unclamped $V$-th sweep detection, 0 UBSan errors) | **PASS** |
| 14 | `floyd_warshall` (`[B5]`, `[B6]`) | 0 warnings | Empty matrix, `inf <= 0` (`false`), non-square matrix (`false`), custom caller `inf = 1e9` with negative edges, $n=70$ negative cycle (clamped `std::max(-inf, ...)` preventing exponential `INT64_MIN` underflow, returns `false`, 0 UBSan errors) | **PASS** |
