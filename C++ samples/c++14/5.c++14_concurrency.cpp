#include <shared_mutex> // for std::shared_mutex, std::shared_lock
#include <mutex> // for std::scoped_lock
#include <iostream>

// shared mutex and shared_lock provide a way to allow multiple threads to read from a shared resource concurrently while still providing exclusive access for writing, which can improve performance in scenarios where read access is more common than write access.
void Sample_SharedMutex()
{
    // Example of using std::shared_mutex and std::shared_lock to allow concurrent read access while providing exclusive write access
    std::shared_mutex mtx; // Create a shared mutex to protect shared data
    int sharedData = 0; // Shared data that will be accessed by multiple threads

    auto reader = [&]() {
        std::shared_lock<std::shared_mutex> lock(mtx); // Acquire a shared lock for reading
        std::cout << "Reader thread read shared data: " << sharedData << std::endl; // Output the value of sharedData
    };

    auto writer = [&]() {
        std::unique_lock<std::shared_mutex> lock(mtx); // Acquire an exclusive lock for writing
        sharedData++; // Modify the shared data safely
        std::cout << "Writer thread updated shared data to: " << sharedData << std::endl; // Output the updated value of sharedData
    };

    std::thread t1(reader); // Create a reader thread
    std::thread t2(writer); // Create a writer thread
    std::thread t3(reader); // Create another reader thread

    t1.join(); // Wait for the first reader thread to finish
    t2.join(); // Wait for the writer thread to finish
    t3.join(); // Wait for the second reader thread to finish
}

// std::scoped_lock provides a convenient way to acquire multiple locks in a single statement, which can help prevent deadlocks and improve code readability.
void Sample_ScopedLock()
{
    // Example of using std::scoped_lock to acquire multiple locks safely
    std::mutex mtx1; // First mutex
    std::mutex mtx2; // Second mutex

    auto threadFunc = [&]() {
        std::scoped_lock lock(mtx1, mtx2); // Acquire both locks in a single statement
        std::cout << "Thread acquired both locks safely." << std::endl; // Output that the locks were acquired
    };

    std::thread t1(threadFunc); // Create a thread that will acquire the locks
    t1.join(); // Wait for the thread to finish
}