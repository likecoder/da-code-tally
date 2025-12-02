#include "thread_pool.h"
#include <stdexcept>

namespace code_tally {

ThreadPool::ThreadPool(size_t thread_count) {
    // 至少创建一个线程
    if (thread_count == 0) {
        thread_count = 1;
    }
    
    // 创建工作线程
    threads_.reserve(thread_count);
    for (size_t i = 0; i < thread_count; ++i) {
        threads_.emplace_back(&ThreadPool::worker_thread, this);
    }
}

ThreadPool::~ThreadPool() {
    {}
    // 关闭线程池
    std::unique_lock<std::mutex> lock(queue_mutex_);
    shutdown_ = true;
    lock.unlock();
    
    // 唤醒所有等待的线程
    condition_.notify_all();
    
    // 等待所有线程完成
    for (auto& thread : threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

void ThreadPool::worker_thread() {
    while (true) {
        std::function<void()> task;
        
        {
            std::unique_lock<std::mutex> lock(queue_mutex_);
            
            // 等待任务或关闭信号
            condition_.wait(lock, [this]() {
                return shutdown_ || !task_queue_.empty();
            });
            
            // 如果线程池已关闭且任务队列为空，退出
            if (shutdown_ && task_queue_.empty()) {
                return;
            }
            
            // 取一个任务
            task = std::move(task_queue_.front());
            task_queue_.pop();
            
            active_tasks_++;
        }
        
        // 执行任务
        try {
            task();
        } catch (...) {
            // 捕获并忽略任务中的异常，避免线程退出
            // 可以根据需求记录日志
        }
        
        {
            std::lock_guard<std::mutex> lock(queue_mutex_);
            active_tasks_--;
            completion_condition_.notify_one();
        }
    }
}

size_t ThreadPool::size() const noexcept {
    return threads_.size();
}

size_t ThreadPool::queued_tasks() const noexcept {
    std::lock_guard<std::mutex> lock(queue_mutex_);
    return task_queue_.size();
}

void ThreadPool::wait_all() {
    std::unique_lock<std::mutex> lock(queue_mutex_);
    completion_condition_.wait(lock, [this]() {
        return active_tasks_ == 0 && task_queue_.empty();
    });
}

} // namespace code_tally
