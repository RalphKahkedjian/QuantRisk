#include <quantrisk/engine/ThreadPool.hpp>
#include <stdexcept>

namespace quantrisk
{
  ThreadPool::ThreadPool(std::size_t numThreads) {
    if (numThreads == 0) {
      throw std::invalid_argument("Number of threads must be greater than 0");
    }

    threads_.reserve(numThreads);
    for (std::size_t i = 0; i < numThreads; i++) {
      threads_.emplace_back([this] {
        workerLoop();
      });
    }
  }

  void ThreadPool::workerLoop() {
    while(true) {
      std::function<void()> task; 
        {
          std::unique_lock<std::mutex> lock(mutex_);
          taskAvailable_.wait(lock, [this] {
            return stop_ || !tasks_.empty();
          });

          if (stop_ && tasks_.empty()) {
            break;
          }

          task = std::move(tasks_.front());
          tasks_.pop();
        }
        
        task();

        {
          std::lock_guard<std::mutex> lock(mutex_);
          unfinishedTasks_--;
          if (unfinishedTasks_ == 0) {
            allDone_.notify_all();
          }
        }
    }
  }

  void ThreadPool::submit(std::function<void()> task) {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      tasks_.push(std::move(task));
      unfinishedTasks_++;
    }

    taskAvailable_.notify_one();
  }

  void ThreadPool::wait()
  {
    std::unique_lock<std::mutex> lock(mutex_);
    allDone_.wait(lock, [this] {
      return unfinishedTasks_ == 0;
    });
  }

  std::size_t ThreadPool::size() const {
    return threads_.size();
  }

  ThreadPool::~ThreadPool() {
    {
      std::lock_guard<std::mutex> lock(mutex_);
      stop_ = true;
    }

    taskAvailable_.notify_all();
    for (auto& thread: threads_) {
      thread.join();
    }
  }
}