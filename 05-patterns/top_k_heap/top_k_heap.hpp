#ifndef CPP_ADT_PATTERNS_TOP_K_HEAP_HPP
#define CPP_ADT_PATTERNS_TOP_K_HEAP_HPP

#include <functional>
#include <queue>
#include <utility>
#include <vector>

// Top-K and streaming-statistics problems solved with a heap. The key insight:
//   - k-th largest → size-k MIN-heap (top is the boundary).
//   - k closest → size-k MAX-heap (pop the farthest when full).
//   - streaming median → two heaps: max-heap (lower half) + min-heap (upper half).
namespace cppadt::patterns {

// K-th largest element in an array. O(n log k).
inline int kth_largest(const std::vector<int>& nums, int k) {
  std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;
  for (int x : nums) {
    min_heap.push(x);
    if (static_cast<int>(min_heap.size()) > k) min_heap.pop();
  }
  return min_heap.top();
}

// K closest points to the origin (0,0). O(n log k).
inline std::vector<std::pair<int, int>> k_closest_points(
    const std::vector<std::pair<int, int>>& points, int k) {
  // Max-heap keyed on squared distance; pop the farthest when size exceeds k.
  using Entry = std::pair<int, std::pair<int, int>>;
  std::priority_queue<Entry> max_heap;
  for (const auto& p : points) {
    int d2 = p.first * p.first + p.second * p.second;
    max_heap.push({d2, p});
    if (static_cast<int>(max_heap.size()) > k) max_heap.pop();
  }
  std::vector<std::pair<int, int>> result;
  while (!max_heap.empty()) {
    result.push_back(max_heap.top().second);
    max_heap.pop();
  }
  return result;
}

// Streaming median via two heaps. add_num: O(log n). get_median: O(1).
class MedianFinder {
 public:
  void add_num(int num) {
    lower_.push(num);
    upper_.push(lower_.top());
    lower_.pop();
    if (upper_.size() > lower_.size()) {
      lower_.push(upper_.top());
      upper_.pop();
    }
  }
  double get_median() const {
    if (lower_.size() == upper_.size()) return (lower_.top() + upper_.top()) / 2.0;
    return lower_.top();  // lower_ holds the extra element when sizes differ
  }

 private:
  std::priority_queue<int> lower_;                                    // max-heap: lower half
  std::priority_queue<int, std::vector<int>, std::greater<int>> upper_;  // min-heap: upper half
};

}  // namespace cppadt::patterns
#endif  // CPP_ADT_PATTERNS_TOP_K_HEAP_HPP
