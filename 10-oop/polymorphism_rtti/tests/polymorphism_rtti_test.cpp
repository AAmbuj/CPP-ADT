#include "polymorphism_rtti.hpp"

#include <cmath>
#include <memory>
#include <type_traits>
#include <typeinfo>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::oop;

// ── Abstract class cannot be instantiated ────────────────────────────────────
TEST(Polymorphism, ShapeIsAbstract) {
  EXPECT_TRUE(std::is_abstract_v<Shape>);
  EXPECT_FALSE(std::is_abstract_v<Circle>);
  EXPECT_FALSE(std::is_abstract_v<Rectangle>);
}

// ── Virtual dispatch through base pointer/reference ──────────────────────────
TEST(Polymorphism, CorrectMethodCalledThroughBasePtr) {
  std::unique_ptr<Shape> s1 = std::make_unique<Circle>(1.0);
  std::unique_ptr<Shape> s2 = std::make_unique<Rectangle>(3.0, 4.0);
  EXPECT_NEAR(s1->area(), M_PI, 1e-9);
  EXPECT_DOUBLE_EQ(s2->area(), 12.0);
  EXPECT_EQ(s1->kind(), "Circle");
  EXPECT_EQ(s2->kind(), "Rectangle");
}
TEST(Polymorphism, NonVirtualMethodUsesVirtualKernel) {
  Circle big(5.0), small(1.0);
  Shape& b = big;
  Shape& sm = small;
  EXPECT_TRUE(b.larger_than(sm));
  EXPECT_FALSE(sm.larger_than(b));
}

// ── Multiple interfaces ───────────────────────────────────────────────────────
TEST(Polymorphism, MultipleInterfaces) {
  PrintableCircle pc(3.0);
  Shape& as_shape = pc;
  Printable& as_printable = pc;
  EXPECT_NEAR(as_shape.area(), M_PI * 9.0, 1e-9);
  EXPECT_EQ(as_printable.to_string().substr(0, 6), "Circle");
}

// ── Covariant return type ─────────────────────────────────────────────────────
TEST(Polymorphism, CovariantClone) {
  SpecialNode sn;
  sn.value = 7; sn.extra = 99;
  // Called through SpecialNode* → returns SpecialNode* directly.
  std::unique_ptr<SpecialNode> copy(sn.clone());
  EXPECT_EQ(copy->value, 7);
  EXPECT_EQ(copy->extra, 99);
  // Called through Node* → returns Node* (covariant, same vtable slot).
  Node* base_ptr = &sn;
  std::unique_ptr<Node> base_copy(base_ptr->clone());
  EXPECT_EQ(base_copy->value, 7);
}

// ── dynamic_cast ──────────────────────────────────────────────────────────────
TEST(Polymorphism, DynamicCastSucceedsForCorrectType) {
  std::unique_ptr<Shape> c = std::make_unique<Circle>(2.0);
  const Circle* cp = dynamic_cast<const Circle*>(c.get());
  ASSERT_NE(cp, nullptr);
  EXPECT_DOUBLE_EQ(cp->radius, 2.0);
}
TEST(Polymorphism, DynamicCastReturnsNullForWrongType) {
  std::unique_ptr<Shape> r = std::make_unique<Rectangle>(3.0, 4.0);
  EXPECT_EQ(dynamic_cast<const Circle*>(r.get()), nullptr);
}
TEST(Polymorphism, SumCircleAreaSkipsOthers) {
  std::vector<std::unique_ptr<Shape>> shapes;
  shapes.push_back(std::make_unique<Circle>(1.0));
  shapes.push_back(std::make_unique<Rectangle>(2.0, 3.0));
  shapes.push_back(std::make_unique<Circle>(2.0));
  double expected = M_PI * (1.0 + 4.0);
  EXPECT_NEAR(sum_circle_areas(shapes), expected, 1e-9);
}

// ── typeid: RTTI for dynamic type ─────────────────────────────────────────────
TEST(Polymorphism, TypeidReturnsDynamicType) {
  Circle c(1.0);
  Rectangle r(2.0, 3.0);
  Shape& sc = c;
  Shape& sr = r;
  // typeid of the object through a reference gives the DYNAMIC (concrete) type.
  EXPECT_EQ(typeid(sc), typeid(Circle));
  EXPECT_EQ(typeid(sr), typeid(Rectangle));
  EXPECT_NE(typeid(sc), typeid(sr));
}
TEST(Polymorphism, TypeidStaticVsDynamic) {
  Circle c(1.0);
  Shape* ptr = &c;
  EXPECT_EQ(typeid(*ptr), typeid(Circle));  // dynamic (dereference → runtime type)
  EXPECT_NE(typeid(ptr),  typeid(Circle));  // static (pointer itself is Shape*)
}

}  // namespace
