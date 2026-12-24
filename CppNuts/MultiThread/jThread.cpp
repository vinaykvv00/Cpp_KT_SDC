// jthread
// std::jthread is a C++20 feature that automatically joins the thread upon destruction, preventing potential resource leaks.
// difference between std::thread and std::jthread is that jthread automatically joins on destruction, reducing the risk of forgetting to join and causing resource leaks.
// why and when to use jthread
// 1. When you want automatic joining of threads to prevent resource leaks.
// 2. When you want to simplify thread management and reduce the risk of forgetting to join.
// 3. When you want to use stop tokens for cooperative thread cancellation (C++20 feature).
// 4. When you want to avoid potential deadlocks caused by forgetting to join threads.

// why to use jthread instead of thread
// 1. Automatic joining on destruction, reducing the risk of forgetting to join.
// 2. Simplified thread management and reduced boilerplate code.
// 3. Support for stop tokens for cooperative thread cancellation.
// 4. Reduced risk of resource leaks and potential deadlocks.
    
#include <iostream>
#include <thread>

void worker(int i) {
    std::cout << "Worker " << i << " is running" << std::endl;
}

int main() {
    std::jthread t1(worker, 1);
    std::jthread t2(worker, 2);
    std::jthread t3(worker, 3);

    // No need to explicitly join, jthread will join automatically on destruction
    return 0;
}