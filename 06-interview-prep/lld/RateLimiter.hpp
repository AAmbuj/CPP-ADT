#ifndef CPP_ADT_LLD_RATE_LIMITER_HPP
#define CPP_ADT_LLD_RATE_LIMITER_HPP

#include <algorithm>

namespace cppadt::lld {

// Token bucket rate limiter. Time is an explicit double (seconds) so tests
// are deterministic without touching a real clock.
// capacity: max burst size; rate: tokens refilled per second.
class TokenBucketRateLimiter {
 public:
  TokenBucketRateLimiter(double capacity, double rate)
      : capacity_(capacity), rate_(rate), tokens_(capacity), last_time_(0.0) {}

  // Returns true if the request is admitted (costs one token).
  bool allow_request(double now) {
    double elapsed = now - last_time_;
    tokens_ = std::min(capacity_, tokens_ + elapsed * rate_);
    last_time_ = now;
    if (tokens_ >= 1.0) {
      tokens_ -= 1.0;
      return true;
    }
    return false;
  }

  double tokens() const { return tokens_; }

 private:
  double capacity_;
  double rate_;
  double tokens_;
  double last_time_;
};

}  // namespace cppadt::lld
#endif  // CPP_ADT_LLD_RATE_LIMITER_HPP
