#ifndef CPP_ADT_INTERVIEW_DESIGN_PATTERNS_HPP
#define CPP_ADT_INTERVIEW_DESIGN_PATTERNS_HPP

#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

// Four canonical OOD patterns expressed in modern C++.
// Each pattern solves a specific class of design problem:
//   Observer  — notify many dependents when one object changes (event system).
//   Factory   — create objects without naming their concrete class.
//   Strategy  — plug in interchangeable algorithms without subclassing.
//   Builder   — construct a complex object step by step with a fluent interface.
namespace cppadt::interview {

// ── Observer ─────────────────────────────────────────────────────────────────
// Subject stores a list of observers (callbacks). On change it notifies all.
// Modern C++: observers are std::function, so lambdas and free functions both work.
template <typename Event>
class Subject {
 public:
  using Handler = std::function<void(const Event&)>;

  int subscribe(Handler h) {
    int id = next_id_++;
    handlers_[id] = std::move(h);
    return id;  // token for later unsubscription
  }
  void unsubscribe(int id) { handlers_.erase(id); }
  void notify(const Event& e) const {
    for (const auto& [id, h] : handlers_) h(e);
  }

 private:
  std::unordered_map<int, Handler> handlers_;
  int next_id_ = 0;
};

// ── Factory ──────────────────────────────────────────────────────────────────
// Registry maps a string key to a creator function. Callers use the key;
// the factory decides which concrete type to instantiate. Open/closed principle:
// new types register themselves without touching existing factory code.
template <typename Base>
class Factory {
 public:
  using Creator = std::function<std::unique_ptr<Base>()>;

  void register_type(const std::string& key, Creator creator) {
    registry_[key] = std::move(creator);
  }
  std::unique_ptr<Base> create(const std::string& key) const {
    auto it = registry_.find(key);
    if (it == registry_.end()) return nullptr;
    return it->second();
  }
  bool has(const std::string& key) const { return registry_.count(key) > 0; }

 private:
  std::unordered_map<std::string, Creator> registry_;
};

// ── Strategy ─────────────────────────────────────────────────────────────────
// Algorithm is a first-class value (std::function). Swap it at runtime without
// changing the host class. Modern C++ makes a separate Strategy hierarchy unnecessary.
template <typename Input, typename Output>
class Processor {
 public:
  using Algorithm = std::function<Output(const Input&)>;

  explicit Processor(Algorithm algo) : algo_(std::move(algo)) {}
  void set_algorithm(Algorithm algo) { algo_ = std::move(algo); }
  Output process(const Input& in) const { return algo_(in); }

 private:
  Algorithm algo_;
};

// ── Builder ──────────────────────────────────────────────────────────────────
// Fluent interface: each setter returns *this so calls can be chained.
// build() produces the finished object; the builder is reset after each build.
struct Query {
  std::string table;
  std::string condition;
  std::vector<std::string> columns;
  int limit = 0;
};

class QueryBuilder {
 public:
  QueryBuilder& from(std::string table) {
    q_.table = std::move(table);
    return *this;
  }
  QueryBuilder& where(std::string cond) {
    q_.condition = std::move(cond);
    return *this;
  }
  QueryBuilder& select(std::initializer_list<std::string> cols) {
    q_.columns.assign(cols);
    return *this;
  }
  QueryBuilder& limit(int n) {
    q_.limit = n;
    return *this;
  }
  Query build() { return std::exchange(q_, {}); }

 private:
  Query q_;
};

}  // namespace cppadt::interview
#endif  // CPP_ADT_INTERVIEW_DESIGN_PATTERNS_HPP
