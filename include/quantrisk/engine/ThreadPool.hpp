#pragma once

#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <cstddef>
#include <functional>

namespace quantrisk
{
  class ThreadPool
  {
    private:
      std::vector<std::thread> threads_;
      std::queue<std::function<void()>> tasks_;
      std::mutex mutex_;
      std::condition_variable taskAvailable_;
      std::condition_variable allDone_;
      bool stop_ = false;
      std::size_t unfinishedTasks_ = 0;
      void workerLoop();

    public:
      explicit ThreadPool(std::size_t numThreads = std::thread::hardware_concurrency());

      ~ThreadPool();

      void submit(std::function<void()> task);
      void wait();
      
      std::size_t size() const;

      ThreadPool(const ThreadPool&) = delete;
      ThreadPool& operator=(const ThreadPool&) = delete;
  };
}

