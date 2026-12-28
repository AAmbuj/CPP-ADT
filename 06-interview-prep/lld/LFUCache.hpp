#ifndef CPP_ADT_LLD_LFU_CACHE_HPP
#define CPP_ADT_LLD_LFU_CACHE_HPP

#include <list>
#include <stdexcept>
#include <unordered_map>

namespace cppadt::lld {

// LFU Cache: O(1) get and put.
// Evicts the least-frequently-used entry; ties broken by least recently used.
//
// Three maps:
//   key_info_  : key → {value, freq}
//   freq_keys_ : freq → list<key> in MRU order (front = most recent)
//   key_iter_  : key → iterator in freq_keys_[freq]
// min_freq_ tracks the current minimum frequency for O(1) eviction.
class LFUCache {
 public:
  explicit LFUCache(int capacity) : cap_(capacity), min_freq_(0) {
    if (capacity <= 0) throw std::invalid_argument("capacity must be > 0");
  }

  int get(int key) {
    auto it = key_info_.find(key);
    if (it == key_info_.end()) return -1;
    touch(key);
    return key_info_[key].first;
  }

  void put(int key, int value) {
    if (key_info_.count(key)) {
      key_info_[key].first = value;
      touch(key);
      return;
    }
    if (static_cast<int>(key_info_.size()) >= cap_) {
      // Evict the LRU entry at min_freq_ (back of that list).
      int lru = freq_keys_[min_freq_].back();
      freq_keys_[min_freq_].pop_back();
      key_info_.erase(lru);
      key_iter_.erase(lru);
    }
    key_info_[key] = {value, 1};
    freq_keys_[1].push_front(key);
    key_iter_[key] = freq_keys_[1].begin();
    min_freq_ = 1;
  }

 private:
  void touch(int key) {
    int freq = key_info_[key].second;
    freq_keys_[freq].erase(key_iter_[key]);
    if (freq_keys_[freq].empty()) {
      freq_keys_.erase(freq);
      if (min_freq_ == freq) ++min_freq_;
    }
    ++freq;
    key_info_[key].second = freq;
    freq_keys_[freq].push_front(key);
    key_iter_[key] = freq_keys_[freq].begin();
  }

  int cap_;
  int min_freq_;
  std::unordered_map<int, std::pair<int, int>> key_info_;      // key → {val, freq}
  std::unordered_map<int, std::list<int>> freq_keys_;           // freq → keys (MRU front)
  std::unordered_map<int, std::list<int>::iterator> key_iter_;  // key → pos in freq_keys_
};

}  // namespace cppadt::lld
#endif  // CPP_ADT_LLD_LFU_CACHE_HPP
