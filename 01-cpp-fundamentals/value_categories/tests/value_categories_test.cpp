#include "value_categories.hpp"

#include <string>
#include <utility>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── ref_kind overload resolution ──────────────────────────────────────────────
TEST(ValueCategories, NamedVariableIsLvalue) {
  int x = 5;
  EXPECT_EQ(ref_kind(x), "lvalue-ref");
}
TEST(ValueCategories, LiteralIsRvalue) {
  EXPECT_EQ(ref_kind(42), "rvalue-ref");
}
TEST(ValueCategories, StdMoveProducesRvalue) {
  int x = 5;
  EXPECT_EQ(ref_kind(std::move(x)), "rvalue-ref");
}
TEST(ValueCategories, ConstRefIsConstLvalue) {
  const int cx = 5;
  EXPECT_EQ(ref_kind(cx), "const-lvalue-ref");
}

// ── Perfect forwarding ─────────────────────────────────────────────────────────
TEST(ValueCategories, ForwardKindPreservesLvalue) {
  int x = 5;
  EXPECT_EQ(forward_kind(x), "lvalue");
  EXPECT_EQ(forward_kind(x), forward_kind(x));  // consistent
}
TEST(ValueCategories, ForwardKindPreservesRvalue) {
  EXPECT_EQ(forward_kind(42), "rvalue");
  int x = 5;
  EXPECT_EQ(forward_kind(std::move(x)), "rvalue");
}
TEST(ValueCategories, ForwardingWrapperPreservesCategory) {
  int x = 5;
  EXPECT_EQ(forwarding_wrapper(x), "lvalue-ref");
  EXPECT_EQ(forwarding_wrapper(42), "rvalue-ref");
  EXPECT_EQ(forwarding_wrapper(std::move(x)), "rvalue-ref");
}

// ── Compile-time type trait checks ───────────────────────────────────────────
TEST(ValueCategories, TypeTraits) {
  EXPECT_TRUE((is_lvalue_ref<int&>));
  EXPECT_FALSE((is_lvalue_ref<int&&>));
  EXPECT_FALSE((is_lvalue_ref<int>));
  EXPECT_TRUE((is_rvalue_ref<int&&>));
  EXPECT_FALSE((is_rvalue_ref<int&>));
}

// ── construct_forwarding ──────────────────────────────────────────────────────
TEST(ValueCategories, ConstructForwardingBuildsObject) {
  std::string s = construct_forwarding<std::string>(5, 'z');
  EXPECT_EQ(s, "zzzzz");
  std::string moved = construct_forwarding<std::string>(std::string("hello"));
  EXPECT_EQ(moved, "hello");
}

}  // namespace
