#include "strings.hpp"

#include <gtest/gtest.h>

namespace {

namespace str = cppadt::strings;

// ── KMP ────────────────────────────────────────────────────────────────────────
TEST(KMP, LPS) {
  EXPECT_EQ(str::kmp_lps("aaaa"),  (std::vector<int>{0,1,2,3}));
  EXPECT_EQ(str::kmp_lps("abcde"), (std::vector<int>{0,0,0,0,0}));
  EXPECT_EQ(str::kmp_lps("aabaab"),(std::vector<int>{0,1,0,1,2,3}));
}
TEST(KMP, Search) {
  EXPECT_EQ(str::kmp_search("aabaabaabaab", "aab"),
            (std::vector<std::size_t>{0, 3, 6, 9}));
  EXPECT_EQ(str::kmp_search("hello", "ll"),
            (std::vector<std::size_t>{2}));
  EXPECT_TRUE(str::kmp_search("abc", "xyz").empty());
}

// ── Z-function ─────────────────────────────────────────────────────────────────
TEST(Z, Function) {
  auto z = str::z_function("aabxaa");
  EXPECT_EQ(z[0], 0); EXPECT_EQ(z[1], 1); EXPECT_EQ(z[2], 0);
  EXPECT_EQ(z[4], 2); EXPECT_EQ(z[5], 1);
}
TEST(Z, Search) {
  EXPECT_EQ(str::z_search("aabaabaabaab", "aab"),
            (std::vector<std::size_t>{0, 3, 6, 9}));
  EXPECT_TRUE(str::z_search("abc", "xyz").empty());
}

// ── Rabin-Karp ─────────────────────────────────────────────────────────────────
TEST(RabinKarp, Search) {
  EXPECT_EQ(str::rabin_karp("aabaabaabaab", "aab"),
            (std::vector<std::size_t>{0, 3, 6, 9}));
  EXPECT_EQ(str::rabin_karp("abcabc", "abc"),
            (std::vector<std::size_t>{0, 3}));
  EXPECT_TRUE(str::rabin_karp("hello", "xyz").empty());
}

// All three algorithms agree on a longer text.
TEST(StringSearch, AllAlgorithmsAgree) {
  const std::string text = "abracadabra";
  const std::string pat  = "abra";
  auto expected = (std::vector<std::size_t>{0, 7});
  EXPECT_EQ(str::kmp_search(text, pat),   expected);
  EXPECT_EQ(str::z_search(text, pat),     expected);
  EXPECT_EQ(str::rabin_karp(text, pat),   expected);
}

}  // namespace
