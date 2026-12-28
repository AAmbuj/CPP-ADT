#ifndef CPP_ADT_ADVANCED_CRTP_HPP
#define CPP_ADT_ADVANCED_CRTP_HPP

#include <memory>

// Curiously Recurring Template Pattern (CRTP): a base class templated on its
// derived class. Enables static polymorphism — virtual-dispatch semantics at
// zero runtime cost — and mixing in reusable interface code.
//
// Three canonical uses demonstrated here:
//   Comparable<D>  — derive all six comparison operators from operator< alone.
//   Countable<D>   — track live instance counts per derived type.
//   Cloneable<D>   — auto-generate virtual clone() from the copy constructor.
namespace cppadt::advanced {

// ── Comparable<Derived> ───────────────────────────────────────────────────────
// Derived only needs `bool operator<(const Derived&) const`.
// All five other operators are generated here without virtual dispatch.
template <typename Derived>
struct Comparable {
  bool operator==(const Derived& o) const {
    const Derived& self = static_cast<const Derived&>(*this);
    return !(self < o) && !(o < self);
  }
  bool operator!=(const Derived& o) const { return !(*this == o); }
  bool operator>(const Derived& o) const {
    return o < static_cast<const Derived&>(*this);
  }
  bool operator<=(const Derived& o) const {
    return !(o < static_cast<const Derived&>(*this));
  }
  bool operator>=(const Derived& o) const {
    return !(static_cast<const Derived&>(*this) < o);
  }
};

// ── Countable<Derived> ────────────────────────────────────────────────────────
// Each distinct Derived type gets its own counter (different template instantiation).
template <typename Derived>
class Countable {
 public:
  Countable() { ++count_; }
  Countable(const Countable&) noexcept { ++count_; }
  Countable(Countable&&) noexcept { ++count_; }
  ~Countable() { --count_; }
  static int count() { return count_; }
  static void reset() { count_ = 0; }  // for isolated test cases

 private:
  static inline int count_ = 0;
};

// ── Cloneable<Derived> ────────────────────────────────────────────────────────
// Base class that auto-provides a virtual clone() using the derived copy ctor.
// Derived class gets clone() "for free" as long as it is CopyConstructible.
template <typename Derived>
struct Cloneable {
  virtual std::unique_ptr<Derived> clone() const {
    return std::make_unique<Derived>(static_cast<const Derived&>(*this));
  }
  virtual ~Cloneable() = default;
};

}  // namespace cppadt::advanced
#endif  // CPP_ADT_ADVANCED_CRTP_HPP
