#include "crtp.hpp"

#include <gtest/gtest.h>

namespace {

using namespace cppadt::advanced;

// ── Comparable ────────────────────────────────────────────────────────────────
struct Point : Comparable<Point> {
  int x, y;
  Point(int x, int y) : x(x), y(y) {}
  // Only operator< is needed; the six others come from CRTP.
  bool operator<(const Point& o) const {
    return x < o.x || (x == o.x && y < o.y);
  }
};

TEST(CRTP, ComparableDerivedOperators) {
  Point a{1, 2}, b{1, 3}, c{1, 2};
  EXPECT_TRUE(a < b);
  EXPECT_TRUE(b > a);
  EXPECT_TRUE(a == c);
  EXPECT_FALSE(a == b);
  EXPECT_TRUE(a != b);
  EXPECT_TRUE(a <= b);
  EXPECT_TRUE(a <= c);
  EXPECT_TRUE(b >= a);
}

// ── Countable ─────────────────────────────────────────────────────────────────
struct Widget : Countable<Widget> { int v; explicit Widget(int v) : v(v) {} };
struct Gadget : Countable<Gadget> {};  // separate counter from Widget

TEST(CRTP, CountableTracksLiveInstances) {
  Widget::reset();  // isolate from other tests
  EXPECT_EQ(Widget::count(), 0);
  {
    Widget w1(1);
    EXPECT_EQ(Widget::count(), 1);
    Widget w2(w1);  // copy
    EXPECT_EQ(Widget::count(), 2);
    Widget w3(std::move(w2));  // move
    EXPECT_EQ(Widget::count(), 3);
  }
  EXPECT_EQ(Widget::count(), 0);  // all destructed
}
TEST(CRTP, CountableSeparatePerType) {
  Widget::reset(); Gadget::reset();
  Widget w(1); Widget w2(2);
  Gadget g;
  EXPECT_EQ(Widget::count(), 2);
  EXPECT_EQ(Gadget::count(), 1);  // independent counter
}

// ── Cloneable ─────────────────────────────────────────────────────────────────
struct Animal : Cloneable<Animal> {
  std::string name;
  explicit Animal(std::string n) : name(std::move(n)) {}
};

TEST(CRTP, CloneableProducesDeepCopy) {
  Animal a("cat");
  auto b = a.clone();
  EXPECT_EQ(b->name, "cat");
  b->name = "dog";
  EXPECT_EQ(a.name, "cat");  // original unaffected
}

}  // namespace
