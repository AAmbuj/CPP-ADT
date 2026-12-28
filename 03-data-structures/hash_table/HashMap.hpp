#ifndef CPP_ADT_DATA_STRUCTURES_HASH_MAP_HPP
#define CPP_ADT_DATA_STRUCTURES_HASH_MAP_HPP

#include <cstddef>
#include <functional>
#include <utility>
#include <vector>

namespace cppadt {

// Hash map using separate chaining: each bucket holds a small vector of key/value
// pairs. When the load factor exceeds the threshold, the table doubles and rehashes.
template <typename K, typename V, typename Hash = std::hash<K>>
class HashMap {
 public:
  HashMap() : buckets_(kInitialBucketCount) {}

  bool empty() const noexcept { return size_ == 0; }
  std::size_t size() const noexcept { return size_; }
  std::size_t bucket_count() const noexcept { return buckets_.size(); }
  double load_factor() const {
    return static_cast<double>(size_) / static_cast<double>(buckets_.size());
  }

  // Insert a new key or overwrite an existing one. Returns a reference to the value.
  V& insert(const K& key, V value) {
    if (load_factor() >= kMaxLoadFactor) rehash(buckets_.size() * 2);
    Bucket& chain = bucket_for(key);
    for (auto& kv : chain) {
      if (kv.first == key) {
        kv.second = std::move(value);
        return kv.second;
      }
    }
    chain.emplace_back(key, std::move(value));
    ++size_;
    return chain.back().second;
  }

  // Default-construct the value if the key is absent (like std::unordered_map).
  V& operator[](const K& key) {
    if (load_factor() >= kMaxLoadFactor) rehash(buckets_.size() * 2);
    Bucket& chain = bucket_for(key);
    for (auto& kv : chain) {
      if (kv.first == key) return kv.second;
    }
    chain.emplace_back(key, V{});
    ++size_;
    return chain.back().second;
  }

  V* find(const K& key) {
    for (auto& kv : bucket_for(key)) {
      if (kv.first == key) return &kv.second;
    }
    return nullptr;
  }
  const V* find(const K& key) const {
    for (const auto& kv : bucket_for(key)) {
      if (kv.first == key) return &kv.second;
    }
    return nullptr;
  }

  bool contains(const K& key) const { return find(key) != nullptr; }

  bool erase(const K& key) {
    Bucket& chain = bucket_for(key);
    for (std::size_t i = 0; i < chain.size(); ++i) {
      if (chain[i].first == key) {
        chain[i] = std::move(chain.back());  // swap-and-pop from the bucket
        chain.pop_back();
        --size_;
        return true;
      }
    }
    return false;
  }

  void rehash(std::size_t new_bucket_count) {
    if (new_bucket_count < 1) new_bucket_count = 1;
    std::vector<Bucket> fresh(new_bucket_count);
    for (Bucket& chain : buckets_) {
      for (auto& kv : chain) {
        std::size_t index = Hash{}(kv.first) % new_bucket_count;
        fresh[index].push_back(std::move(kv));
      }
    }
    buckets_.swap(fresh);
  }

 private:
  using Bucket = std::vector<std::pair<K, V>>;

  Bucket& bucket_for(const K& key) { return buckets_[Hash{}(key) % buckets_.size()]; }
  const Bucket& bucket_for(const K& key) const {
    return buckets_[Hash{}(key) % buckets_.size()];
  }

  static constexpr std::size_t kInitialBucketCount = 8;
  static constexpr double kMaxLoadFactor = 0.75;

  std::vector<Bucket> buckets_;
  std::size_t size_ = 0;
};

}  // namespace cppadt

#endif  // CPP_ADT_DATA_STRUCTURES_HASH_MAP_HPP
