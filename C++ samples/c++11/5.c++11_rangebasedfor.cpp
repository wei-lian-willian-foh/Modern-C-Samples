// C++11 introduced range-based for loops, which provide a more concise and readable way to iterate over elements in a container.
// The syntax for a range-based for loop is: for (declaration : expression)
#include <iostream>
#include <vector>

void Sample_RangeBasedFor()
{
    // Example of using a range-based for loop to iterate over elements in a container
    int arr[] = { 1, 2, 3, 4, 5 };

    std::cout << "Elements in the array: ";
    for (int element : arr) {
        std::cout << element << " "; // Output: 1 2 3 4 5
    }
    std::cout << std::endl;
}

void Sample_RangeBasedForWithReferences()
{
    // Example of using a range-based for loop with references to modify elements in a container
    int arr[] = { 1, 2, 3, 4, 5 };

    std::cout << "Original elements in the array: ";
    for (int element : arr) {
        std::cout << element << " "; // Output: 1 2 3 4 5
    }
    std::cout << std::endl;

    // Using references to modify the elements in the array
    for (int& element : arr) {
        element *= 2; // Double each element in the array
    }

    std::cout << "Modified elements in the array: ";
    for (int element : arr) {
        std::cout << element << " "; // Output: 2 4 6 8 10
    }
    std::cout << std::endl;
}

void Sample_RangeBasedForWithAuto()
{
    // Example of using a range-based for loop with auto to simplify the syntax
    std::vector<std::string> names = { "Alice", "Bob", "Charlie" };

    std::cout << "Names in the vector: ";
    for (const auto& name : names) {
        std::cout << name << " "; // Output: Alice Bob Charlie
    }
    std::cout << std::endl;
}