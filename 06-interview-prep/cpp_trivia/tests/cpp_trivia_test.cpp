#include "cpp_trivia.hpp"

#include <string>
#include <type_traits>
#include <vector>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::trivia;

// ── RAII ──────────────────────────────────────────────────────────────────────
TEST(RAII, DestructorRunsOnScopeExit) {
  bool released = false;
  {
    ScopedResource r(released);
    EXPECT_FALSE(released);
  }
  EXPECT_TRUE(released);
}
TEST(RAII, DestructorRunsDuringUnwinding) {
  bool released = false;
  try {
    ScopedResource r(released);
    throw std::runtime_error("test");
  } catch (...) {}
  EXPECT_TRUE(released);  // RAII: destructor ran even during stack unwinding
}

// ── Rule of 5 ─────────────────────────────────────────────────────────────────
TEST(RuleOf5, CopyIsDeep) {
  DeepString a("hello");
  DeepString b = a;
  EXPECT_STREQ(b.c_str(), "hello");
  EXPECT_NE(a.c_str(), b.c_str());  // different heap allocations
}
TEST(RuleOf5, MoveTransfersOwnership) {
  DeepString a("hello");
  const char* original_ptr = a.c_str();
  DeepString b = std::move(a);
  EXPECT_STREQ(b.c_str(), "hello");
  EXPECT_EQ(b.c_str(), original_ptr);  // same buffer, no copy
  EXPECT_EQ(a.size(), 0u);             // source is emptied
}
TEST(RuleOf5, CopyAssignment) {
  DeepString a("foo"), b("bar");
  b = a;
  EXPECT_STREQ(b.c_str(), "foo");
  EXPECT_NE(a.c_str(), b.c_str());
}
TEST(RuleOf5, MoveAssignment) {
  DeepString a("foo"), b("bar");
  b = std::move(a);
  EXPECT_STREQ(b.c_str(), "foo");
  EXPECT_EQ(a.size(), 0u);
}
TEST(RuleOf5, SelfAssignmentSafe) {
  DeepString a("hello");
  // Route through a pointer so neither compiler warns about obvious self-assign.
  DeepString* p = &a;
  a = *p;
  EXPECT_STREQ(a.c_str(), "hello");
}

// ── Move semantics ────────────────────────────────────────────────────────────
TEST(MoveSemantics, PushBackRvalueMoves) {
  MoveTracker::reset();
  std::vector<MoveTracker> v;
  v.reserve(2);
  v.push_back(MoveTracker{});  // temporary → moved, not copied
  EXPECT_EQ(MoveTracker::moves, 1);
  EXPECT_EQ(MoveTracker::copies, 0);
}
TEST(MoveSemantics, EmplaceBackConstructsInPlace) {
  MoveTracker::reset();
  std::vector<MoveTracker> v;
  v.reserve(1);
  v.emplace_back();  // constructed directly in the vector storage
  EXPECT_EQ(MoveTracker::moves, 0);
  EXPECT_EQ(MoveTracker::copies, 0);
}
TEST(MoveSemantics, CopyLvalueIncrementsCopyCount) {
  MoveTracker::reset();
  MoveTracker mt;
  MoveTracker copy = mt;  // named variable → copy, not move
  (void)copy;
  EXPECT_EQ(MoveTracker::copies, 1);
  EXPECT_EQ(MoveTracker::moves, 0);
}

// ── Virtual dispatch & virtual destructor ────────────────────────────────────
TEST(VirtualDispatch, CorrectMethodCalledThroughBasePtr) {
  bool d = false;
  auto c = std::make_unique<Circle>(d, 1.0);
  EXPECT_NEAR(c->area(), 3.14159265, 1e-5);
}
TEST(VirtualDispatch, VirtualDestructorCalled) {
  bool destroyed = false;
  {
    std::unique_ptr<ShapeBase> p = std::make_unique<Circle>(destroyed, 2.0);
    EXPECT_FALSE(destroyed);
  }  // unique_ptr deletes through ShapeBase* — virtual ~ShapeBase ensures this is safe
  EXPECT_TRUE(destroyed);
}

// ── Object slicing ────────────────────────────────────────────────────────────
TEST(ObjectSlicing, SliceDropsDerivedPart) {
  Dog dog;
  Animal sliced = dog;       // copies only the Animal sub-object
  EXPECT_EQ(sliced.sound(), "...");  // Derived override is gone
}
TEST(ObjectSlicing, ReferencePreservesIdentity) {
  Dog dog;
  Animal& ref = dog;
  EXPECT_EQ(ref.sound(), "woof");  // virtual dispatch through reference is fine
}

}  // namespace
