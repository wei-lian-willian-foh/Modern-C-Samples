#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <atomic>

void Sample_ThreadFunction()
{
    std::cout << "Hello from the thread!" << std::endl;
}

// a thread starts executing the function passed to its constructor after creation
// and continues to run concurrently with the main thread until it finishes or is joined/detached.
void Sample_RunAThread()
{
    std::thread t(Sample_ThreadFunction); // Create a thread that runs the Sample_ThreadFunction
    t.join(); // Wait for the thread to finish before exiting the program
}

void Sample_MultiThread()
{
    std::thread t1(Sample_ThreadFunction); // Create the first thread
    std::thread t2(Sample_ThreadFunction); // Create the second thread

    t1.join(); // Wait for the first thread to finish
    t2.join(); // Wait for the second thread to finish
}

void Sample_ThreadWithLambda()
{
    std::thread t([](int x) {
        for (int i = 0; i < x; ++i)
        {
            std::cout << "Hello from the lambda thread!" << std::endl;
        }
    }, 10); // Create a thread that runs a lambda function, function parameter shall be provided as constructor parameter

    t.join(); // Wait for the thread to finish
}

void Sample_UnblockingThread()
{
    std::thread t([]() {
        std::this_thread::sleep_for(std::chrono::seconds(2)); // Simulate work by sleeping for 2 seconds
        std::cout << "Thread has finished work!" << std::endl;
        }); // Create a thread that runs a lambda function

    t.detach(); // Detach the thread to allow it to run independently
    std::cout << "Main thread is not blocked and can continue doing other work." << std::endl;

    //detached thread will be destroyed if the thread function finish or main function finish
}

// Mutexes provide a way to protect shared data from concurrent access by multiple threads, 
// which can help prevent data corruption and ensure thread safety.
// Example of using std::mutex to protect shared data from concurrent access
void Sample_Mutex()
{
    // Example of using std::mutex to protect shared data from concurrent access
    std::mutex mtx; // Create a mutex to protect shared data
    int sharedData = 0; // Shared data that will be accessed by multiple threads

    auto increment = [&]() {
        for (int i = 0; i < 1000; ++i) {
            std::lock_guard<std::mutex> lock(mtx); // Lock the mutex to protect sharedData
            sharedData++; // Increment the shared data safely
        }
    };

    std::thread t1(increment); // Create the first thread to increment sharedData
    std::thread t2(increment); // Create the second thread to increment sharedData

    t1.join(); // Wait for the first thread to finish
    t2.join(); // Wait for the second thread to finish

    std::cout << "Final shared data value: " << sharedData << std::endl; // Output the final value of sharedData
}

// Condition variables provide a way to block a thread until a certain condition is met, 
// which can be useful for synchronizing threads based on specific events or states.
// Example of using std::condition_variable to synchronize threads based on a condition
void Sample_ConditionVariable()
{
    // Example of using std::condition_variable to synchronize threads based on a condition
    std::mutex mtx; // Mutex to protect shared data
    std::condition_variable cv; // Condition variable for synchronization
    bool ready = false; // Flag to indicate when the worker thread is ready

    auto worker = [&]() {
        std::this_thread::sleep_for(std::chrono::seconds(2)); // Simulate work by sleeping for 2 seconds
        {
            std::lock_guard<std::mutex> lock(mtx); // Lock the mutex to update the ready flag
            ready = true; // Set the ready flag to true
        }
        cv.notify_one(); // Notify the waiting thread that the worker is ready
        };

    std::thread t(worker); // Create a worker thread

    {
        std::unique_lock<std::mutex> lock(mtx); // Lock the mutex to wait for the condition
        cv.wait(lock, [&ready]() { return ready; }); // Wait until the ready flag is true
    }

    std::cout << "Worker thread is ready, proceeding with main thread." << std::endl;

    t.join(); // Wait for the worker thread to finish
}

// Atomic types provide a way to perform atomic operations on shared data without the need for explicit locking, 
// which can improve performance and reduce contention in multithreaded programs.
// Example of using std::atomic to safely increment a counter from multiple threads
void Sample_Atomic()
{
    std::atomic<int> counter(0); // Create an atomic integer counter initialized to 0

    auto increment = [&counter]() {
        for (int i = 0; i < 1000; ++i) {
            counter++; // Atomically increment the counter
        }
    };

    std::thread t1(increment); // Create the first thread to increment the counter
    std::thread t2(increment); // Create the second thread to increment the counter

    t1.join(); // Wait for the first thread to finish
    t2.join(); // Wait for the second thread to finish

    std::cout << "Final counter value: " << counter.load() << std::endl; // Output the final value of the counter
}