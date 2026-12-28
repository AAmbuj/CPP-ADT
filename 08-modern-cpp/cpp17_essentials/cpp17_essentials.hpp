#ifndef CPP_ADT_MODERN_CPP17_ESSENTIALS_HPP
#define CPP_ADT_MODERN_CPP17_ESSENTIALS_HPP

#include <type_traits>
#include <utility>
#include <vector>

// C++17 essentials that every expert must know:
//
// 1. Copy elision / RVO / NRVO:
//    C++17 mandates copy elision for prvalues (returned temporaries).  The
//    object is constructed directly in the caller's storage — zero copies or
//    moves.  NRVO (named variables) is a permitted optimisation but not
//    guaranteed; GCC and Clang always apply it in practice.
//
// 2. noexcept specifier:
//    Tells callers (and the standard library) that this function will not
//    throw.  std::vector moves elements on reallocate ONLY if the move is
//    noexcept — otherwise it copies to preserve the strong exception guarantee.
//    Conditional form: noexcept(expr) — evaluates to bool at compile time.
//
// 3. Attributes:
//    [[nodiscard]]     — warn if return value is discarded (e.g. error codes).
//    [[maybe_unused]]  — suppress "unused" warnings for intentionally unused names.
//    [[likely]]        — hint that a branch is the common case.
//    [[unlikely]]      — hint that a branch is rare.
//    [[fallthrough]]   — silence warning in a switch case that intentionally falls.
//
// 4. inline variables (C++17):
//    A variable marked inline can be defined in multiple TUs; the linker keeps
//    one copy.  Enables header-only static member definitions without a .cpp file.
namespace cppadt::modern {

// ── Copy elision probe: counts copy/move operations ──────────────────────────
struct ElisionTracker {
  static inline int copies = 0;
  static inline int moves  = 0;
  static void reset() { copies = 0; moves = 0; }

  ElisionTracker() = default;
  ElisionTracker(const ElisionTracker&) { ++copies; }
  ElisionTracker(ElisionTracker&&) noexcept { ++moves; }
  ElisionTracker& operator=(const ElisionTracker&) { ++copies; return *this; }
  ElisionTracker& operator=(ElisionTracker&&) noexcept { ++moves; return *this; }
};

// Mandatory copy elision (prvalue): C++17 guarantees zero copies/moves.
// The temporary is constructed directly in the return slot.
inline ElisionTracker make_tracker_prvalue() {
  return ElisionTracker{};  // prvalue — mandatory copy elision
}

// NRVO candidate (named variable): optimised in practice but not guaranteed.
inline ElisionTracker make_tracker_nrvo() {
  ElisionTracker t;
  return t;  // NRVO: most compilers elide the move
}

// ── noexcept specifier ────────────────────────────────────────────────────────

// A noexcept function terminates the program (std::terminate) if it throws.
// The swap idiom MUST be noexcept for the strong exception guarantee to hold.
inline void safe_swap_int(int& a, int& b) noexcept {
  int tmp = a; a = b; b = tmp;
}

// Conditional noexcept: the function is noexcept iff T's move is noexcept.
// std::vector uses exactly this pattern to decide whether to move or copy.
template <typename T>
void transfer(T& dst, T& src) noexcept(std::is_nothrow_move_assignable_v<T>) {
  dst = std::move(src);
}

// Demonstrate the vector reallocate strategy:
// If move is noexcept → vector moves during realloc (fast).
// If move might throw → vector copies to maintain the strong exception guarantee.
struct NoexceptMovable {
  int val;
  explicit NoexceptMovable(int v) : val(v) {}
  NoexceptMovable(NoexceptMovable&&) noexcept = default;
  NoexceptMovable(const NoexceptMovable&) { ++copies; }
  static inline int copies = 0;
};
struct ThrowingMovable {
  int val;
  explicit ThrowingMovable(int v) : val(v) {}
  // noexcept(false) is explicit: int's default move would be noexcept implicitly.
  ThrowingMovable(ThrowingMovable&& o) noexcept(false) : val(o.val) {}
  ThrowingMovable(const ThrowingMovable&) { ++copies; }
  static inline int copies = 0;
};

// ── [[nodiscard]] ─────────────────────────────────────────────────────────────
// Callers SHOULD use the return value; ignoring it is almost always a bug.
[[nodiscard]] inline int safe_divide(int a, int b) {
  if (b == 0) return -1;
  return a / b;
}
// The annotation propagates: a nodiscard type signals intent even more strongly.
struct [[nodiscard]] ErrorCode {
  int code;
  bool ok() const { return code == 0; }
};
inline ErrorCode do_operation(bool succeed) {
  return ErrorCode{succeed ? 0 : -1};
}

// ── [[maybe_unused]] ──────────────────────────────────────────────────────────
// Suppress "unused variable" warnings for intentionally unused parameters
// (e.g. only used in debug builds, or in a pure virtual override stub).
inline int compute([[maybe_unused]] int debug_id, int value) {
  return value * 2;
}

// ── inline variables (C++17) ──────────────────────────────────────────────────
// Before C++17: static members had to be defined in exactly one .cpp.
// C++17: inline definition in the header is the canonical, ODR-safe approach.
struct Config {
  inline static const int MAX_CONNECTIONS = 100;
  inline static const double TIMEOUT_S    = 30.0;
};

}  // namespace cppadt::modern
#endif  // CPP_ADT_MODERN_CPP17_ESSENTIALS_HPP
