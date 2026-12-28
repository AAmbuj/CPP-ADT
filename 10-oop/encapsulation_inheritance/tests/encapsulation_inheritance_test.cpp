#include "encapsulation_inheritance.hpp"

#include <type_traits>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::oop;

// ── Encapsulation: BankAccount invariants ─────────────────────────────────────
TEST(Encapsulation, BalanceNeverGoesNegative) {
  BankAccount acc(100.0);
  EXPECT_FALSE(acc.withdraw(200.0));  // refused, not silently corrupted
  EXPECT_DOUBLE_EQ(acc.balance(), 100.0);
}
TEST(Encapsulation, NegativeInitialThrows) {
  EXPECT_THROW(BankAccount(-1.0), std::invalid_argument);
}
TEST(Encapsulation, DepositAndWithdraw) {
  BankAccount acc(0.0);
  acc.deposit(50.0);
  acc.deposit(25.0);
  EXPECT_DOUBLE_EQ(acc.balance(), 75.0);
  EXPECT_TRUE(acc.withdraw(30.0));
  EXPECT_DOUBLE_EQ(acc.balance(), 45.0);
}
TEST(Encapsulation, ZeroDepositThrows) {
  BankAccount acc(10.0);
  EXPECT_THROW(acc.deposit(0.0), std::invalid_argument);
}

// ── Inheritance: virtual dispatch via base pointer ────────────────────────────
TEST(Inheritance, VirtualDispatchThroughBasePtr) {
  std::unique_ptr<Animal> a = std::make_unique<Dog>("Rex");
  std::unique_ptr<Animal> b = std::make_unique<Cat>("Whiskers");
  std::unique_ptr<Animal> c = std::make_unique<LoudCat>("Luna");
  // describe() calls the virtual sound() — gets each derived type's version.
  EXPECT_EQ(a->describe(), "Rex says woof");
  EXPECT_EQ(b->describe(), "Whiskers says meow");
  EXPECT_EQ(c->describe(), "Luna says MEOW");
}
TEST(Inheritance, BaseDefaultSound) {
  Animal base("generic");
  EXPECT_EQ(base.sound(), "...");
}
TEST(Inheritance, DerivedChain) {
  LoudCat lc("noisyCat");
  EXPECT_EQ(lc.name(), "noisyCat");   // from Animal::name()
  EXPECT_EQ(lc.sound(), "MEOW");     // LoudCat overrides Cat overrides Animal
}

// ── Protected access ─────────────────────────────────────────────────────────
TEST(Inheritance, ProtectedAccessibleInDerived) {
  ResettableCounter c;
  c.increment(); c.increment(); c.increment();
  EXPECT_EQ(c.get(), 3);
  c.reset();
  EXPECT_EQ(c.get(), 0);
}

// ── override / final keywords ─────────────────────────────────────────────────
TEST(Inheritance, OverrideFinalChain) {
  Leaf l;
  Mid& m = l;
  Base& b = l;
  EXPECT_EQ(l.value(), 3);
  EXPECT_EQ(m.value(), 3);  // virtual dispatch through Mid& → Leaf
  EXPECT_EQ(b.value(), 3);  // virtual dispatch through Base& → Leaf
}
TEST(Inheritance, DogIsFinal) {
  EXPECT_TRUE((std::is_final_v<Dog>));
}

}  // namespace
