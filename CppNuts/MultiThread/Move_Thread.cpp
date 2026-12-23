// why move not copy when passing thread function arguments
// std::thread constructor takes ownership of the arguments
// If we pass by copy, it may be expensive for large objects
// Moving allows transferring ownership without copying
// Example:
// std::thread t(func, std::move(arg));
// This avoids unnecessary copies and ensures efficient argument passing to the thread function.


#include <thread>
#include <iostream>
#include <vector>
#include <iostream>

void worker(int i) {
    std::cout << "Worker " << i << " is running" << std::endl;
}

int main() {
    std::vector<std::thread> workerThreads;

    // creatation and collection part 
    // Here we create threads and move them into the vector to avoid copying
    for (int i = 0; i < 10; i++)
    {
        std::thread t = std::thread(worker, i);
        workerThreads.push_back(std::move(t));
    }


    // join all threads before exiting
    for (auto& t : workerThreads) {
        if (t.joinable()) {
            t.join();
        }
    }

    return 0;
}