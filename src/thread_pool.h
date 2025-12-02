#ifndef CODE_TALLY_THREAD_POOL_H
#define CODE_TALLY_THREAD_POOL_H

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>
#include <future>
#include <stdexcept>

namespace code_tally {

class ThreadPool {
public:
    // 构造函数，指定线程数量
    explicit ThreadPool(size_t thread_count = std::thread::hardware_concurrency());
    
    // 析构函数，等待所有线程完成
    ~ThreadPool();
    
    // 禁止拷贝和移动
    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;
    
    // 提交任务到线程池，返回任务的future
    template <typename Func, typename... Args>
    auto submit(Func&& func, Args&&... args) -> std::future<std::invoke_result_t<Func, Args...>>;
    
    // 获取当前线程池大小
    size_t size() const noexcept;
    
    // 获取任务队列中的任务数量
    size_t queued_tasks() const noexcept;
    
    // 等待所有任务完成
    void wait_all();
    
private:
    std::vector<std::thread> threads_;
    std::queue<std::function<void()>> task_queue_;
    mutable std::mutex queue_mutex_;
    std::condition_variable condition_;
    std::condition_variable completion_condition_;
    std::atomic<bool> shutdown_ = false;
    std::atomic<size_t> active_tasks_ = 0;
    
    // 工作线程函数
    void worker_thread();
};

// 模板实现
template <typename Func, typename... Args>
auto ThreadPool::submit(Func&& func, Args&&... args) -> std::future<std::invoke_result_t<Func, Args...>> {
    using return_type = std::invoke_result_t<Func, Args...>;
    
    // 创建带包装的任务
    auto task = std::make_shared<std::packaged_task<return_type()>>(
        std::bind(std::forward<Func>(func), std::forward<Args>(args)...)
    );
    
    std::future<return_type> result = task->get_future();
    
    std::unique_lock<std::mutex> lock(queue_mutex_);
    
    // 如果线程池已关闭，抛出异常
    if (shutdown_) {
        throw std::runtime_error("Cannot submit task to stopped ThreadPool");
    }
    
    // 将任务添加到队列
    task_queue_.emplace([task]() {
        (*task)();
    });
    
    // 通知一个等待的线程有新任务可用
    condition_.notify_one();
    
    return result;
}

} // namespace code_tally

#endif // CODE_TALLY_THREAD_POOL_H
