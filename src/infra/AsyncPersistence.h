#pragma once

#include <thread>
#include <atomic>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include "Event.h"

class AsyncPersistence
{
public:
    AsyncPersistence() : running(true), worker(&AsyncPersistence::run, this) {}
    ~AsyncPersistence() { stop(); }

    void enqueue(const Event &evt)
    {
        std::lock_guard<std::mutex> lock(mtx);
        queue.push(evt);
        cv.notify_one();
    }

    void stop()
    {
        running = false;
        cv.notify_one();
        if (worker.joinable())
            worker.join();
    }

private:
    void run()
    {
        while (running || !queue.empty())
        {
            std::unique_lock<std::mutex> lock(mtx);
            cv.wait(lock, [&]
                    { return !queue.empty() || !running; });
            while (!queue.empty())
            {
                Event evt = queue.front();
                queue.pop();
                lock.unlock();
                // Persist event (journal/snapshot)
                // ...persistence logic here...
                lock.lock();
            }
        }
    }
    std::atomic<bool> running;
    std::thread worker;
    std::queue<Event> queue;
    std::mutex mtx;
    std::condition_variable cv;
};
