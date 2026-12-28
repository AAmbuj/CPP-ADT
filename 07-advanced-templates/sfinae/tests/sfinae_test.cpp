#include "sfinae.hpp"

#include <list>
#include <string>
#include <type_traits>
#include <vector>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::advanced;

// ── enable_if_t ───────────────────────────────────────────────────────────────
TEST(SFINAE, SafeNegateArithmetic) {
  EXPECT_EQ(safe_negate(5), -5);
  EXPECT_DOUBLE_EQ(safe_negate(3.14), -3.14);
}
TEST(SFINAE, TypeNameDispatch) {
  EXPECT_EQ(type_name(42), "integral");
  EXPECT_EQ(type_name(3.14), "floating-point");
  EXPECT_EQ(type_name(42L), "integral");
}

// ── void_t ────────────────────────────────────────────────────────────────────
TEST(SFINAE, HasSizeMethod) {
  EXPECT_TRUE((has_size_method_v<std::string>));
  EXPECT_TRUE((has_size_method_v<std::vector<int>>));
  EXPECT_FALSE((has_size_method_v<int>));
  EXPECT_FALSE((has_size_method_v<double*>));
}
TEST(SFINAE, SupportsPlusAssign) {
  EXPECT_TRUE((supports_plus_assign_v<int>));
  EXPECT_TRUE((supports_plus_assign_v<double>));
  // A struct with no operator+= does not satisfy the trait.
  struct NoOp {};
  EXPECT_FALSE((supports_plus_assign_v<NoOp>));
}

// ── Detection idiom ───────────────────────────────────────────────────────────
struct Serializable {
  std::string serialize() const { return "serialized"; }
};
struct NotSerializable {};

TEST(SFINAE, IsDetected) {
  EXPECT_TRUE((is_detected_v<serialize_result_t, Serializable>));
  EXPECT_FALSE((is_detected_v<serialize_result_t, NotSerializable>));
}
TEST(SFINAE, TrySerializeConditional) {
  Serializable s;
  EXPECT_EQ(try_serialize(s), "serialized");
  NotSerializable ns;
  EXPECT_EQ(try_serialize(ns), "<not serializable>");
}

// ── Tag dispatch: O(1) for random-access, O(n) for forward iterator ───────────
TEST(SFINAE, TagDispatchRandomAccess) {
  std::vector<int> v{0, 1, 2, 3, 4};
  auto it = v.begin();
  std::ptrdiff_t steps = counted_advance(it, 3);
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(steps, 1);  // random-access: 1 constant-time operation
}
TEST(SFINAE, TagDispatchLinear) {
  std::list<int> lst{0, 1, 2, 3, 4};
  auto it = lst.begin();
  std::ptrdiff_t steps = counted_advance(it, 3);
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(steps, 3);  // forward iterator: 3 linear steps
}

}  // namespace
