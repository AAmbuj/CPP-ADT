#include "RateLimiter.hpp"

#include <gtest/gtest.h>

namespace {

using cppadt::lld::TokenBucketRateLimiter;

TEST(RateLimiter, BurstAllowedUpToCapacity) {
  // capacity=3 tokens, rate=1/s; all three burst requests at t=0 should pass.
  TokenBucketRateLimiter rl(3.0, 1.0);
  EXPECT_TRUE(rl.allow_request(0.0));
  EXPECT_TRUE(rl.allow_request(0.0));
  EXPECT_TRUE(rl.allow_request(0.0));
  EXPECT_FALSE(rl.allow_request(0.0));  // bucket empty
}

TEST(RateLimiter, RefillsOverTime) {
  TokenBucketRateLimiter rl(2.0, 1.0);  // 1 token/second
  rl.allow_request(0.0);
  rl.allow_request(0.0);
  EXPECT_FALSE(rl.allow_request(0.0));  // empty at t=0
  EXPECT_TRUE(rl.allow_request(1.0));   // 1 token refilled by t=1
  EXPECT_FALSE(rl.allow_request(1.0));  // empty again
  EXPECT_TRUE(rl.allow_request(3.0));   // 2 tokens by t=3, use one
  EXPECT_TRUE(rl.allow_request(3.0));   // use second token
  EXPECT_FALSE(rl.allow_request(3.0));  // empty
}

TEST(RateLimiter, TokensDoNotExceedCapacity) {
  TokenBucketRateLimiter rl(2.0, 1.0);
  rl.allow_request(0.0);  // consume one token: 1 left
  rl.allow_request(100.0); // 100s pass but tokens capped at capacity=2
  EXPECT_NEAR(rl.tokens(), 2.0 - 1.0, 1e-9);  // used one in this call, 1 left? No wait...

  // After allow(100), tokens = min(2, 1 + 100*1) - 1 = min(2,101) - 1 = 2 - 1 = 1.
  EXPECT_NEAR(rl.tokens(), 1.0, 1e-9);
}

}  // namespace
