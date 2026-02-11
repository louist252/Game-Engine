#pragma once
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class Threadpool {
public:
    Threadpool(size_t numThreads); // Create the pool with a certain amount of threads
    ~Threadpool(); // Before getting destroyed, join the threads

    void QueueJob(std::function<void()> job); // Puts a job into the thread pool
    void Wait(); // Wait until all active jobs are done

private:
    std::vector<std::thread> workers; // List of workers(threads)
    std::queue<std::function<void()>> jobs; // Queue of jobs for the workers to complete
    std::mutex jobsMutex; // Mutex to make sure that one thread is on the job
    std::condition_variable condVar; // Conditional variable to notify other threads that there is a job
    std::atomic<bool> stop = false; // Used to tell threads that they need to stop running
    std::atomic<int> activeJobs = 0; // Amount of jobs being executed by threads currently

    void WorkerLoop(); // Allocates a thread to a job when available
};