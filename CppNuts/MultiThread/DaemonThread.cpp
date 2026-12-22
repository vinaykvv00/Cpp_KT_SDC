#include <iostream>
#include <thread>
#include <chrono>
#include <algorithm>

// os will terminate this thread once the main thread exits
void DaemonThread() {
    while(1){
        std::cout<<"I am a daemon thread, no one can kill me except the process terminated" << std::endl;
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}

int main() {
    std::thread t1(DaemonThread);  // fire and forget

    // running in background as a daemon-like thread , so once main thread will terminated, this thread will also be terminated
    t1.detach(); // Detach the thread to make it a daemon-like thread

    std::this_thread::sleep_for(std::chrono::seconds(5)); // Main thread sleeps for a while to observe daemon thread
    std::cout << "Main thread exiting, daemon thread will be terminated." << std::endl;

    return 0;
}
