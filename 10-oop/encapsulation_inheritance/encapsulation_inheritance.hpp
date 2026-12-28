#ifndef CPP_ADT_OOP_ENCAPSULATION_HPP
#define CPP_ADT_OOP_ENCAPSULATION_HPP

#include <stdexcept>
#include <string>
#include <utility>

// OOP Pillar 1 — Encapsulation: hide implementation details; expose only a
// stable public interface. Private data enforces class invariants so callers
// can never leave an object in an invalid state.
//
// OOP Pillar 2 — Inheritance: model IS-A relationships. Derived classes reuse
// and specialise behaviour of the base class. Use public inheritance when
// Liskov Substitution Principle holds (every Derived IS usable wherever Base
// is expected). Use protected for "implementation detail shared with children".
namespace cppadt::oop {

// ── Encapsulation: BankAccount — invariant: balance is always >= 0 ───────────
class BankAccount {
 public:
  explicit BankAccount(double initial) {
    if (initial < 0) throw std::invalid_argument("initial balance must be >= 0");
    balance_ = initial;
  }
  void deposit(double amount) {
    if (amount <= 0) throw std::invalid_argument("deposit must be positive");
    balance_ += amount;
  }
  // Returns false (and does not withdraw) when funds are insufficient.
  bool withdraw(double amount) {
    if (amount <= 0 || amount > balance_) return false;
    balance_ -= amount;
    return true;
  }
  double balance() const noexcept { return balance_; }

 private:
  double balance_;  // invariant: always >= 0
};

// ── Inheritance: Animal hierarchy ────────────────────────────────────────────
class Animal {
 public:
  explicit Animal(std::string name) : name_(std::move(name)) {}
  virtual ~Animal() = default;
  const std::string& name() const { return name_; }
  // Customisation point: each derived class provides its own sound.
  virtual std::string sound() const { return "..."; }
  // Non-virtual template method: calls the virtual sound() at the right point.
  std::string describe() const { return name_ + " says " + sound(); }

 protected:
  std::string name_;  // visible to derived classes
};

class Dog final : public Animal {
 public:
  explicit Dog(std::string name) : Animal(std::move(name)) {}
  std::string sound() const override { return "woof"; }
};

class Cat : public Animal {
 public:
  explicit Cat(std::string name) : Animal(std::move(name)) {}
  std::string sound() const override { return "meow"; }
};

// A Cat with a custom meow, showing further derivation.
class LoudCat : public Cat {
 public:
  explicit LoudCat(std::string name) : Cat(std::move(name)) {}
  std::string sound() const override { return "MEOW"; }
};

// ── Protected access: shared implementation detail, not public API ────────────
class Counter {
 protected:
  int value_ = 0;
 public:
  int get() const { return value_; }
};

class ResettableCounter : public Counter {
 public:
  void increment() { ++value_; }   // can touch value_ because it's protected
  void reset()     { value_ = 0; }
};

// ── override / final keywords ─────────────────────────────────────────────────
// 'override' — compile-error if the base has no matching virtual. Prevents typos.
// 'final'    — prevents further overriding (Dog above) or subclassing.
struct Base { virtual int value() const { return 1; } virtual ~Base() = default; };
struct Mid   : Base { int value() const override { return 2; } };
struct Leaf  : Mid  { int value() const override final { return 3; } };
// struct TooFar : Leaf { int value() const override { return 4; } };  // won't compile

}  // namespace cppadt::oop
#endif  // CPP_ADT_OOP_ENCAPSULATION_HPP
