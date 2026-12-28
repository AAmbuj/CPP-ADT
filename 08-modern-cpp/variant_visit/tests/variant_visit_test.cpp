#include "variant_visit.hpp"

#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::modern;

// ── Basic variant construction and holds_alternative ─────────────────────────
TEST(Variant, HoldsCorrectType) {
  Value v = 42;
  EXPECT_TRUE(std::holds_alternative<int>(v));
  EXPECT_FALSE(std::holds_alternative<double>(v));
  v = 3.14;
  EXPECT_TRUE(std::holds_alternative<double>(v));
  v = std::string("hello");
  EXPECT_TRUE(std::holds_alternative<std::string>(v));
}

// ── std::get: throwing access ─────────────────────────────────────────────────
TEST(Variant, GetCorrectType) {
  Value v = 42;
  EXPECT_EQ(std::get<int>(v), 42);
  EXPECT_THROW(std::get<double>(v), std::bad_variant_access);
}

// ── std::get_if: non-throwing access ─────────────────────────────────────────
TEST(Variant, GetIfReturnsPointerOrNull) {
  Value v = 7;
  ASSERT_NE(get_if_holds<int>(v), nullptr);
  EXPECT_EQ(*get_if_holds<int>(v), 7);
  EXPECT_EQ(get_if_holds<double>(v), nullptr);
}

// ── std::visit with overloaded helper ────────────────────────────────────────
TEST(Variant, ToDoubleVisitsAllAlternatives) {
  EXPECT_DOUBLE_EQ(to_double(Value{3}), 3.0);
  EXPECT_DOUBLE_EQ(to_double(Value{2.5}), 2.5);
  EXPECT_DOUBLE_EQ(to_double(Value{std::string("abcde")}), 5.0);
}
TEST(Variant, ToStringVisit) {
  EXPECT_EQ(to_string_value(Value{42}), "42");
  EXPECT_EQ(to_string_value(Value{std::string("hello")}), "hello");
}

// ── overloaded{} pattern directly ────────────────────────────────────────────
TEST(Variant, OverloadedHelperDirect) {
  // Both branches must return the same type for std::visit.
  auto area = overloaded{
      [](int x)    -> double { return static_cast<double>(x * x); },
      [](double r) -> double { return r * r * 3.14; }
  };
  std::variant<int, double> shape = 5;
  EXPECT_DOUBLE_EQ(std::visit(area, shape), 25.0);
  shape = 2.0;
  EXPECT_DOUBLE_EQ(std::visit(area, shape), 12.56);
}

// ── Mutating via visit ────────────────────────────────────────────────────────
TEST(Variant, VisitCanMutate) {
  Value v = 10;
  std::visit(overloaded{
                 [](int& i)    { i *= 2; },
                 [](double& d) { d *= 2; },
                 [](std::string& s) { s += s; }},
             v);
  EXPECT_EQ(std::get<int>(v), 20);
}

}  // namespace
