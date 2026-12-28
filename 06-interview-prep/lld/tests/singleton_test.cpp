#include "Singleton.hpp"

#include <gtest/gtest.h>

namespace {

using cppadt::lld::Singleton;

TEST(Singleton, SameInstanceEveryCall) {
  Singleton& a = Singleton::instance();
  Singleton& b = Singleton::instance();
  EXPECT_EQ(&a, &b);
}

TEST(Singleton, StatePersistedAcrossCalls) {
  Singleton::instance().reset();
  Singleton::instance().increment();
  Singleton::instance().increment();
  EXPECT_EQ(Singleton::instance().count(), 2);
  Singleton::instance().reset();
}

TEST(Singleton, NotCopyable) {
  // Verify the copy-delete makes the type non-copyable (compile-time, checked via trait).
  EXPECT_FALSE(std::is_copy_constructible<Singleton>::value);
  EXPECT_FALSE(std::is_copy_assignable<Singleton>::value);
}

}  // namespace
