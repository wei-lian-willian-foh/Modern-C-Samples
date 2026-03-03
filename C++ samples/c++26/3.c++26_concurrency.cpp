// Hazard Pointers: A way for a thread to say "I am currently looking at this piece of memory, please don't delete it."
#include <hazard_pointer>
#include <atomic>

struct Node {
    int data;
    Node* next;
};

std::atomic<Node*> head = new Node{10, nullptr};

void SafeRead() {
    // 1. Create a hazard pointer for this thread
    std::hazard_pointer hp = std::make_hazard_pointer();

    Node* ptr = head.load();
    
    // 2. Protect the pointer before using it
    while (!hp.try_protect(ptr, head)) {
        ptr = head.load(); // Retry if the head changed during protection
    }

    // Now 'ptr' is guaranteed to be alive, even if another thread "retires" it
    if (ptr) {
        std::cout << "Node data: " << ptr->data << "\n";
    }

    // 3. hp reset happens automatically on destruction, 
    // releasing the protection so it can be deleted.
}


// RCU(Read-Copy-Update): A mechanism that defers the deletion of data until all threads have finished reading it.
#include <rcu>
#include <iostream>
#include <string>
#include <atomic>

struct Config {
    std::string database_url;
    int timeout;
};

// Global pointer to the current configuration
std::atomic<Config*> global_config = new Config{"https://prod.db", 30};

void ReaderThread() {
    // 1. Mark the start of a read-side critical section
    std::rcu_domain& domain = std::rcu_default_domain();
    std::rcu_reader guard(domain); 

    // 2. Safely access the pointer
    Config* cfg = global_config.load();
    std::cout << "Connected to: " << cfg->database_url << "\n";
    
    // guard goes out of scope here, ending the read section
}

void WriterThread() {
    Config* old_cfg = global_config.load();
    
    // 3. Create a NEW copy with the update
    Config* new_cfg = new Config{"https://backup.db", 60};
    
    // 4. Swap the global pointer
    global_config.store(new_cfg);

    // 5. Defer the deletion of the OLD config
    // This waits until all current readers are finished
    std::rcu_default_domain().retire(old_cfg, [](Config* p) {
        delete p; 
    });
}


//sender-receiver model
// The sender-receiver model is a new concurrency paradigm that allows for more flexible and composable
#include <execution>
#include <iostream>
#include <string>
#include <thread_pool> // New C++26 standard thread pool

using namespace std::execution;

int main() {
    // 1. Get a scheduler from a thread pool
    std::static_thread_pool pool{4}; // A pool with 4 threads
    auto sched = pool.get_scheduler();

    // 2. Define a pipeline (The Sender)
    // Note: No work has started yet! This is just a "blueprint".
    auto work = schedule(sched) 
        | then([] { 
            std::cout << "Starting work on thread: " << std::this_thread::get_id() << "\n";
            return 42; 
        })
        | then([](int val) { 
            return "The answer is " + std::to_string(val); 
        });

    // 3. Start the work and wait for the result (The Sync Point)
    // 'sync_wait' attaches a receiver and blocks until completion.
    auto [result] = sync_wait(std::move(work)).value();

    std::cout << "Final Result: " << result << "\n";

    return 0;
}


//structured concurrency
// One of the most powerful parts of C++26 is when_all. 
// It allows you to run multiple tasks and wait for all of them without manually managing threads.
void Sample_StructuredConcurrency() {
    // 1. Get a scheduler from a thread pool
    std::static_thread_pool pool{4}; // A pool with 4 threads
    auto sched = pool.get_scheduler();
    
    auto task1 = schedule(sched) | then([] { return 10; });
    auto task2 = schedule(sched) | then([] { return 20; });

    // Runs both tasks in parallel and combines them
    auto combined = when_all(task1, task2) 
                | then([](int a, int b) { return a + b; });

    auto [total] = sync_wait(std::move(combined)).value(); // total = 30
}
