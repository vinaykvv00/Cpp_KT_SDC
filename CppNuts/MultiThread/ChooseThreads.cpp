// when we need to use threads or mulitthread
// 1. When we have tasks that can run concurrently and independently
// 2. When we want to utilize multiple CPU cores for parallel processing
// 3. When we need to improve the responsiveness of an application (e.g., GUI applications)
// 4. When we want to perform background tasks without blocking the main thread
// 5. When we need to handle multiple I/O operations simultaneously

// Note: Using threads introduces complexity such as synchronization, data races, and potential deadlocks.

// then how many threads we need create or use, or manage, or like how and when to decide
// 1. Consider the number of CPU cores available (hardware concurrency)
// 2. Consider the nature of the tasks (CPU-bound vs I/O-bound)
// 3. Avoid creating too many threads to prevent context switching overhead
// 4. Use thread pools for managing a large number of short-lived tasks efficiently
// 5. Balance between parallelism and resource contention to achieve optimal performance

// Example: For CPU-bound tasks, create a number of threads close to the number of CPU cores.
// For I/O-bound tasks, you may create more threads than CPU cores to keep the CPU busy while waiting for I/O operations.

// example
// Suppose we have a CPU-bound task and our system has 4 CPU cores:
// We may create 4 threads to fully utilize the CPU cores.
// std::thread t1(worker);
// std::thread t2(worker);
// std::thread t3(worker);
// std::thread t4(worker);

// For an I/O-bound task, we may create more threads than CPU cores to keep the CPU busy while waiting for I/O:
// std::thread t1(ioWorker);
// std::thread t2(ioWorker);
// std::thread t3(ioWorker);
// std::thread t4(ioWorker);
// std::thread t5(ioWorker);

// Note: The optimal number of threads depends on the specific workload and system characteristics.

#include <algorithm>
#include <thread>
#include <iostream>
#include <vector>
#include <iostream>

void worker(int i) {
    std::cout << "Worker " << i << " is running" << std::endl;
}

int main() {
    std::vector<std::thread> workerThreads;

    unsigned long const hardware_threads = std::thread::hardware_concurrency();

    std::cout << "Hardware threads available: " << hardware_threads << std::endl;

    // creatation and collection part 
    // Here we create threads and move them into the vector to avoid copying
    for (int i = 0; i < hardware_threads; i++)
    {
        // std::thread t = std::thread(worker, i);
        // workerThreads.push_back(std::move(t));
        workerThreads.emplace_back(std::thread(worker, i));
    }


    // join all threads before exiting
    // for (auto& t : workerThreads) {
    //     if (t.joinable()) {
    //         t.join();
    //     }
    // }

    std::for_each(workerThreads.begin(), workerThreads.end(), [](std::thread &t) {
        if (t.joinable()) {
            t.join();
        }
    });
    return 0;
}