# C++ DSA & Low-Level Design (LLD) Systems Library

Modular **C++14** systems and Low-Level Design (LLD) building blocks with documented time complexities, automated unit tests, latency benchmarks, and GitHub Actions CI.

## Implemented Components

| Component | Header | Data Structures & Algorithms | Time Complexity |
| :--- | :--- | :--- | :--- |
| **LRU Cache** | `include/lru_cache.hpp` | Doubly Linked List + Hash Map (`std::list` + `std::unordered_map`) | $O(1)$ average `get` / `put` |
| **Prefix Autocomplete** | `include/trie_autocomplete.hpp` | Trie + Frequency Ranking | $O(L)$ insert, prefix lookup |
| **DAG Task Scheduler** | `include/dag_scheduler.hpp` | Kahn's Topological Sort + Priority Max-Heap + Cycle Detection | $O((V + E)\log V)$ |
| **Sliding Window Limiter** | `include/sliding_window_limiter.hpp` | Per-Client `std::deque` Timestamp Window | $O(1)$ amortized |

## Build, Run & Test

```bash
mkdir -p build
g++ -std=c++14 -O2 -Wall -Wextra -Iinclude tests/test_suite.cpp -o build/test_suite
./build/test_suite

g++ -std=c++14 -O2 -Wall -Wextra -Iinclude src/main.cpp -o build/demo_cli
./build/demo_cli
```
