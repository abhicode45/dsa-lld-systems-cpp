#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "dag_scheduler.hpp"
#include "lru_cache.hpp"
#include "sliding_window_limiter.hpp"
#include "trie_autocomplete.hpp"

static void test_lru_cache() {
    systems::LRUCache<int, std::string> cache(2);
    cache.put(1, "alpha");
    cache.put(2, "beta");

    std::string out;
    assert(cache.get(1, out) && out == "alpha");  // 1 becomes MRU, 2 is LRU
    cache.put(3, "gamma");                        // evicts 2
    assert(!cache.get(2, out));
    assert(cache.get(3, out) && out == "gamma");

    cache.put(1, "alpha_updated");
    assert(cache.get(1, out) && out == "alpha_updated");
    assert(cache.size() == 2);
}

static void test_trie_autocomplete() {
    systems::TrieAutocomplete trie;
    trie.insert("service", 20);
    trie.insert("server", 50);
    trie.insert("serverless", 35);
    trie.insert("search", 50);

    auto res = trie.suggest("ser", 2);
    assert(res.size() == 2);
    assert(res[0].term == "server");
    assert(res[1].term == "serverless");
    assert(trie.suggest("xyz", 3).empty());
}

static void test_dag_scheduler() {
    systems::DAGTaskScheduler sched;
    sched.add_task("A", 5);
    sched.add_task("B", 10);
    sched.add_task("C", 1);
    sched.add_dependency("A", "C");
    sched.add_dependency("B", "C");

    std::vector<std::string> order = sched.build_execution_order();
    assert(order.size() == 3);
    assert(order[0] == "B");  // higher priority
    assert(order[1] == "A");
    assert(order[2] == "C");

    // Cycle detection test
    sched.add_dependency("C", "A");
    bool threw = false;
    try {
        sched.build_execution_order();
    } catch (const std::runtime_error&) {
        threw = true;
    }
    assert(threw);
}

static void test_sliding_window_limiter() {
    systems::SlidingWindowRateLimiter limiter(2, 5.0);
    assert(limiter.allow("c1", 0.0));
    assert(limiter.allow("c1", 2.0));
    assert(!limiter.allow("c1", 4.0));
    assert(limiter.allow("c1", 5.5));  // timestamp 0.0 expired
    assert(limiter.allow("c2", 4.0));  // independent client
}

int main() {
    test_lru_cache();
    test_trie_autocomplete();
    test_dag_scheduler();
    test_sliding_window_limiter();
    std::cout << "All C++ DSA & LLD unit tests PASSED (4/4 suites).\n";
    return 0;
}
