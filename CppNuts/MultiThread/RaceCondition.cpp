//Race condition
// A race condition occurs when multiple threads access shared data concurrently and the outcome depends on the timing of their execution.
// This can lead to unpredictable behavior and bugs.

#include <iostream>
#include <thread>

int counter = 0;

void increment() {
    for (int i = 0; i < 100000; ++i) {
        ++counter;
    }
}

int main() {
    std::thread t1(increment);
    std::thread t2(increment);
    std::thread t3(increment);

    t1.join();
    t2.join();
    t3.join();

    std::cout << "Final counter value: " << counter << std::endl;
    return 0;
}