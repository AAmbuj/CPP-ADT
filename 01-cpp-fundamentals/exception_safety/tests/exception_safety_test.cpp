#include "exception_safety.hpp"

#include <type_traits>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── noexcept (nothrow guarantee) ──────────────────────────────────────────────
TEST(ExceptionSafety, SafeSwapIsNoexcept) {
  EXPECT_TRUE(noexcept(safe_swap(std::declval<int&>(), std::declval<int&>())));
}
TEST(ExceptionSafety, SafeSwapWorks) {
  int a = 1, b = 2;
  safe_swap(a, b);
  EXPECT_EQ(a, 2);
  EXPECT_EQ(b, 1);
}

// ── Strong guarantee via copy-and-swap ───────────────────────────────────────
TEST(ExceptionSafety, StrongVectorPushBackNormalCase) {
  StrongVector<int> v;
  v.push_back(1);
  v.push_back(2);
  EXPECT_EQ(v.size(), 2u);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
}
TEST(ExceptionSafety, StrongVectorUnchangedOnThrow) {
  StrongVector<BombingCopy> v;
  v.push_back(BombingCopy(1));
  v.push_back(BombingCopy(2));
  EXPECT_EQ(v.size(), 2u);

  // Trigger a throw during the NEXT push_back copy.
  BombingCopy::trigger_ = 3;
  EXPECT_THROW(v.push_back(BombingCopy(3)), std::runtime_error);
  BombingCopy::trigger_ = -1;  // reset

  // Strong guarantee: v is unchanged.
  EXPECT_EQ(v.size(), 2u);
  EXPECT_EQ(v[0].id(), 1);
  EXPECT_EQ(v[1].id(), 2);
}

// ── Buffer: copy-and-swap operator= ──────────────────────────────────────────
TEST(ExceptionSafety, BufferCopyAndSwap) {
  Buffer a(4);
  for (std::size_t i = 0; i < 4; ++i) a[i] = static_cast<int>(i);
  Buffer b(2);
  b = a;  // copy-and-swap; if the copy threw, b would be unchanged
  EXPECT_EQ(b.size(), 4u);
  for (std::size_t i = 0; i < 4; ++i) EXPECT_EQ(b[i], static_cast<int>(i));
}
TEST(ExceptionSafety, BufferSelfAssignSafe) {
  Buffer b(3);
  b[0] = 7; b[1] = 8; b[2] = 9;
  Buffer* p = &b;
  b = *p;  // self-assignment through copy-and-swap is safe
  EXPECT_EQ(b[0], 7);
}
TEST(ExceptionSafety, BufferMoveIsNoexcept) {
  EXPECT_TRUE(std::is_nothrow_move_constructible_v<Buffer>);
}
TEST(ExceptionSafety, BufferSwapIsNoexcept) {
  Buffer a(1), b(2);
  EXPECT_TRUE(noexcept(a.swap(b)));
}

}  // namespace
