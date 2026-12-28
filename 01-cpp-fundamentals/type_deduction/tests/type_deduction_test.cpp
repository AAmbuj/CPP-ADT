#include "type_deduction.hpp"

#include <map>
#include <string>
#include <type_traits>
#include <utility>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── auto strips ref and const ─────────────────────────────────────────────────
TEST(TypeDeduction, AutoMakesACopy) {
  int x = 5;
  auto y = x;           // y is int, not int&
  static_assert(std::is_same_v<decltype(y), int>);
  y = 99;
  EXPECT_EQ(x, 5);      // x is unchanged — y is an independent copy
}
TEST(TypeDeduction, AutoRefBindsToOriginal) {
  int x = 5;
  auto& r = x;          // r is int&
  static_assert(std::is_same_v<decltype(r), int&>);
  r = 99;
  EXPECT_EQ(x, 99);     // modifying r also modifies x
}
TEST(TypeDeduction, ConstAutoRefExtendsTemporaryLifetime) {
  const auto& s = std::string("temporary");
  // The temporary lives until s goes out of scope — safe to use.
  EXPECT_EQ(s, "temporary");
}
TEST(TypeDeduction, AutoStripsTopLevelConst) {
  const int ci = 7;
  auto y = ci;          // y is int, not const int
  static_assert(std::is_same_v<decltype(y), int>);
  y = 99;               // OK to assign — const was stripped
  EXPECT_EQ(y, 99);
}

// ── auto in range-for ─────────────────────────────────────────────────────────
TEST(TypeDeduction, RangeForAutoCopies) {
  std::vector<int> v{1, 2, 3};
  EXPECT_EQ(sum_by_value_copy(v), 6);
}
TEST(TypeDeduction, RangeForAutoRefMutates) {
  std::vector<int> v{1, 2, 3};
  double_elements(v);
  EXPECT_EQ(v, (std::vector<int>{2, 4, 6}));
}

// ── decltype: preserves ref and const ────────────────────────────────────────
TEST(TypeDeduction, DecltypePreservesType) {
  int x = 42;
  static_assert(std::is_same_v<decltype(x), int>);          // variable → declared type
  static_assert(std::is_same_v<decltype((x)), int&>);        // expression → lvalue ref
  static_assert(std::is_same_v<decltype(std::move(x)), int&&>);
  SUCCEED();  // all static_asserts passed
}
TEST(TypeDeduction, AutoReturnStripsRef) {
  int x = 7;
  auto copy = auto_return(x);                // deduced as int (not int&)
  static_assert(std::is_same_v<decltype(copy), int>);
  copy = 99;
  EXPECT_EQ(x, 7);  // x unchanged
}
TEST(TypeDeduction, DecltypeAutoReturnPreservesRef) {
  int x = 7;
  decltype(auto) ref = decltype_auto_return(x);  // deduced as int&
  static_assert(std::is_same_v<decltype(ref), int&>);
  ref = 99;
  EXPECT_EQ(x, 99);  // x changed — ref is truly a reference
}

// ── Trailing return type ──────────────────────────────────────────────────────
TEST(TypeDeduction, TrailingReturnTypeDeducesAddResult) {
  EXPECT_EQ(add(1, 2), 3);
  EXPECT_DOUBLE_EQ(add(1.5, 2.5), 4.0);
  EXPECT_EQ(add(std::string("a"), std::string("b")), "ab");
}

// ── Structured bindings ───────────────────────────────────────────────────────
TEST(StructuredBindings, DecomposePair) {
  auto [k, v] = make_kv(42, "hello");
  EXPECT_EQ(k, 42);
  EXPECT_EQ(v, "hello");
}
TEST(StructuredBindings, MutateViaRef) {
  std::pair<int, int> p{1, 2};
  auto& [a, b] = p;
  a = 10; b = 20;
  EXPECT_EQ(p.first, 10);
  EXPECT_EQ(p.second, 20);
}
TEST(StructuredBindings, DecomposeArray) {
  int arr[3] = {1, 2, 3};
  EXPECT_EQ(array_sum_3(arr), 6);
}
TEST(StructuredBindings, DecomposeMapInRangeFor) {
  std::map<std::string, int> m{{"a", 1}, {"b", 2}, {"c", 3}};
  EXPECT_EQ(sum_map_values(m), 6);
}
TEST(StructuredBindings, DecomposeAggregate) {
  Point3D p{1, 2, 3};
  EXPECT_EQ(point_sum(p), 6);
}
TEST(StructuredBindings, Tuple) {
  auto t = std::make_tuple(1, 2.5, std::string("hi"));
  auto& [a, b, c] = t;
  a = 99;
  EXPECT_EQ(std::get<0>(t), 99);  // binding was by reference
}

}  // namespace
