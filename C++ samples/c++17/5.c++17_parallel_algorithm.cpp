#include <iostream>
#include <vector>
#include <algorithm>
#include <execution> // for std::execution

// parallel algorithms allow you to execute certain algorithms in parallel, which can improve performance by utilizing multiple CPU cores for computationally intensive tasks.
// C++17 introduced parallel versions of several standard algorithms, such as std::for_each, std::transform, std::sort, and more, which can be executed in parallel using the execution policies defined in the <execution> header.
void Sample_ParallelAlgorithms()
{
    // Example of using std::for_each with a parallel execution policy
    std::vector<int> vec = {1, 2, 3, 4, 5}; // Create a vector of integers

    std::for_each(std::execution::par, vec.begin(), vec.end(), [](int& n) {
        n *= 2; // Double each element in the vector in parallel
    });

    std::cout << "Doubled vector elements: ";
    for (const auto& element : vec) {
        std::cout << element << " "; // Output: Doubled vector elements: 2 4 6 8 10
    }
    std::cout << std::endl;
}

void Sample_ParallelSort()
{
    // Example of using std::sort with a parallel execution policy
    std::vector<int> vec = {5, 2, 4, 1, 3}; // Create a vector of integers

    // Sort the vector in parallel with multithreading
    // Order of execution is preserved
    std::sort(std::execution::par, vec.begin(), vec.end()); // Sort the vector in parallel

    // Sort the vector in parallel with multithreading and vectorization
    // SIMD instructions may be used for further optimization, allow multiple data elements to be processed in a single instruction, which can further improve performance for certain algorithms.
    std::sort(std::execution::par_unseq, vec.begin(), vec.end()); // Sort the vector in parallel and unsequenced (may allow vectorization)

    std::cout << "Sorted vector elements: ";
    for (const auto& element : vec) {
        std::cout << element << " "; // Output: Sorted vector elements: 1 2 3 4 5
    }
    std::cout << std::endl;
}

void Sample_SerialSort()
{
    // Example of using std::sort with a sequential execution policy
    std::vector<int> vec = {5, 2, 4, 1, 3}; // Create a vector of integers

    std::sort(std::execution::seq, vec.begin(), vec.end()); // Sort the vector sequentially
    std::sort(vec.begin(), vec.end()); // Sort the vector sequentially (default)
    
    std::cout << "Sorted vector elements: ";
    for (const auto& element : vec) {
        std::cout << element << " "; // Output: Sorted vector elements: 1 2 3 4 5
    }
    std::cout << std::endl;
}
