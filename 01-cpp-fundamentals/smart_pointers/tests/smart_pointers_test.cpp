#include "smart_pointers.hpp"

#include <memory>
#include <type_traits>

#include <gtest/gtest.h>

namespace {

using namespace cppadt::fundamentals;

// ── unique_ptr: exclusive ownership ──────────────────────────────────────────
TEST(UniquePtr, NonCopyable) {
  EXPECT_FALSE((std::is_copy_constructible_v<std::unique_ptr<int>>));
  EXPECT_TRUE ((std::is_move_constructible_v<std::unique_ptr<int>>));
}
TEST(UniquePtr, OwnsAndDestroys) {
  bool destroyed = false;
  {
    auto p = make_unique_resource("res", destroyed);
    EXPECT_NE(p.get(), nullptr);
    EXPECT_EQ(p->name, "res");
    EXPECT_FALSE(destroyed);
  }  // p leaves scope → destructor runs
  EXPECT_TRUE(destroyed);
}
TEST(UniquePtr, MoveTransfersOwnership) {
  bool destroyed = false;
  auto a = make_unique_resource("r", destroyed);
  auto b = std::move(a);
  EXPECT_EQ(a.get(), nullptr);  // a no longer owns anything
  EXPECT_EQ(b->name, "r");
  EXPECT_FALSE(destroyed);     // b still alive
}
TEST(UniquePtr, ResetReleasesEarly) {
  bool destroyed = false;
  auto p = make_unique_resource("r", destroyed);
  p.reset();
  EXPECT_TRUE(destroyed);
  EXPECT_EQ(p.get(), nullptr);
}

// ── shared_ptr: reference counting ──────────────────────────────────────────
TEST(SharedPtr, RefCountIncreasesOnCopy) {
  bool destroyed = false;
  auto a = std::make_shared<TrackedResource>("s", destroyed);
  EXPECT_EQ(use_count(a), 1L);
  {
    auto b = a;
    EXPECT_EQ(use_count(a), 2L);
    EXPECT_FALSE(destroyed);
  }  // b destroyed, count drops to 1
  EXPECT_EQ(use_count(a), 1L);
  EXPECT_FALSE(destroyed);
}
TEST(SharedPtr, DestroyedWhenLastOwnerGone) {
  bool destroyed = false;
  {
    auto a = std::make_shared<TrackedResource>("s", destroyed);
    auto b = a;  // count = 2
    // both a and b leave scope
  }
  EXPECT_TRUE(destroyed);
}

// ── weak_ptr: non-owning observation ────────────────────────────────────────
TEST(WeakPtr, DoesNotExtendLifetime) {
  bool destroyed = false;
  std::weak_ptr<TrackedResource> weak;
  {
    auto shared = std::make_shared<TrackedResource>("w", destroyed);
    weak = shared;
    EXPECT_FALSE(weak.expired());
  }  // shared is destroyed; weak no longer keeps it alive
  EXPECT_TRUE(weak.expired());
  EXPECT_TRUE(destroyed);
}
TEST(WeakPtr, LockReturnsNullptrWhenExpired) {
  bool destroyed = false;
  std::weak_ptr<TrackedResource> weak;
  {
    auto shared = std::make_shared<TrackedResource>("w", destroyed);
    weak = shared;
  }
  EXPECT_EQ(weak.lock().get(), nullptr);
}

// ── Cycle with weak_ptr ───────────────────────────────────────────────────────
TEST(WeakPtr, BreaksCycleForCleanup) {
  // With shared_ptr<→>shared_ptr, ref-count would stay at 1 forever (memory leak).
  // With shared_ptr<→>weak_ptr for the back link, both nodes are freed.
  auto a = std::make_shared<Node>("A");
  auto b = std::make_shared<Node>("B");
  a->strong_next = b;   // A owns B
  b->weak_back = a;     // B observes A without owning it
  std::weak_ptr<Node> wa = a, wb = b;
  a.reset();
  b.reset();
  // Both should be freed because no shared_ptr cycle exists.
  EXPECT_TRUE(wa.expired());
  EXPECT_TRUE(wb.expired());
}

}  // namespace
