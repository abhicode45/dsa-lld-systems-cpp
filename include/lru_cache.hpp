#ifndef LRU_CACHE_HPP
#define LRU_CACHE_HPP

#include <cstddef>
#include <list>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace systems {

template <typename K, typename V>
class LRUCache {
public:
    explicit LRUCache(std::size_t capacity)
        : capacity_(capacity), hits_(0), misses_(0) {
        if (capacity == 0) {
            throw std::invalid_argument("LRUCache capacity must be > 0");
        }
    }

    // O(1) average lookup
    bool get(const K& key, V& value_out) {
        auto it = index_.find(key);
        if (it == index_.end()) {
            ++misses_;
            return false;
        }
        items_.splice(items_.begin(), items_, it->second);
        value_out = it->second->second;
        ++hits_;
        return true;
    }

    // O(1) average insert/update with LRU eviction
    void put(const K& key, const V& value) {
        auto it = index_.find(key);
        if (it != index_.end()) {
            it->second->second = value;
            items_.splice(items_.begin(), items_, it->second);
            return;
        }
        if (items_.size() == capacity_) {
            const K& lru_key = items_.back().first;
            index_.erase(lru_key);
            items_.pop_back();
        }
        items_.emplace_front(key, value);
        index_[key] = items_.begin();
    }

    std::size_t size() const { return items_.size(); }
    std::size_t capacity() const { return capacity_; }
    std::size_t hits() const { return hits_; }
    std::size_t misses() const { return misses_; }

private:
    std::size_t capacity_;
    std::size_t hits_;
    std::size_t misses_;
    std::list<std::pair<K, V> > items_;
    std::unordered_map<K, typename std::list<std::pair<K, V> >::iterator> index_;
};

}  // namespace systems

#endif
