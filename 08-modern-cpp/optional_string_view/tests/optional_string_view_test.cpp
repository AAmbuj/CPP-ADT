#include "optional_string_view.hpp"

#include <any>
#include <stdexcept>
#include <string>
#include <unordered_map>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::modern;

// ── std::optional ─────────────────────────────────────────────────────────────
TEST(Optional, SafeGetPresent) {
  std::unordered_map<std::string, int> m{{"a", 1}, {"b", 2}};
  EXPECT_EQ(safe_get(m, std::string("a")), std::optional<int>{1});
  EXPECT_FALSE(safe_get(m, std::string("z")).has_value());
}
TEST(Optional, ValueOr) {
  std::optional<int> opt;
  EXPECT_EQ(opt.value_or(-1), -1);
  opt = 42;
  EXPECT_EQ(opt.value_or(-1), 42);
}
TEST(Optional, ParseInt) {
  EXPECT_EQ(parse_int("123"), 123);
  EXPECT_EQ(parse_int("-7"), -7);
  EXPECT_FALSE(parse_int("abc").has_value());
  EXPECT_FALSE(parse_int("12x").has_value());
  EXPECT_FALSE(parse_int("").has_value());
}
TEST(Optional, Chain) {
  // parse_int("10") → 10 → *2 → 20
  auto result = optional_chain(parse_int("10"),
                                [](int x) -> std::optional<int> { return x * 2; });
  EXPECT_EQ(result, 20);
  // Failure propagates through the chain.
  auto failed = optional_chain(parse_int("bad"),
                                [](int x) -> std::optional<int> { return x * 2; });
  EXPECT_FALSE(failed.has_value());
}

// ── std::string_view ─────────────────────────────────────────────────────────
TEST(StringView, CountOccurrences) {
  EXPECT_EQ(count_occurrences("abababab", "ab"), 4);
  EXPECT_EQ(count_occurrences("hello", "xyz"), 0);
  // Non-overlapping: "aa" at pos 0 advances to pos 2, leaving only one match.
  EXPECT_EQ(count_occurrences("aaa", "aa"), 1);
}
TEST(StringView, Trim) {
  EXPECT_EQ(trim("  hello  "), "hello");
  EXPECT_EQ(trim("no spaces"), "no spaces");
  EXPECT_EQ(trim("   "), "");
  // string_view returned refers into the original — zero allocation.
  std::string s = "  world  ";
  std::string_view sv = trim(s);
  EXPECT_EQ(sv, "world");
  EXPECT_EQ(sv.data(), s.data() + 2);  // points into original, no copy
}
TEST(StringView, NonCopyingSubstring) {
  std::string long_str(1000, 'x');
  std::string_view view = long_str;
  std::string_view sub = view.substr(10, 5);
  EXPECT_EQ(sub.size(), 5u);
  EXPECT_EQ(sub.data(), long_str.data() + 10);  // no allocation
}

// ── std::any ─────────────────────────────────────────────────────────────────
TEST(AnyType, StoreAndRetrieve) {
  std::any a = 42;
  EXPECT_EQ(std::any_cast<int>(a), 42);
  a = std::string("hello");
  EXPECT_EQ(std::any_cast<std::string>(a), "hello");
}
TEST(AnyType, BadCastThrows) {
  std::any a = 42;
  EXPECT_THROW(std::any_cast<double>(a), std::bad_any_cast);
}
TEST(AnyType, HasValue) {
  std::any a;
  EXPECT_FALSE(a.has_value());
  a = 1;
  EXPECT_TRUE(a.has_value());
  a.reset();
  EXPECT_FALSE(a.has_value());
}

}  // namespace
