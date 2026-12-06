#include <gtest/gtest.h>

#include <quantrisk/engine/ThreadPool.hpp>

#include <atomic>
#include <cstddef>
#include <stdexcept>
#include <vector>

using namespace quantrisk;

TEST(ThreadPool, RejectsZeroThreads)
{
  EXPECT_THROW(ThreadPool(0), std::invalid_argument);
  EXPECT_EQ(ThreadPool(3).size(), 3u);
}

TEST(ThreadPool, RunsEveryTaskBeforeWaitReturns)
{
  // Each task writes only its own slot, so no lock is needed (Part 3 of the demo)
  ThreadPool pool(4);
  std::vector<int> results(1000, 0);

  for (std::size_t i = 0; i < results.size(); ++i)
  {
    pool.submit([&results, i] { results[i] = static_cast<int>(i * i); });
  }
  pool.wait();

  for (std::size_t i = 0; i < results.size(); ++i)
  {
    EXPECT_EQ(results[i], static_cast<int>(i * i));
  }
}

TEST(ThreadPool, CanBeReusedAfterWait)
{
  ThreadPool pool(2);
  std::atomic<int> count{0};

  for (int i = 0; i < 100; ++i) pool.submit([&count] { ++count; });
  pool.wait();
  EXPECT_EQ(count.load(), 100);

  for (int i = 0; i < 50; ++i) pool.submit([&count] { ++count; });
  pool.wait();
  EXPECT_EQ(count.load(), 150);
}

TEST(ThreadPool, DestructorFinishesQueuedTasks)
{
  // Tasks already submitted are completed before the pool shuts down
  std::atomic<int> count{0};
  {
    ThreadPool pool(2);
    for (int i = 0; i < 200; ++i) pool.submit([&count] { ++count; });
  }  // destructor runs here, without calling wait()
  EXPECT_EQ(count.load(), 200);
}