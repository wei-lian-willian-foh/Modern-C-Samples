#include <iostream>
#include <vector> // for std::vector
#include <string>
#include <memory> // for std::make_unique


// std::make_unique is a utility function for creating std::unique_ptr instances, which provides a safer and more convenient way to create unique pointers.
void Sample_MakeUnique()
{
    // Example of using std::make_unique to create a unique pointer
    auto uniquePtr = std::make_unique<int>(10); // Create a unique_ptr that owns an integer with value 10
    std::cout << "Unique pointer value: " << *uniquePtr << std::endl; // Output the value pointed to by uniquePtr
}

void Sample_MakeUnique_Array()
{
    // Example of using std::make_unique to create a unique pointer to an array
    auto uniqueArrayPtr = std::make_unique<int[]>(5); // Create a unique_ptr that owns an array of 5 integers
    for (int i = 0; i < 5; ++i) {
        uniqueArrayPtr[i] = i + 1; // Initialize the array with values 1 to 5
    }

    std::cout << "Unique pointer to array values: ";
    for (int i = 0; i < 5; ++i) {
        std::cout << uniqueArrayPtr[i] << " "; // Output the values in the array
    }
    std::cout << std::endl;
}

void Sample_MakeUnique_CustomType()
{
    // Example of using std::make_unique to create a unique pointer to a custom type
    struct MyStruct {
        int value;
        MyStruct(int v) : value(v) {}
    };

    auto uniqueStructPtr = std::make_unique<MyStruct>(42); // Create a unique_ptr that owns an instance of MyStruct with value 42
    std::cout << "Unique pointer to custom type value: " << uniqueStructPtr->value << std::endl; // Output the value in the custom struct
}

void Sample_MakeUnique_Vector()
{
    // Example of using std::make_unique to create a unique pointer to a vector
    auto uniqueVectorPtr = std::make_unique<std::vector<int>>(); // Create a unique_ptr that owns a vector of integers
    uniqueVectorPtr->push_back(1); // Add values to the vector
    uniqueVectorPtr->push_back(2);
    uniqueVectorPtr->push_back(3);

    std::cout << "Unique pointer to vector values: ";
    for (const auto& element : *uniqueVectorPtr) {
        std::cout << element << " "; // Output the values in the vector
    }
    std::cout << std::endl;
}

void Sample_MovePointer()
{
    // Example of using std::move to transfer ownership of a unique pointer
    auto uniquePtr1 = std::make_unique<int>(10); // Create a unique_ptr that owns an integer with value 10
    std::cout << "Unique pointer 1 value: " << *uniquePtr1 << std::endl; // Output the value pointed to by uniquePtr1

    auto uniquePtr2 = std::move(uniquePtr1); // Transfer ownership from uniquePtr1 to uniquePtr2
    std::cout << "Unique pointer 2 value: " << *uniquePtr2 << std::endl; // Output the value pointed to by uniquePtr2

    if (!uniquePtr1) {
        std::cout << "Unique pointer 1 is now empty after move." << std::endl; // Output that uniquePtr1 is empty
    }
}
