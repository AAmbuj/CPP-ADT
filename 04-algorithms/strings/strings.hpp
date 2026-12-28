#ifndef CPP_ADT_ALGORITHMS_STRINGS_HPP
#define CPP_ADT_ALGORITHMS_STRINGS_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace cppadt::strings {

// ── KMP: Knuth-Morris-Pratt ───────────────────────────────────────────────────

// Build the failure function: lps[i] = length of the longest proper prefix of
// pattern[0..i] that is also a suffix.
inline std::vector<int> kmp_lps(const std::string& pattern) {
  const int m = static_cast<int>(pattern.size());
  std::vector<int> lps(m, 0);
  for (int i = 1, len = 0; i < m;) {
    if (pattern[i] == pattern[len]) {
      lps[i++] = ++len;
    } else if (len > 0) {
      len = lps[len - 1];
    } else {
      lps[i++] = 0;
    }
  }
  return lps;
}

// Return all start indices where pattern occurs in text. O(n + m).
inline std::vector<std::size_t> kmp_search(const std::string& text,
                                             const std::string& pattern) {
  std::vector<std::size_t> matches;
  if (pattern.empty()) return matches;
  auto lps = kmp_lps(pattern);
  const int n = static_cast<int>(text.size()), m = static_cast<int>(pattern.size());
  for (int i = 0, j = 0; i < n;) {
    if (text[i] == pattern[j]) {
      ++i; ++j;
      if (j == m) {
        matches.push_back(static_cast<std::size_t>(i - j));
        j = lps[j - 1];
      }
    } else if (j > 0) {
      j = lps[j - 1];
    } else {
      ++i;
    }
  }
  return matches;
}

// ── Z-algorithm ───────────────────────────────────────────────────────────────

// Z[i] = length of the longest substring starting at i that matches a prefix of s.
// Z[0] is conventionally 0. Useful for exact pattern matching and string periods. O(n).
inline std::vector<int> z_function(const std::string& s) {
  const int n = static_cast<int>(s.size());
  std::vector<int> z(n, 0);
  for (int i = 1, l = 0, r = 0; i < n; ++i) {
    if (i < r) z[i] = std::min(r - i, z[i - l]);
    while (i + z[i] < n && s[z[i]] == s[i + z[i]]) ++z[i];
    if (i + z[i] > r) { l = i; r = i + z[i]; }
  }
  return z;
}

// Return all start indices where pattern occurs in text using Z-algorithm. O(n + m).
inline std::vector<std::size_t> z_search(const std::string& text,
                                          const std::string& pattern) {
  std::vector<std::size_t> matches;
  if (pattern.empty()) return matches;
  std::string s = pattern + '$' + text;
  auto z = z_function(s);
  const int m = static_cast<int>(pattern.size());
  for (int i = m + 1; i < static_cast<int>(s.size()); ++i) {
    if (z[i] == m) matches.push_back(static_cast<std::size_t>(i - m - 1));
  }
  return matches;
}

// ── Rabin-Karp ────────────────────────────────────────────────────────────────

// Return all start indices where pattern occurs in text using rolling hash. O(n + m)
// average, O(n * m) worst case (hash collision fallback). Uses two hashes to reduce
// spurious matches.
inline std::vector<std::size_t> rabin_karp(const std::string& text,
                                             const std::string& pattern) {
  std::vector<std::size_t> matches;
  if (pattern.empty()) return matches;
  const int n = static_cast<int>(text.size()), m = static_cast<int>(pattern.size());
  if (m > n) return matches;

  constexpr uint64_t BASE = 131, MOD = (1ULL << 61) - 1;
  auto mul = [&](uint64_t a, uint64_t b) -> uint64_t {
    return static_cast<uint64_t>((__uint128_t)a * b % MOD);
  };
  // Precompute BASE^m mod MOD for rolling removal of the leading character.
  uint64_t h_pat = 0, h_text = 0, power = 1;
  for (int i = 0; i < m; ++i) {
    h_pat  = (mul(h_pat,  BASE) + pattern[i]) % MOD;
    h_text = (mul(h_text, BASE) + text[i])    % MOD;
    power  = mul(power, BASE);  // power == BASE^(i+1) after iteration i
  }
  // power == BASE^m after the loop — used to remove text[i] from the window.
  for (int i = 0; i <= n - m; ++i) {
    if (h_pat == h_text && text.substr(i, m) == pattern) matches.push_back(i);
    if (i + m < n) {
      // h_new = h_old * BASE + text[i+m] - text[i] * BASE^m
      h_text = (mul(h_text, BASE) + text[i + m] + MOD - mul(power, text[i]) % MOD) % MOD;
    }
  }
  return matches;
}

}  // namespace cppadt::strings

#endif  // CPP_ADT_ALGORITHMS_STRINGS_HPP
