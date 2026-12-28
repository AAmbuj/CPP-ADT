#include "Queue.hpp"

#include <gtest/gtest.h>

namespace {

using cppadt::Queue;

TEST(Queue, DefaultIsEmpty) {
  Queue<int> q;
  EXPECT_TRUE(q.empty());
  EXPECT_EQ(q.size(), 0u);
}

TEST(Queue, EnqueueDequeueIsFifo) {
  Queue<int> q;
  q.enqueue(1);
  q.enqueue(2);
  q.enqueue(3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);
  q.dequeue();
  EXPECT_EQ(q.front(), 2);
  q.dequeue();
  EXPECT_EQ(q.front(), 3);
  EXPECT_EQ(q.size(), 1u);
}

TEST(Queue, DequeueOnEmptyThrows) {
  Queue<int> q;
  EXPECT_THROW(q.dequeue(), std::out_of_range);
}

TEST(Queue, InterleavedEnqueueDequeue) {
  Queue<int> q;
  q.enqueue(1);
  q.enqueue(2);
  q.dequeue();
  q.enqueue(3);
  EXPECT_EQ(q.front(), 2);
  q.dequeue();
  EXPECT_EQ(q.front(), 3);
  EXPECT_EQ(q.size(), 1u);
}

}  // namespace
