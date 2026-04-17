#include "JobQueue.h"


JobQueue::JobQueue(int numThreads){
    // start worker threads
    for(int i = 0; i < numThreads; ++i){
        // Each thread runs the member WorkerThread method on this instance
        threads.emplace_back(&JobQueue::WorkerThread, this);
    }
}

void JobQueue::Enqueue(Job job){
    {
        std::lock_guard<std::mutex> lk(access);
        jobs.push(std::move(job));
    }
    cv.notify_one();
}

JobQueue::~JobQueue(){
    // signal stopping and wake all threads
    {
        std::lock_guard<std::mutex> lk(access);
        stopping = true;
    }
    cv.notify_all();

    // join threads
    for(auto &t : threads){
        if(t.joinable()) t.join();
    }
}

void JobQueue::WorkerThread(){
    while(true){
        Job job;
        {
            std::unique_lock<std::mutex> lk(access);
            cv.wait(lk, [this]{ return stopping || !jobs.empty(); });

            if(stopping && jobs.empty()) return; // exit

            job = std::move(jobs.front());
            jobs.pop();
        }

        try{
            if(job) job();
        }catch(...){
            // swallow exceptions to keep worker alive; consider logging
        }
    }
}