#ifndef CPP_ADT_FUNDAMENTALS_SMART_POINTERS_HPP
#define CPP_ADT_FUNDAMENTALS_SMART_POINTERS_HPP

#include <memory>
#include <stdexcept>
#include <string>
#include <utility>

// Ownership semantics with smart pointers:
//   unique_ptr — exclusive ownership; non-copyable, movable; O(1) overhead.
//   shared_ptr — shared ownership via reference counting; copyable and movable.
//   weak_ptr   — non-owning observer; does NOT keep the object alive; breaks cycles.
namespace cppadt::fundamentals {

// Tracks its own destruction so tests can verify when the resource is freed.
struct TrackedResource {
  std::string name;
  bool& destroyed;
  TrackedResource(std::string n, bool& d) : name(std::move(n)), destroyed(d) {}
  ~TrackedResource() { destroyed = true; }
};

// Factory returning exclusive ownership.
inline std::unique_ptr<TrackedResource> make_unique_resource(const std::string& name,
                                                              bool& d) {
  return std::make_unique<TrackedResource>(name, d);
}

// Shared pointer utility: returns the current reference count.
template <typename T>
long use_count(const std::shared_ptr<T>& p) {
  return p.use_count();
}

// Demonstrates the classic weak_ptr cycle-breaking pattern.
// Two nodes that reference each other would leak with shared_ptr/shared_ptr,
// but survive correctly with shared_ptr/weak_ptr.
struct Node {
  std::string value;
  std::shared_ptr<Node> strong_next;   // owning link
  std::weak_ptr<Node> weak_back;       // non-owning back reference
  explicit Node(std::string v) : value(std::move(v)) {}
};

}  // namespace cppadt::fundamentals
#endif  // CPP_ADT_FUNDAMENTALS_SMART_POINTERS_HPP
