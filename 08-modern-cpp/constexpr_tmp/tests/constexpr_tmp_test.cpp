#include "constexpr_tmp.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::modern;

// ── constexpr fib / ipow / cstrlen ───────────────────────────────────────────
TEST(ConstexprFunctions, Fibonacci) {
  const long long expected[] = {0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55};
  for (int i = 0; i <= 10; ++i) EXPECT_EQ(fib(i), expected[i]);
}
TEST(ConstexprFunctions, Ipow) {
  EXPECT_EQ(ipow(2, 0),  1LL);
  EXPECT_EQ(ipow(2, 10), 1024LL);
  EXPECT_EQ(ipow(3, 5),  243LL);
}
TEST(ConstexprFunctions, Cstrlen) {
  EXPECT_EQ(cstrlen(""), 0u);
  EXPECT_EQ(cstrlen("hello"), 5u);
  EXPECT_EQ(cstrlen("C++17"), 5u);
}

// ── User-defined literals ─────────────────────────────────────────────────────
TEST(UserDefinedLiterals, SizeUnits) {
  EXPECT_EQ(1_KB,  1024u);
  EXPECT_EQ(4_KB,  4096u);
  EXPECT_EQ(1_MB,  1048576u);
  EXPECT_EQ(512_B, 512u);
}

// ── TMP: FibTMP, IPowTMP ─────────────────────────────────────────────────────
// Values are computed at compile time by the static_asserts in the header.
// These runtime tests confirm the same values are accessible at runtime.
TEST(TMP, FibTMPValues) {
  EXPECT_EQ(FibTMP<0>::value, 0LL);
  EXPECT_EQ(FibTMP<1>::value, 1LL);
  EXPECT_EQ(FibTMP<10>::value, 55LL);
  EXPECT_EQ(FibTMP<15>::value, 610LL);
}
TEST(TMP, IPowTMPValues) {
  EXPECT_EQ((IPowTMP<2, 0>::value), 1LL);
  EXPECT_EQ((IPowTMP<2, 8>::value), 256LL);
  EXPECT_EQ((IPowTMP<3, 4>::value), 81LL);
}

// ── if constexpr: abs_value ───────────────────────────────────────────────────
TEST(ConstexprBranching, AbsValueSignedUnsigned) {
  EXPECT_EQ(abs_value(-5), 5);
  EXPECT_EQ(abs_value(5), 5);
  EXPECT_EQ(abs_value(-3.14), 3.14);
  unsigned int u = 42u;
  EXPECT_EQ(abs_value(u), 42u);  // takes the unsigned branch, no negation
}

}  // namespace
