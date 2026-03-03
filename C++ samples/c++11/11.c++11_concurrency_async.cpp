// C++11 introduced several features for concurrency, which allow you to write multithreaded programs more easily and safely.
// Some of the key features include:
// std::thread: Represents a single thread of execution.
// std::mutex: Provides mutual exclusion to protect shared data.
// std::lock_guard: A RAII-style mechanism to manage mutex locking and unlocking.
// std::future and std::async: Provide a way to retrieve values from asynchronous operations.

#include <iostream>
#include <thread>
#include <future>

void Sample_AsyncAndFuture()
{
    // Example of using std::async and std::future to perform asynchronous operations and retrieve results
    auto asyncTask = []() -> int {
        std::this_thread::sleep_for(std::chrono::seconds(2)); // Simulate work by sleeping for 2 seconds
        return 42; // Return a result after the work is done
    };

    std::future<int> result = std::async(asyncTask); // Start the asynchronous task and get a future to retrieve the result

    std::cout << "Doing other work while waiting for the async task to complete..." << std::endl;

    int value = result.get(); // Wait for the async task to complete and retrieve the result
    std::cout << "Async task completed with result: " << value << std::endl; // Output the result from the async task
}