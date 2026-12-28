#ifndef CPP_ADT_ADVANCED_TYPE_ERASURE_HPP
#define CPP_ADT_ADVANCED_TYPE_ERASURE_HPP

#include <memory>
#include <utility>

// Type erasure: store objects of different types behind a uniform interface
// WITHOUT a predefined class hierarchy.
//
// Pattern (same as std::function, std::any):
//   1. Concept  — internal abstract base class defining the interface.
//   2. Model<F> — concrete template class wrapping any callable F.
//   3. Wrapper  — public class holding a unique_ptr<Concept>.
//
// Benefits over virtual inheritance: the stored type is fully decoupled.
// Callers interact only with the wrapper's public API.
namespace cppadt::advanced {

// ── AnyCallable<Ret(Args...)> — a move-only std::function-like wrapper ────────
template <typename Sig>
class AnyCallable;  // primary template declared but not defined

template <typename Ret, typename... Args>
class AnyCallable<Ret(Args...)> {
  struct Concept {
    virtual Ret call(Args...) = 0;
    virtual ~Concept() = default;
  };
  template <typename F>
  struct Model final : Concept {
    F f_;
    explicit Model(F f) : f_(std::move(f)) {}
    Ret call(Args... args) override { return f_(std::forward<Args>(args)...); }
  };

 public:
  AnyCallable() = default;

  template <typename F>
  AnyCallable(F f) : impl_(std::make_unique<Model<F>>(std::move(f))) {}  // NOLINT

  // Move-only: unique_ptr is not copyable.
  AnyCallable(AnyCallable&&) noexcept = default;
  AnyCallable& operator=(AnyCallable&&) noexcept = default;
  AnyCallable(const AnyCallable&) = delete;
  AnyCallable& operator=(const AnyCallable&) = delete;

  Ret operator()(Args... args) {
    return impl_->call(std::forward<Args>(args)...);
  }

  explicit operator bool() const noexcept { return impl_ != nullptr; }

 private:
  std::unique_ptr<Concept> impl_;
};

// ── TypeList<Ts...> — compile-time list of types ─────────────────────────────
// Useful for registering, iterating, and transforming sets of types at compile time.
template <typename... Ts>
struct TypeList {
  static constexpr std::size_t size = sizeof...(Ts);
};

// Get the type at position N (0-based).
template <std::size_t N, typename List>
struct TypeAt;

template <typename Head, typename... Tail>
struct TypeAt<0, TypeList<Head, Tail...>> {
  using type = Head;
};

template <std::size_t N, typename Head, typename... Tail>
struct TypeAt<N, TypeList<Head, Tail...>> : TypeAt<N - 1, TypeList<Tail...>> {};

template <std::size_t N, typename List>
using TypeAt_t = typename TypeAt<N, List>::type;

// Check whether type T appears anywhere in the list.
template <typename T, typename List>
struct TypeContains;

template <typename T>
struct TypeContains<T, TypeList<>> : std::false_type {};

template <typename T, typename Head, typename... Tail>
struct TypeContains<T, TypeList<Head, Tail...>>
    : std::conditional_t<std::is_same_v<T, Head>, std::true_type,
                          TypeContains<T, TypeList<Tail...>>> {};

template <typename T, typename List>
constexpr bool TypeContains_v = TypeContains<T, List>::value;

}  // namespace cppadt::advanced
#endif  // CPP_ADT_ADVANCED_TYPE_ERASURE_HPP
