// PersistenceService.h
#pragma once
#include "IPersistenceService.h"
#include "EventLog.h"
#include <thread>
#include <atomic>
#include <queue>
#include <mutex>
#include <condition_variable>

class PersistenceService : public IPersistenceService {
public:
    PersistenceService(EventLog& log)
        : log_(log), running_(true), worker_(&PersistenceService::run, this) {}
    ~PersistenceService() { stop(); }

    void appendEvent(const Event& evt) override {
        std::lock_guard<std::mutex> lock(mtx_);
        queue_.push(evt);
        cv_.notify_one();
    }
    void snapshot() override { /* ... */ }
    void replay() override { /* ... */ }
    void stop() {
        running_ = false;
        cv_.notify_one();
        if (worker_.joinable()) worker_.join();
    }
private:
    void run() {
        while (running_ || !queue_.empty()) {
            std::unique_lock<std::mutex> lock(mtx_);
            cv_.wait(lock, [&]{ return !queue_.empty() || !running_; });
            while (!queue_.empty()) {
                Event evt = queue_.front();
                queue_.pop();
                lock.unlock();
                log_.append(evt);
                lock.lock();
            }
        }
    }
    EventLog& log_;
    std::atomic<bool> running_;
    std::thread worker_;
    std::queue<Event> queue_;
    std::mutex mtx_;
    std::condition_variable cv_;
};
