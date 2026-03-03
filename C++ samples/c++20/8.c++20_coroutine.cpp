#include <coroutine>
#include <cstdint>
#include <exception>
#include <iostream>
#include <thread>

// A coroutine must fulfill 3 requirements:
// 1. co_await: coroutine suspend execution at co_await until operation completed
// 2. co_yield: coroutine yield a value to caller and suspend until next value requested
// 3. co_return: coroutine return a value to caller and end the coroutine

template<typename T>
struct Generator {
    struct promise_type {
        T current_value;
        std::suspend_always yield_value(T value) noexcept {
            current_value = value;
            return {};
        }
        //initial_suspend and final_suspend are used to control when the coroutine starts and ends
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }

        void return_void() noexcept {}
        //void return_value(T value) noexcept { current_value = value; }
        void unhandled_exception() { std::terminate(); }
        Generator get_return_object() {
            return Generator{ std::coroutine_handle<promise_type>::from_promise(*this) };
        }
    };

    std::coroutine_handle<promise_type> handle;
    ~Generator() { if (handle) handle.destroy(); }

    //resume function will continue execution of coroutine
    bool next() {
        if (!handle.done()) { handle.resume(); }
        return !handle.done();
    }

    T value() { return handle.promise().current_value; }
};

// Custom awaitable object
/*
    When co_await is used, the following steps occur :

    await_ready() :
    The coroutine checks if it needs to suspend.If await_ready() returns true, the coroutine continues execution without suspending.

    await_suspend() :
    If await_ready() returns false, the coroutine suspends, and await_suspend() is called.This method can schedule the coroutine to resume later.

    await_resume() :
    When the coroutine resumes, await_resume() is called to retrieve the result of the awaited operation.
*/
struct Timer {
    int duration; // Duration in milliseconds

    // Called to check if the coroutine should suspend
    bool await_ready() const noexcept {
        return false; // Always suspend
    }

    // Called when the coroutine suspends
    void await_suspend(std::coroutine_handle<> handle) const noexcept {
        std::thread([handle, duration = this->duration]() {
            std::this_thread::sleep_for(std::chrono::milliseconds(duration)); // Simulate delay
            handle.resume(); // Resume the coroutine after the delay
            }).detach();
    }

    // Called when the coroutine resumes
    void await_resume() const noexcept {
        // No result to return
    }
};

Generator<int> counter(int max) {
    for (int i = 1; i <= max; ++i)
    {
        if (i == 3) {
            co_await Timer{ 1000 }; // co_await is a keyword that translates to await_ready, await_suspend, and await_resume in the promise type
        }

        co_yield i; // co_yield is a keyword that translates to yield_value in the promise type
    }


    co_return; // co_return is a keyword that translates to return_void in the promise type
    //co_return 0; // co_return is a keyword that translates to return_value in the promise type
}

int main() {
    auto gen = counter(5);
    while (gen.next())
        std::cout << gen.value() << "\n";
}


