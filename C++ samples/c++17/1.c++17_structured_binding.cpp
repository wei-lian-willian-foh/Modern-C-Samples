#include <iostream>
#include <string> // for std::string
#include <tuple>

// structured bindings allow you to unpack tuples, pairs, and structs into individual variables in a more concise and readable way.
void Sample_StructuredBindings()
{
    // Example of using structured bindings to unpack a tuple into individual variables
    std::tuple<int, std::string, double> myTuple = std::make_tuple(42, "Hello", 3.14); // Create a tuple with three different types

    auto [myInt, myString, myDouble] = myTuple; // Unpack the tuple into individual variables

    std::cout << "Integer: " << myInt << std::endl; // Output: Integer: 42
    std::cout << "String: " << myString << std::endl; // Output: String: Hello
    std::cout << "Double: " << myDouble << std::endl; // Output: Double: 3.14
}

void Sample_StructuredBindingsWithStruct()
{
    // Example of using structured bindings to unpack a struct into individual variables
    struct Person {
        std::string name;
        int age;
        double height;
    };
    Person person{"Alice", 30, 5.5}; // Create an instance of the Person struct
    auto [name, age, height] = person; // Unpack the struct into individual variables
    std::cout << "Name: " << name << std::endl; // Output: Name: Alice
    std::cout << "Age: " << age << std::endl; // Output: Age: 30
    std::cout << "Height: " << height << std::endl; // Output: Height: 5.5
}

void Sample_StructuredBindingsWithPair()
{
    // Example of using structured bindings to unpack a pair into individual variables
    std::pair<std::string, int> myPair = std::make_pair("Bob", 25); // Create a pair with a string and an integer
    auto [name, age] = myPair; // Unpack the pair into individual variables
    std::cout << "Name: " << name << std::endl; // Output: Name: Bob
    std::cout << "Age: " << age << std::endl; // Output: Age: 25
}