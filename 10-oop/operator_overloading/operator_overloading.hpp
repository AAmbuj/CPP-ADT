#ifndef CPP_ADT_OOP_OPERATOR_OVERLOADING_HPP
#define CPP_ADT_OOP_OPERATOR_OVERLOADING_HPP

#include <cmath>
#include <ostream>
#include <sstream>
#include <string>
#include <utility>

// Operator overloading, composition vs inheritance, multiple inheritance,
// and the diamond problem solved with virtual base classes.
//
// Operator overloading guidelines:
//   - Prefer non-member operators for symmetric operations (a+b == b+a).
//   - Make binary operators non-members; use member +=, -= as the primitive.
//   - Declare non-member operators as friends when they need private data.
//   - operator<< must be non-member (first arg is std::ostream&, not *this).
namespace cppadt::oop {

// ── Vector2D: arithmetic, comparison, stream operators ───────────────────────
class Vector2D {
 public:
  double x, y;
  constexpr Vector2D(double x = 0.0, double y = 0.0) : x(x), y(y) {}

  // In-place operators are members (modify *this).
  Vector2D& operator+=(const Vector2D& o) { x += o.x; y += o.y; return *this; }
  Vector2D& operator-=(const Vector2D& o) { x -= o.x; y -= o.y; return *this; }
  Vector2D& operator*=(double s)          { x *= s;   y *= s;   return *this; }

  // Unary negation.
  Vector2D operator-() const { return {-x, -y}; }

  // Binary operators defined in terms of the in-place versions (DRY).
  friend Vector2D operator+(Vector2D a, const Vector2D& b) { return a += b; }
  friend Vector2D operator-(Vector2D a, const Vector2D& b) { return a -= b; }
  friend Vector2D operator*(Vector2D v, double s)          { return v *= s; }
  friend Vector2D operator*(double s, Vector2D v)          { return v *= s; }  // commutative

  bool operator==(const Vector2D& o) const { return x == o.x && y == o.y; }
  bool operator!=(const Vector2D& o) const { return !(*this == o); }

  double dot(const Vector2D& o) const { return x * o.x + y * o.y; }
  double magnitude() const { return std::sqrt(x * x + y * y); }

  friend std::ostream& operator<<(std::ostream& os, const Vector2D& v) {
    return os << "(" << v.x << "," << v.y << ")";
  }
};

// ── Composition: Car HAS-A Engine — prefer over "Car IS-A Engine" ─────────────
class Engine {
 public:
  explicit Engine(int hp) : horsepower_(hp) {}
  void start()  { running_ = true; }
  void stop()   { running_ = false; }
  bool running()    const { return running_; }
  int  horsepower() const { return horsepower_; }

 private:
  int  horsepower_;
  bool running_ = false;
};

class Car {
 public:
  Car(std::string model, int hp) : model_(std::move(model)), engine_(hp) {}
  void start() { engine_.start(); }
  void stop()  { engine_.stop(); }
  bool is_running()  const { return engine_.running(); }
  int  horsepower()  const { return engine_.horsepower(); }
  const std::string& model() const { return model_; }

 private:
  std::string model_;
  Engine engine_;  // member = lifetime bound to Car; not publicly accessible
};

// ── Multiple inheritance: no diamond ─────────────────────────────────────────
struct Flyable  { virtual std::string fly()  const { return "flying"; }  virtual ~Flyable()  = default; };
struct Swimmable{ virtual std::string swim() const { return "swimming"; } virtual ~Swimmable() = default; };

struct Duck : Flyable, Swimmable {
  std::string fly()  const override { return "duck flying"; }
  std::string swim() const override { return "duck swimming"; }
};

// ── Diamond problem — solved with virtual inheritance ────────────────────────
//
//         Animal          ← shared single sub-object
//        /      \
//   Walker      Swimmer    ← both mark base as 'virtual'
//        \      /
//          Mule            ← one Animal sub-object, no ambiguity
struct DAnimal {
  std::string name;
  explicit DAnimal(std::string n) : name(std::move(n)) {}
  virtual ~DAnimal() = default;
};

struct Walker : virtual DAnimal {
  explicit Walker(std::string n) : DAnimal(std::move(n)) {}
  virtual std::string move() const { return "walks"; }
};

struct Swimmer2 : virtual DAnimal {
  explicit Swimmer2(std::string n) : DAnimal(std::move(n)) {}
  virtual std::string move() const { return "swims"; }
};

// Without 'virtual' above, Mule would have TWO DAnimal sub-objects and
// mule.name would be ambiguous. Virtual inheritance ensures ONE shared copy.
struct Mule : Walker, Swimmer2 {
  explicit Mule(std::string n) : DAnimal(std::move(n)), Walker(n), Swimmer2(n) {}
  std::string move() const override { return "walks and swims"; }
};

}  // namespace cppadt::oop
#endif  // CPP_ADT_OOP_OPERATOR_OVERLOADING_HPP
