#include <iostream>
#include <array>
#include <unordered_map>
#include <unordered_set>
#include <tuple>

// std::array: A fixed-size array that provides better performance and safety compared to traditional C-style arrays.
// std::unordered_map and std::unordered_set: Hash-based containers that provide faster average-case performance for lookups compared to their ordered counterparts (std::map and std::set).
// std::tuple: A fixed-size collection of heterogeneous values that can be used to group related data together.

// c++ 11 introduced uniform initialization, which provides a consistent syntax for initializing variables and objects using curly braces {}.
void Sample_UniformInitialization()
{
    // Example of using uniform initialization to initialize variables and objects
    int x{ 5 }; // Uniform initialization of an integer variable
    std::array<int, 3> arr{ 1, 2, 3 }; // Uniform initialization of a std::array

    std::cout << "Value of x: " << x << std::endl; // Output: Value of x: 5
    std::cout << "Elements in the array: ";
    for (const auto& element : arr) {
        std::cout << element << " "; // Output: 1 2 3
    }
    std::cout << std::endl;
}

// std::array is a fixed-size array that provides better performance and safety compared to traditional C-style arrays.
// Why use std::array instead of C-style arrays?
// std::array provides better performance because it is a simple wrapper around a C-style array, which allows for better cache locality and reduced overhead compared to dynamic memory allocation used by std::vector.
// std::array provides better safety because it has a fixed size that is known at compile time, which can help prevent buffer overflows and other memory-related issues that can occur with C-style arrays. 
// Additionally, std::array provides member functions like at() that perform bounds checking, which can further enhance safety when accessing elements in the array.
void Sample_Array()
{
    // Example of using std::array to create a fixed-size array
    std::array<int, 5> arr = { 1, 2, 3, 4, 5 }; // Create an array of integers with size 5

    std::cout << "Elements in the array: ";
    for (const auto& element : arr) {
        std::cout << element << " "; // Output: 1 2 3 4 5
    }
    std::cout << std::endl;
}

//unordered_map is a hash-based container that provides faster average-case performance for lookups compared to its ordered counterpart (std::map).
//it is also known as hashmap or dictionary in other programming languages.
void Sample_UnorderedMap()
{
    // Example of using std::unordered_map to create a hash-based map
    std::unordered_map<std::string, int> myMap; // Create an unordered_map that maps strings to integers

    myMap["apple"] = 1; // Insert key-value pair into the map
    myMap["banana"] = 2;
    myMap["orange"] = 3;

    std::cout << "Value for key 'apple': " << myMap["apple"] << std::endl; // Output: Value for key 'apple': 1
    std::cout << "Value for key 'banana': " << myMap["banana"] << std::endl; // Output: Value for key 'banana': 2
    std::cout << "Value for key 'orange': " << myMap["orange"] << std::endl; // Output: Value for key 'orange': 3
}

// std::unordered_set is a hash-based container that provides faster average-case performance for lookups compared to its ordered counterpart (std::set).
// It is also known as a hash set in other programming languages.
void Sample_UnorderedSet()
{
    // Example of using std::unordered_set to create a hash-based set
    std::unordered_set<std::string> mySet; // Create an unordered_set of strings
    mySet.insert("apple"); // Insert elements into the set
    mySet.insert("banana");
    mySet.insert("orange");

    std::cout << "Elements in the set: ";
    for (const auto& element : mySet) {
        std::cout << element << " "; // Output: Elements in the set: apple banana orange (order may vary)
    }
    std::cout << std::endl;
}

// std::tuple is a fixed-size collection of heterogeneous values that can be used to group related data together.
// It can hold values of different types and can be accessed using std::get or by unpacking the tuple into individual variables.
void Sample_Tuple()
{
    // Example of using std::tuple to create a tuple of heterogeneous values
    std::tuple<int, std::string, double> myTuple(42, "Hello", 3.14); // Create a tuple that holds an int, a string, and a double

    // Accessing elements in the tuple using std::get
    std::cout << "Integer value: " << std::get<0>(myTuple) << std::endl; // Output: Integer value: 42
    std::cout << "String value: " << std::get<1>(myTuple) << std::endl; // Output: String value: Hello
    std::cout << "Double value: " << std::get<2>(myTuple) << std::endl; // Output: Double value: 3.14
}