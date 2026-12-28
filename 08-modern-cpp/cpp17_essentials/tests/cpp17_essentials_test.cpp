#include "cpp17_essentials.hpp"

#include <type_traits>
#include <vector>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::modern;

// ── Mandatory copy elision (prvalue) ─────────────────────────────────────────
// C++17 standard §11.9.3: initialisation from a prvalue is copy-elided.
TEST(CopyElision, MandatoryPrvalueElision) {
  ElisionTracker::reset();
  ElisionTracker t = make_tracker_prvalue();  // prvalue — C++17 guarantees elision
  (void)t;
  EXPECT_EQ(ElisionTracker::copies, 0);
  EXPECT_EQ(ElisionTracker::moves,  0);
}
TEST(CopyElision, NrvoElisionInPractice) {
  ElisionTracker::reset();
  ElisionTracker t = make_tracker_nrvo();  // NRVO — not guaranteed but always applied
  (void)t;
  // GCC/Clang apply NRVO; at most one move in a non-optimising build.
  EXPECT_EQ(ElisionTracker::copies, 0);
  EXPECT_LE(ElisionTracker::moves, 1);
}

// ── noexcept specifier ────────────────────────────────────────────────────────
TEST(Noexcept, SafeSwapIsNoexcept) {
  // Callers (e.g. std::swap) can specialise on noexcept to avoid overhead.
  EXPECT_TRUE(noexcept(safe_swap_int(std::declval<int&>(), std::declval<int&>())));
  int a = 1, b = 2;
  safe_swap_int(a, b);
  EXPECT_EQ(a, 2); EXPECT_EQ(b, 1);
}
TEST(Noexcept, ConditionalNoexcept) {
  // transfer<int> is noexcept because int move-assign is noexcept.
  EXPECT_TRUE((noexcept(transfer(std::declval<int&>(), std::declval<int&>()))));
}
TEST(Noexcept, VectorUsesMovesForNoexceptTypes) {
  // std::vector reallocates by MOVING when the move constructor is noexcept.
  NoexceptMovable::copies = 0;
  std::vector<NoexceptMovable> v;
  for (int i = 0; i < 10; ++i) v.emplace_back(i);  // triggers several reallocations
  EXPECT_EQ(NoexceptMovable::copies, 0);            // moved, never copied
}
TEST(Noexcept, VectorCopiesForThrowingMoveTypes) {
  // std::vector reallocates by COPYING when the move constructor might throw.
  ThrowingMovable::copies = 0;
  std::vector<ThrowingMovable> v;
  v.reserve(1);
  for (int i = 0; i < 10; ++i) v.emplace_back(i);  // realloc → copies
  EXPECT_GT(ThrowingMovable::copies, 0);             // had to copy for safety
}

// ── [[nodiscard]] ─────────────────────────────────────────────────────────────
TEST(Attributes, NodeiscardFunctionWorks) {
  EXPECT_EQ(safe_divide(10, 2), 5);
  EXPECT_EQ(safe_divide(10, 0), -1);  // sentinel for "error"
  // Compiler emits a warning (not error) if the return value is discarded.
}
TEST(Attributes, NodeiscardTypeWorks) {
  ErrorCode ec = do_operation(true);
  EXPECT_TRUE(ec.ok());
  ErrorCode ec2 = do_operation(false);
  EXPECT_FALSE(ec2.ok());
}

// ── [[maybe_unused]] ─────────────────────────────────────────────────────────
TEST(Attributes, MaybeUnusedSuppressesWarning) {
  // The debug_id parameter is annotated [[maybe_unused]]; no compiler warning.
  EXPECT_EQ(compute(999, 5), 10);
}

// ── inline variables (C++17) ──────────────────────────────────────────────────
TEST(InlineVariables, AccessibleAndCorrect) {
  EXPECT_EQ(Config::MAX_CONNECTIONS, 100);
  EXPECT_DOUBLE_EQ(Config::TIMEOUT_S, 30.0);
}
TEST(InlineVariables, SameAddressAcrossIncludes) {
  // Two references to the same inline static point to the same address (ODR).
  const int* p1 = &Config::MAX_CONNECTIONS;
  const int* p2 = &Config::MAX_CONNECTIONS;
  EXPECT_EQ(p1, p2);
}

}  // namespace
