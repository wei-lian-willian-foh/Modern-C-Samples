#include <iostream>
#include <utility> // for std::integer_sequence
#include <vector> // for std::vector
#include <string>
#include <tuple> // for std::tuple


//user defined literals allow you to define custom suffixes for literals, which can improve code readability and expressiveness by allowing you to create more meaningful and domain-specific literals.
// Example of using user-defined literals to create a custom literal for representing distances in meters
constexpr long double operator"" _m(long double distance) {
    return distance; // Return the distance in meters
}

void Sample_UserDefinedLiterals()
{
    // Example of using the user-defined literal for meters
    long double distance = 5.0_m; // Use the custom literal to represent a distance of 5 meters
    std::cout << "Distance in meters: " << distance << " m" << std::endl; // Output: Distance in meters: 5 m
}


// std::integer_sequence is a utility that represents a compile-time sequence of integers, which can be useful for template metaprogramming and for generating code based on a sequence of indices.
template <std::size_t... Indices>
using IndexSequence = std::integer_sequence<std::size_t, Indices...>;

// Example of using std::integer_sequence to generate a sequence of indices for a tuple
template <typename... Types>
using TupleIndexSequence = IndexSequence<std::index_sequence_for<Types...>::value...>;

void Sample_IntegerSequence()
{
    // Example of using std::integer_sequence to generate a sequence of indices for a tuple
    using MyTuple = std::tuple<int, double, std::string>; // Define a tuple type with three different types
    using MyTupleIndices = TupleIndexSequence<int, double, std::string>; // Generate a sequence of indices for the tuple

    // The generated sequence will be 0, 1, 2 corresponding to the indices of the tuple elements
    std::cout << "Generated indices for MyTuple: ";
    ((std::cout << MyTupleIndices::value << " "), ...); // Output the generated indices
    std::cout << std::endl;
}

// null forward interators provide a way to create an iterator that does not point to any valid element, which can be useful for representing the end of a range or for creating sentinel values in algorithms that require iterators.
void Sample_NullForwardIterator()
{
    // Example of using a null forward iterator to represent the end of a range
    std::vector<int> vec = {1, 2, 3, 4, 5}; // Create a vector of integers
    auto nullIterator = std::vector<int>::iterator(); // Create a null forward iterator (default-constructed iterator)

    std::cout << "Null forward iterator points to: " << (nullIterator == vec.end() ? "end of vector" : "valid element") << std::endl; // Output that the null iterator points to the end of the vector
}