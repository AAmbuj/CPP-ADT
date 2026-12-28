#include "operator_overloading.hpp"

#include <cmath>
#include <sstream>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::oop;

// ── Vector2D arithmetic operators ─────────────────────────────────────────────
TEST(Operators, AdditionAndSubtraction) {
  Vector2D a{1, 2}, b{3, 4};
  EXPECT_EQ(a + b, (Vector2D{4, 6}));
  EXPECT_EQ(b - a, (Vector2D{2, 2}));
}
TEST(Operators, ScalarMultiplicationCommutes) {
  Vector2D v{1, 2};
  EXPECT_EQ(v * 3.0, (Vector2D{3, 6}));
  EXPECT_EQ(3.0 * v, v * 3.0);  // commutative via friend operator
}
TEST(Operators, UnaryNegation) {
  Vector2D v{1, -2};
  EXPECT_EQ(-v, (Vector2D{-1, 2}));
}
TEST(Operators, InPlaceModifiesAndReturnsRef) {
  Vector2D v{1, 2};
  Vector2D& ref = (v += Vector2D{3, 4});
  EXPECT_EQ(v, (Vector2D{4, 6}));
  EXPECT_EQ(&ref, &v);  // returns *this
}
TEST(Operators, EqualityAndInequality) {
  EXPECT_EQ(Vector2D(1, 2), Vector2D(1, 2));
  EXPECT_NE(Vector2D(1, 2), Vector2D(1, 3));
}
TEST(Operators, DotProductAndMagnitude) {
  Vector2D a{3, 4};
  EXPECT_DOUBLE_EQ(a.magnitude(), 5.0);
  EXPECT_DOUBLE_EQ(a.dot({1, 0}), 3.0);
}
TEST(Operators, StreamOutput) {
  std::ostringstream ss;
  ss << Vector2D{1.0, 2.0};
  EXPECT_EQ(ss.str(), "(1,2)");
}

// ── Composition: Car HAS-A Engine ─────────────────────────────────────────────
TEST(Composition, CarDelegatesToEngine) {
  Car car("Mustang", 450);
  EXPECT_FALSE(car.is_running());
  car.start();
  EXPECT_TRUE(car.is_running());
  EXPECT_EQ(car.horsepower(), 450);
  EXPECT_EQ(car.model(), "Mustang");
  car.stop();
  EXPECT_FALSE(car.is_running());
}

// ── Multiple inheritance without diamond ─────────────────────────────────────
TEST(MultipleInheritance, DuckCanFlyAndSwim) {
  Duck d;
  Flyable& f = d;
  Swimmable& s = d;
  EXPECT_EQ(f.fly(), "duck flying");
  EXPECT_EQ(s.swim(), "duck swimming");
}

// ── Diamond problem: virtual inheritance gives one shared base ───────────────
TEST(VirtualInheritance, MuleHasSingleNameField) {
  Mule m("Bessie");
  // Without virtual inheritance, m.name would be ambiguous.
  // With it, there is exactly one DAnimal sub-object.
  EXPECT_EQ(m.name, "Bessie");
}
TEST(VirtualInheritance, MuleOverridesMove) {
  Mule m("Bessie");
  Walker& w = m;
  EXPECT_EQ(w.move(), "walks and swims");  // dynamic dispatch to Mule::move()
}
TEST(VirtualInheritance, WalkerAndSwimmerShareOneDAnimal) {
  Mule m("X");
  // Both base slices point to the SAME DAnimal name.
  Walker& walker_view = m;
  Swimmer2& swim_view = m;
  walker_view.name = "Y";
  EXPECT_EQ(swim_view.name, "Y");  // same object — virtual base is shared
}

}  // namespace
