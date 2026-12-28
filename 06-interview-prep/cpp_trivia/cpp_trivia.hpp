#ifndef CPP_ADT_CPP_TRIVIA_HPP
#define CPP_ADT_CPP_TRIVIA_HPP

#include <algorithm>
#include <cstring>
#include <memory>
#include <string>
#include <utility>
#include <vector>

// Compilable demonstrations of C++ language idioms that are frequently probed
// in interviews. Each class serves as both a reference and a test fixture.
namespace cppadt::trivia {

// ── RAII ─────────────────────────────────────────────────────────────────────
// Acquire on construction, release unconditionally on destruction. The flag
// lets tests verify the destructor ran even if an exception was thrown.
class ScopedResource {
 public:
  explicit ScopedResource(bool& released) : released_(released) {}
  ~ScopedResource() { released_ = true; }
  ScopedResource(const ScopedResource&) = delete;
  ScopedResource& operator=(const ScopedResource&) = delete;

 private:
  bool& released_;
};

// ── Rule of 5 ────────────────────────────────────────────────────────────────
// A class that owns heap memory must define all five special members.
// Omitting any one leads to double-free (missing destructor definition from
// compiler-generated copy), use-after-free (shallow copy), or resource leak.
class DeepString {
 public:
  explicit DeepString(const char* s = "") : len_(std::strlen(s)) {
    data_ = new char[len_ + 1];
    std::memcpy(data_, s, len_ + 1);
  }

  ~DeepString() { delete[] data_; }

  DeepString(const DeepString& o) : len_(o.len_) {
    data_ = new char[len_ + 1];
    std::memcpy(data_, o.data_, len_ + 1);
  }

  DeepString(DeepString&& o) noexcept : data_(o.data_), len_(o.len_) {
    o.data_ = nullptr;
    o.len_ = 0;
  }

  DeepString& operator=(const DeepString& o) {
    if (this != &o) {
      DeepString copy(o);
      std::swap(data_, copy.data_);
      std::swap(len_, copy.len_);
    }
    return *this;
  }

  DeepString& operator=(DeepString&& o) noexcept {
    if (this != &o) {
      delete[] data_;
      data_ = o.data_;
      len_ = o.len_;
      o.data_ = nullptr;
      o.len_ = 0;
    }
    return *this;
  }

  const char* c_str() const { return data_ ? data_ : ""; }
  std::size_t size() const { return len_; }

 private:
  char* data_;
  std::size_t len_;
};

// ── Move semantics ────────────────────────────────────────────────────────────
// Counts copies and moves so tests can prove that push_back(rvalue) moves
// rather than copies and that emplace_back constructs in place.
struct MoveTracker {
  static inline int copies = 0;
  static inline int moves = 0;
  static void reset() { copies = 0; moves = 0; }

  MoveTracker() = default;
  MoveTracker(const MoveTracker&) { ++copies; }
  MoveTracker(MoveTracker&&) noexcept { ++moves; }
  MoveTracker& operator=(const MoveTracker&) { ++copies; return *this; }
  MoveTracker& operator=(MoveTracker&&) noexcept { ++moves; return *this; }
};

// ── Virtual dispatch & virtual destructor ─────────────────────────────────────
// Without `virtual ~Base()`, deleting a Derived through a Base* is UB (the
// Derived destructor is never called). The flag lets a test verify correctness.
struct ShapeBase {
  bool& destroyed;
  explicit ShapeBase(bool& d) : destroyed(d) {}
  virtual ~ShapeBase() { destroyed = true; }
  virtual double area() const = 0;
};

struct Circle : ShapeBase {
  double radius;
  Circle(bool& d, double r) : ShapeBase(d), radius(r) {}
  double area() const override { return 3.14159265358979 * radius * radius; }
};

// ── Object slicing ────────────────────────────────────────────────────────────
// Assigning a derived value to a base VARIABLE (not pointer/reference) silently
// truncates the derived part. Using a base reference preserves identity.
struct Animal {
  virtual std::string sound() const { return "..."; }
  virtual ~Animal() = default;
};
struct Dog : Animal {
  std::string sound() const override { return "woof"; }
};

}  // namespace cppadt::trivia
#endif  // CPP_ADT_CPP_TRIVIA_HPP
