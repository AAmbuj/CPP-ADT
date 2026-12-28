#ifndef CPP_ADT_OOP_POLYMORPHISM_HPP
#define CPP_ADT_OOP_POLYMORPHISM_HPP

#include <cmath>
#include <memory>
#include <string>
#include <typeinfo>
#include <vector>

// OOP Pillar 3 — Polymorphism: the same interface, different behaviours.
//
// Runtime polymorphism (virtual dispatch): the vtable maps a virtual call
// through a base pointer to the correct derived implementation at runtime.
//
// Key rules:
//   - A class with any pure virtual (= 0) is abstract; it cannot be instantiated.
//   - Always declare the destructor virtual in a polymorphic base class.
//   - dynamic_cast<D*>(b) gives null if the object is not actually a D.
//   - dynamic_cast<D&>(b) throws std::bad_cast on failure.
//   - typeid(*ptr) returns the DYNAMIC type (requires at least one virtual).
namespace cppadt::oop {

// ── Abstract interface (pure virtual) ────────────────────────────────────────
struct Shape {
  virtual ~Shape() = default;
  virtual double area() const = 0;
  virtual double perimeter() const = 0;
  virtual std::string kind() const = 0;
  // Non-virtual utility built on the interface: no duplication in derived classes.
  bool larger_than(const Shape& other) const { return area() > other.area(); }
};

struct Circle : Shape {
  double radius;
  explicit Circle(double r) : radius(r) {}
  double area() const override { return M_PI * radius * radius; }
  double perimeter() const override { return 2.0 * M_PI * radius; }
  std::string kind() const override { return "Circle"; }
};

struct Rectangle : Shape {
  double w, h;
  Rectangle(double w, double h) : w(w), h(h) {}
  double area() const override { return w * h; }
  double perimeter() const override { return 2.0 * (w + h); }
  std::string kind() const override { return "Rectangle"; }
};

// ── Multiple interfaces (pure-virtual mixin pattern) ─────────────────────────
struct Printable {
  virtual std::string to_string() const = 0;
  virtual ~Printable() = default;
};

struct PrintableCircle : Circle, Printable {
  explicit PrintableCircle(double r) : Circle(r) {}
  std::string to_string() const override {
    return "Circle(r=" + std::to_string(radius) + ")";
  }
};

// ── Covariant return types ────────────────────────────────────────────────────
// A derived override may return a pointer/reference to a MORE-DERIVED type.
struct Node {
  virtual Node* clone() const { return new Node(*this); }
  virtual ~Node() = default;
  int value = 0;
};
struct SpecialNode : Node {
  // Returns SpecialNode* (covariant with Node*) — more specific, same vtable slot.
  SpecialNode* clone() const override { return new SpecialNode(*this); }
  int extra = 0;
};

// ── dynamic_cast and RTTI ─────────────────────────────────────────────────────
// Returns the total area of all Circle objects in the collection. O(n).
inline double sum_circle_areas(const std::vector<std::unique_ptr<Shape>>& shapes) {
  double total = 0.0;
  for (const auto& s : shapes) {
    if (const auto* c = dynamic_cast<const Circle*>(s.get())) total += c->area();
  }
  return total;
}

// Returns the dynamic (runtime) type name of any polymorphic object.
template <typename T>
std::string dynamic_type_name(const T& obj) {
  return typeid(obj).name();  // implementation-defined string; good for equality checks
}

}  // namespace cppadt::oop
#endif  // CPP_ADT_OOP_POLYMORPHISM_HPP
