#ifndef CPP_ADT_ALGORITHMS_GREEDY_HPP
#define CPP_ADT_ALGORITHMS_GREEDY_HPP

#include <algorithm>
#include <functional>
#include <queue>
#include <vector>

// Greedy algorithms: at each step make the locally optimal choice and never
// reconsider it. Correctness is proved by an exchange argument: show that any
// deviation from the greedy choice can only worsen (or tie) the solution.
namespace cppadt::algorithms {

// ── Jump game I — can you reach the last index? ───────────────────────────────
// Greedy invariant: maintain the farthest reachable index. O(n).
inline bool can_jump(const std::vector<int>& nums) {
  int farthest = 0;
  for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
    if (i > farthest) return false;  // gap — unreachable
    farthest = std::max(farthest, i + nums[i]);
  }
  return true;
}

// ── Jump game II — minimum jumps to reach the end ────────────────────────────
// Greedy: use the current interval [prev_end, current_end]; when exhausted,
// take a new jump to the farthest point seen so far. O(n).
inline int min_jumps(const std::vector<int>& nums) {
  int jumps = 0, current_end = 0, farthest = 0;
  for (int i = 0; i < static_cast<int>(nums.size()) - 1; ++i) {
    farthest = std::max(farthest, i + nums[i]);
    if (i == current_end) {
      ++jumps;
      current_end = farthest;
    }
  }
  return jumps;
}

// ── Gas station — starting index for a complete circular trip, or -1 ─────────
// Key insight: if total gas >= total cost, a solution always exists and it is
// the first index where the running sum resets to 0. O(n).
inline int gas_station(const std::vector<int>& gas, const std::vector<int>& cost) {
  int total = 0, tank = 0, start = 0;
  for (int i = 0; i < static_cast<int>(gas.size()); ++i) {
    int diff = gas[i] - cost[i];
    total += diff;
    tank += diff;
    if (tank < 0) {
      start = i + 1;  // can't start from any station up to i
      tank = 0;
    }
  }
  return total >= 0 ? start : -1;
}

// ── Minimum cost to connect all ropes ────────────────────────────────────────
// Huffman-style greedy: always merge the two shortest ropes. The total cost
// equals the sum of all internal nodes in the Huffman tree. O(n log n).
inline long long min_rope_cost(std::vector<int> lengths) {
  std::priority_queue<int, std::vector<int>, std::greater<int>> pq(
      lengths.begin(), lengths.end());
  long long total = 0;
  while (pq.size() > 1) {
    int a = pq.top(); pq.pop();
    int b = pq.top(); pq.pop();
    total += a + b;
    pq.push(a + b);
  }
  return total;
}

// ── Task scheduler — minimum intervals to finish all tasks ───────────────────
// With n-unit cooldown between identical tasks. O(tasks.size()).
// Formula: (max_freq - 1) * (n + 1) + count_of_max_freq, vs tasks.size().
inline int task_scheduler(const std::vector<char>& tasks, int n) {
  int freq[26] = {};
  for (char c : tasks) ++freq[c - 'A'];
  int max_freq = *std::max_element(freq, freq + 26);
  int max_count = static_cast<int>(std::count(freq, freq + 26, max_freq));
  return std::max(static_cast<int>(tasks.size()),
                  (max_freq - 1) * (n + 1) + max_count);
}

}  // namespace cppadt::algorithms
#endif  // CPP_ADT_ALGORITHMS_GREEDY_HPP
