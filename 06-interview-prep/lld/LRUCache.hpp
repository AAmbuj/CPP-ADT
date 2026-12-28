#ifndef CPP_ADT_LLD_LRU_CACHE_HPP
#define CPP_ADT_LLD_LRU_CACHE_HPP

#include <list>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace cppadt::lld {

// LRU Cache: O(1) get and put.
// A doubly linked list (std::list) tracks recency order (MRU at front).
// An unordered_map stores iterators into the list for O(1) lookup.
// std::list::splice moves a node to the front without invalidating iterators.
class LRUCache {
 public:
  explicit LRUCache(int capacity) : cap_(capacity) {
    if (capacity <= 0) throw std::invalid_argument("capacity must be > 0");
  }

  // Returns the value for key, or -1 if absent. Marks the entry as recently used.
  int get(int key) {
    auto it = map_.find(key);
    if (it == map_.end()) return -1;
    list_.splice(list_.begin(), list_, it->second);  // move to MRU position
    return it->second->second;
  }

  // Inserts or updates key. If at capacity, evicts the least recently used entry.
  void put(int key, int value) {
    auto it = map_.find(key);
    if (it != map_.end()) {
      it->second->second = value;
      list_.splice(list_.begin(), list_, it->second);
      return;
    }
    if (static_cast<int>(list_.size()) >= cap_) {
      map_.erase(list_.back().first);  // evict LRU (back)
      list_.pop_back();
    }
    list_.emplace_front(key, value);
    map_[key] = list_.begin();
  }

  int size() const { return static_cast<int>(list_.size()); }

 private:
  int cap_;
  std::list<std::pair<int, int>> list_;                            // {key, value}
  std::unordered_map<int, std::list<std::pair<int, int>>::iterator> map_;
};

}  // namespace cppadt::lld
#endif  // CPP_ADT_LLD_LRU_CACHE_HPP
