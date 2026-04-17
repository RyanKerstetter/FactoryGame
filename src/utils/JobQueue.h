#pragma once
#include <queue>
#include <mutex>
#include <thread>
#include <functional>
#include <condition_variable>
#include <vector>


class JobQueue {
    using Job = std::function<void()>;
    std::vector<std::thread> threads;
    std::queue<Job> jobs;

    std::mutex access;
    std::condition_variable cv;
    bool stopping = false;
public:
    JobQueue(int numThreads);
    ~JobQueue();
    void Enqueue(Job job);
    void WorkerThread();
};

