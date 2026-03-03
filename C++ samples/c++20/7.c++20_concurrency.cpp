#include <thread>
#include <atomic> // for std::atomic_ref
#include <semaphore> // for std::counting_semaphore
#include <latch> // for std::latch
#include <barrier> // for std::barrier
#include <iostream>
#include <vector>
#include <string>

/*
std::latch

Used to make all threads wait until they are all ready before starting work.
Single - use synchronization.
std::barrier

Used to synchronize threads at a certain point(phase).
Can be reused multiple times.
std::atomic_ref

Wraps a non - atomic variable(data.counter) to perform atomic operations on it safely.
std::counting_semaphore

Limits the number of threads that can enter a critical section at the same time(here, max 3).
*/

void Sample_JThread()
{
    std::jthread t1([]() {
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Simulate work
        std::cout << "Hello from thread 1!" << std::endl;
    });
    std::jthread t2([]() {
        std::cout << "Hello from thread 2!" << std::endl;
    });
}

void Sample_AtomicRef()
{
    int counter = 0;
    std::atomic_ref<int> atomicCounter(counter); // Create an atomic reference to the counter variable
    // Create multiple threads that increment the counter
    std::vector<std::thread> threads;
    for (int i = 0; i < 5; ++i) {
        threads.emplace_back([&]() {
            for (int j = 0; j < 1000; ++j) {
                atomicCounter++; // Increment the counter atomically
            }
        });
    }
    // Wait for all threads to finish
    for (auto& thread : threads) {
        thread.join();
    }
    std::cout << "Final counter value: " << atomicCounter.load() << std::endl; // Output: Final counter value: 5000
}

void Sample_Semaphore()
{
	// Create a counting semaphore with a maximum count of 3
    std::counting_semaphore<3> semaphore(3); // Initialize with 3 permits
    auto worker = [&](int id) {
        semaphore.acquire(); // Acquire a permit
        std::cout << "Worker " << id << " is working..." << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Simulate work
        std::cout << "Worker " << id << " is done." << std::endl;
        semaphore.release(); // Release the permit
    };
    std::vector<std::thread> threads;
    for (int i = 1; i <= 5; ++i) {
        threads.emplace_back(worker, i);
    }
    for (auto& thread : threads) {
        thread.join();
	}
}


void Sample_Latch()
{
	constexpr int num_jobs = 3;
    std::latch work_done{ num_jobs };
    std::latch start_clean_up{ 1 };
    std::latch done_clean_up{ num_jobs };

    std::cout << "Work is starting... ";
    for (int i = 1; i <= num_jobs; ++i)
        std::thread{ [&](int& id)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Simulate work
            std::cout << "Worker " << id << " done working." << std::endl;
            work_done.count_down();
            start_clean_up.wait();
            std::cout << "Worker " << id << " cleaned up." << std::endl;
            done_clean_up.count_down();
        }, i }.detach();

	work_done.wait(); //wait until all workers have finished their work
    std::cout << "done:\n";

    std::cout << "Workers are cleaning up... ";
    start_clean_up.count_down();

	done_clean_up.wait(); //wait until all workers have finished cleaning up
}

//barrier example
void Sample_Barrier()
{
    constexpr int num_jobs = 3;

	// lambda function to be called when all threads reach the barrier
    std::barrier sync_point(num_jobs, []() noexcept
        {
            std::cout << "All workers have reached the synchronization point.\n";
        });

    auto work = [&](std::string name)
        {
            std::this_thread::sleep_for(std::chrono::milliseconds(100)); // Simulate work
            std::cout << name << " done working." << std::endl;
            sync_point.arrive_and_wait();

            std::cout << name << " cleaned up." << std::endl;
            sync_point.arrive_and_wait();
        };

    std::cout << "Starting...\n";
    std::vector<std::thread> threads;
    threads.reserve(num_jobs);
    for (int i = 1; i <= num_jobs; ++i)
        threads.emplace_back(work, "Worker " + std::to_string(i));
}