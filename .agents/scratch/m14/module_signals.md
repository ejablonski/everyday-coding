# Module Signals Extract for `m14` (`14.heaps_and_priority_queues.tex`)

Extracted verbatim from `learning_materials/00.problem_solving_guide.tex` for Stage 1 Persona 4 (`practical-programmer`).

## 1. Input-Shape Router (`fig:input_router`, Row 7)
- **Raw Input Shape:** `7. Streams, Top-$K$ & Cycles` (*Live rankings, $K$ sorted lists, priority jobs, $f(f(x))$*)
- **Module Pill:** `\modlink{m14}{Mod.~14}` — `Heaps, Top-$K$, Med.`

## 2. Yes/No Decision Ladders (`fig:goal_opt_feas` & `fig:goal_count_query`)
- **Goal A (Find Min/Max), Question A4:** *Does a local choice always stay ahead (passes a swap/exchange check)?* -> `Dynamic min/max picks -> pair with Mod. 14 (Heap)`.
- **Goal D (Queries / Updates / Streams), Question D2:** *Live stream/updates needing only Top-$K$, min/max, or running median?* -> `Mod. 14 (Size-$K$ Heap, $K$-Way Merge Frontier, Two-Heap Median, Lazy Deletion Heap)`.

## 3. Input Size Sieve (`sec:size`)
- **$N \le 10^6$ ($O(N \log N)$ or $O(N)$):** Heaps listed among surviving tools (`Mod. 13--17`).

## 4. Symptom-First Problem Signal Index (Cluster 6: Graphs, Trees, Hierarchies, and Priority Streams)
| Problem Symptom / Phrasing | Plain-English Meaning | Tool to Use | Module |
| :--- | :--- | :--- | :--- |
| `"$K$ largest / frequent"`, `"$K$ closest points"` | Keep size-$K$ inverted heap evicting weakest finalist. | Size-$K$ Min-/Max-Heap | `Mod. 14` |
| `"merge $K$ sorted lists"`, `"$K$-th smallest in matrix"` | Track one active head per sorted stream in heap. | $K$-Way Merge Min-Heap | `Mod. 14` |
| `"running median of a data stream"` | Balance lower max-heap $L$ and upper min-heap $U$. | Two-Heap Running Median | `Mod. 14` |
| `"median of every window of size $K$"`, `"cancel jobs"` | Mark removals in `delayed[v]`, prune at `top()`. | Lazy Deletion Heap | `Mod. 14` |
| `"build heap in-place"`, `"in-place $O(N \log N)$ sort"` | Bottom-up `sift_down` from $\lfloor N/2 \rfloor - 1$ to $0$. | Floyd Heapify / `make_heap` | `Mod. 14` |

## 5. Module Registry (`sec:registry`)
- **`14. Heaps & Priority Queues`:** Array binary heap ($2i+1, 2i+2$), $O(N)$ Floyd heapify, Top-$K$, $K$-way merge, Two-Heap median, lazy deletion.

## 6. Master Summary and Complexity Reference
| Task / Technique | Time | Space | Use When |
| :--- | :--- | :--- | :--- |
| Floyd Heapify / Push / Pop (`14`) | $O(N)$ / $O(\log N)$ | $O(1)$ | In-place heap construction and dynamic extrema. |
| Top-$K$ / $K$-Way Merge (`14`) | $O(N \log K)$ | $O(K)$ | Streaming top-$K$ or merging $K$ sorted lists. |
| Two-Heap / Lazy Median (`14`) | $O(N \log N)$ | $O(N)$ | Running stream median or sliding window median. |

## 7. Glossary Entry (`00.problem_solving_guide.tex`)
- **Binary Heap / Floyd Heapify / Lazy Deletion:** Complete binary tree packed in a flat array ($2i+1, 2i+2$), $O(N)$ bottom-up build, Two-Heap median, and deferring arbitrary deletions until an item reaches `top()`.
