// Smart pointers provide a way to manage the lifetime of dynamically allocated objects automatically, which can help prevent memory leaks and dangling pointers.
// Some of the key smart pointers introduced in C++11 include:
// std::unique_ptr: Represents exclusive ownership of a dynamically allocated object.
// std::shared_ptr: Represents shared ownership of a dynamically allocated object.
// std::weak_ptr: Provides a non-owning reference to a shared object managed by std::shared_ptr.

#include <iostream>
#include <memory> // for std::unique_ptr, std::shared_ptr, std::weak_ptr

void Sample_SmartPointers()
{
    // Example of using std::unique_ptr to manage a dynamically allocated object
    std::unique_ptr<int> uniquePtr(new int(10)); // Create a unique_ptr that owns an integer with value 10
    std::cout << "Unique pointer value: " << *uniquePtr << std::endl; // Output the value pointed to by uniquePtr

    // Example of using std::shared_ptr to manage a dynamically allocated object
    std::shared_ptr<int> sharedPtr1(new int(20)); // Create a shared_ptr that owns an integer with value 20
    std::shared_ptr<int> sharedPtr2 = sharedPtr1; // sharedPtr2 shares ownership of the same integer
    std::cout << "Shared pointer value: " << *sharedPtr1 << std::endl; // Output the value pointed to by sharedPtr1
    std::cout << "Shared pointer value: " << *sharedPtr2 << std::endl; // Output the value pointed to by sharedPtr2

    // Example of using std::weak_ptr to create a non-owning reference to a shared object
    std::weak_ptr<int> weakPtr = sharedPtr1; // weakPtr is a non-owning reference to the integer managed by sharedPtr1
    if (auto lockedPtr = weakPtr.lock()) { // Attempt to lock the weak pointer to get a shared pointer
        std::cout << "Locked weak pointer value: " << *lockedPtr << std::endl; // Output the value if the lock was successful
    }
    else {
        std::cout << "The object has been destroyed." << std::endl; // Output if the object has been destroyed
    }
}

void Sample_SmartPointers_CustomDeleter()
{
    // Example of using a custom deleter with std::unique_ptr
    auto customDeleter = [](int* ptr) {
        std::cout << "Custom deleter called for value: " << *ptr << std::endl; // Output the value being deleted
        delete ptr; // Delete the pointer
        };

    std::unique_ptr<int, decltype(customDeleter)> uniquePtr(new int(30), customDeleter); // Create a unique_ptr with a custom deleter
    std::cout << "Unique pointer value: " << *uniquePtr << std::endl; // Output the value pointed to by uniquePtr
}

// The release() function of std::unique_ptr releases ownership of the managed object and returns the raw pointer. 
// After calling release(), the unique_ptr no longer owns the object, and it is the caller's responsibility to manage the lifetime of the object, including deleting it when it is no longer needed. 
// This can be useful in certain scenarios where you want to transfer ownership of the object to another entity or manage it manually, but it should be used with caution to avoid memory leaks.
void Sample_SmartPointers_Release()
{
    // Example of using the release() function with std::unique_ptr
    std::unique_ptr<int> uniquePtr(new int(40)); // Create a unique_ptr that owns an integer with value 40
    std::cout << "Unique pointer value: " << *uniquePtr << std::endl; // Output the value pointed to by uniquePtr

    int* rawPtr = uniquePtr.release(); // Release ownership of the pointer and get the raw pointer
    std::cout << "Raw pointer value after release: " << *rawPtr << std::endl; // Output the value pointed to by rawPtr

    delete rawPtr; // Manually delete the raw pointer to prevent memory leak
}

// Smart pointers automatically manage the lifetime of dynamically allocated objects, which can help prevent memory leaks and dangling pointers.
// std::unique_ptr provides exclusive ownership, meaning that only one unique_ptr can own a particular object at a time. When the unique_ptr goes out of scope, it automatically deletes the owned object.
// std::shared_ptr allows multiple shared_ptr instances to share ownership of the same object. The object is destroyed when the last shared_ptr owning it is destroyed or reset. This can lead to more flexible ownership semantics, but it can also introduce overhead due to reference counting.
// std::weak_ptr provides a way to reference an object managed by std::shared_ptr without affecting its lifetime. It can be used to break circular references that can occur with shared_ptr, allowing for better memory management in certain scenarios.