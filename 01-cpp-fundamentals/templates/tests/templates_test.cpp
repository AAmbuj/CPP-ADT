#include "templates.hpp"

#include <string>
#include <vector>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── tmax ──────────────────────────────────────────────────────────────────────
TEST(Templates, TmaxInts) { EXPECT_EQ(tmax(3, 5), 5); }
TEST(Templates, TmaxStrings) { EXPECT_EQ(tmax(std::string("apple"), std::string("banana")), "banana"); }

// ── if constexpr ──────────────────────────────────────────────────────────────
TEST(Templates, TypeCategoryIntegral) {
  EXPECT_EQ(type_category<int>(), "integral");
  EXPECT_EQ(type_category<bool>(), "integral");
  EXPECT_EQ(type_category<long long>(), "integral");
}
TEST(Templates, TypeCategoryFloat) {
  EXPECT_EQ(type_category<float>(), "floating-point");
  EXPECT_EQ(type_category<double>(), "floating-point");
}
TEST(Templates, TypeCategoryPointer) {
  EXPECT_EQ(type_category<int*>(), "pointer");
}
TEST(Templates, TypeCategoryOther) {
  EXPECT_EQ(type_category<std::string>(), "other");
}

// ── Variadic sum / arg_count ──────────────────────────────────────────────────
TEST(Templates, SumAll) {
  EXPECT_EQ(sum_all(1, 2, 3, 4), 10);
  EXPECT_DOUBLE_EQ(sum_all(1.5, 2.5), 4.0);
}
TEST(Templates, ArgCount) {
  EXPECT_EQ(arg_count(1, "x", 3.0), 3u);
  EXPECT_EQ(arg_count(), 0u);
}

// ── Pair class template ───────────────────────────────────────────────────────
TEST(Templates, PairHeterogeneousTypes) {
  Pair<int, std::string> p{42, "hello"};
  EXPECT_EQ(p.first, 42);
  EXPECT_EQ(p.second, "hello");
}
TEST(Templates, PairSameTypeSpecialisation) {
  Pair<int, int> p{3, 4};
  EXPECT_EQ(p.sum(), 7);  // sum() only exists in the partial specialisation
}
TEST(Templates, CTAD) {
  Pair p{10, 20};  // deduces Pair<int,int>
  EXPECT_EQ(p.sum(), 30);
}

// ── is_container_v type trait ────────────────────────────────────────────────
TEST(Templates, IsContainerVector) {
  EXPECT_TRUE((is_container_v<std::vector<int>>));
  EXPECT_TRUE((is_container_v<std::string>));
}
TEST(Templates, IsContainerScalar) {
  EXPECT_FALSE((is_container_v<int>));
  EXPECT_FALSE((is_container_v<double>));
}

}  // namespace
