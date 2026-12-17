#include <chrono>
#include <iostream>
#include <string>
#include <vector>

#include "dag_scheduler.hpp"
#include "lru_cache.hpp"
#include "sliding_window_limiter.hpp"
#include "trie_autocomplete.hpp"

int main() {
    std::cout << "=== C++ DSA & Low-Level Design Systems Demo ===\n\n";

    // 1. LRU Cache Benchmark (50,000 ops)
    systems::LRUCache<int, int> cache(1024);
    auto t0 = std::chrono::steady_clock::now();
    for (int i = 0; i < 50000; ++i) {
        cache.put(i % 2048, i * 2);
        int val = 0;
        cache.get((i * 7) % 2048, val);
    }
    auto t1 = std::chrono::steady_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
    std::cout << "[LRUCache] 50k put+get ops in " << ms << " ms | Hits: "
              << cache.hits() << " | Misses: " << cache.misses() << "\n";

    // 2. Trie Autocomplete
    systems::TrieAutocomplete trie;
    trie.insert("salesforce", 95);
    trie.insert("sales_pipeline", 60);
    trie.insert("sandbox", 40);
    trie.insert("sqlite", 75);
    auto top = trie.suggest("sa", 3);
    std::cout << "[TrieAutocomplete] Top suggestions for 'sa': ";
    for (std::size_t i = 0; i < top.size(); ++i) {
        std::cout << top[i].term << "(" << top[i].frequency << ")"
                  << (i + 1 < top.size() ? ", " : "\n");
    }

    // 3. Priority DAG Task Scheduler
    systems::DAGTaskScheduler scheduler;
    scheduler.add_task("compile", 10);
    scheduler.add_task("unit_tests", 8);
    scheduler.add_task("lint", 9);
    scheduler.add_task("package", 5);
    scheduler.add_task("deploy", 1);
    scheduler.add_dependency("compile", "unit_tests");
    scheduler.add_dependency("unit_tests", "package");
    scheduler.add_dependency("lint", "package");
    scheduler.add_dependency("package", "deploy");
    std::vector<std::string> order = scheduler.build_execution_order();
    std::cout << "[DAGTaskScheduler] Build order: ";
    for (std::size_t i = 0; i < order.size(); ++i) {
        std::cout << order[i] << (i + 1 < order.size() ? " -> " : "\n");
    }

    // 4. Sliding Window Rate Limiter
    systems::SlidingWindowRateLimiter limiter(3, 10.0);
    std::cout << "[SlidingWindowLimiter] req@1s=" << limiter.allow("user1", 1.0)
              << " req@3s=" << limiter.allow("user1", 3.0)
              << " req@5s=" << limiter.allow("user1", 5.0)
              << " req@6s=" << limiter.allow("user1", 6.0)
              << " req@12s=" << limiter.allow("user1", 12.0) << "\n";

    return 0;
}
