#include "../include/threadpool.h"

Threadpool::Threadpool(size_t numThreads) {
    for (size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back([this] { WorkerLoop(); });
    }
}

Threadpool::~Threadpool() {
    stop.store(true);
    condVar.notify_all(); // wakes up all thread
    for (auto& thread : workers) { // join the threads
        if (thread.joinable()) thread.join();
    }
}

void Threadpool::QueueJob(std::function<void()> job) {
    { // nested sccope
        std::lock_guard<std::mutex> lock(jobsMutex);
        jobs.push(std::move(job));
        activeJobs++;
    } //  lock the mutex when constructed and unlock it when destroyed
    condVar.notify_one();  // wakes up one thread
}

void Threadpool::Wait() {
    while (activeJobs > 0) {
        std::this_thread::yield();
    }
}

void Threadpool::WorkerLoop() {
    while (!stop.load()) { // keep the worker thread running until told to stop
        std::function<void()> job; // get job
        { // nested scope
            std::unique_lock<std::mutex> lock(jobsMutex); // lock so only one thread can access at a time
            // thread is put to sleep until pool 'stop' is true or there is a job in the queue
            condVar.wait(lock, [this] { return stop || !jobs.empty(); });
            if (stop && jobs.empty()) return; // exit loop and end thread if pool stops and there are no jobs
            // takes next job from queue then remove it
            if (!jobs.empty()) {
                job = std::move(jobs.front());
                jobs.pop();
            }
        }
        if (job) { // has a job, run it and decrease count
            job();
            activeJobs--;
        }
    }
}