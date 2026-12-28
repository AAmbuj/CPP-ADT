#ifndef CPP_ADT_LLD_SINGLETON_HPP
#define CPP_ADT_LLD_SINGLETON_HPP

namespace cppadt::lld {

// Meyers' Singleton: the function-local static is constructed exactly once
// on first call and destroyed at program exit. Thread-safe since C++11
// (the standard guarantees concurrent initialisation is safe).
class Singleton {
 public:
  static Singleton& instance() {
    static Singleton inst;
    return inst;
  }
  Singleton(const Singleton&) = delete;
  Singleton& operator=(const Singleton&) = delete;

  void increment() { ++count_; }
  int count() const { return count_; }
  void reset() { count_ = 0; }

 private:
  Singleton() = default;
  int count_ = 0;
};

}  // namespace cppadt::lld
#endif  // CPP_ADT_LLD_SINGLETON_HPP
