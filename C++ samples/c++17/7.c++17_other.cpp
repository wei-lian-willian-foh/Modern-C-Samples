#include <iostream>
#include <optional> // for std::optional
#include <variant> // for std::variant
#include <any> // for std::any
#include <string_view> // for std::string_view
#include <filesystem> // for std::filesystem
#include <execution> // for std::execution

// fold expressions provide a concise way to apply a binary operator to a parameter pack, which can simplify code that involves variadic templates and parameter packs.
template <typename... Args>
void Sample_FoldExpression(Args... args)
{
    // Example of using a fold expression to sum a parameter pack
    auto sum = (args + ...); // Fold expression to sum all arguments
    std::cout << "Sum of arguments: " << sum << std::endl;
}


// optional is a utility that represents an optional value, which can be used to indicate the presence or absence of a value without using pointers or special sentinel values.
void Sample_Optional()
{
    // Example of using std::optional to represent an optional value
    std::optional<int> optionalValue; // Create an optional that does not contain a value

    if (!optionalValue.has_value()) {
        std::cout << "optionalValue does not contain a value." << std::endl;
    }

    optionalValue = 42; // Assign a value to the optional

    if (optionalValue.has_value()) {
        std::cout << "optionalValue contains a value: " << optionalValue.value() << std::endl; // Output: optionalValue contains a value: 42
    }
}

// std::variant is a type-safe union that can hold one of several types, which can be used to represent a value that can be one of several different types without the need for inheritance or type erasure techniques.
void Sample_Variant()
{
    // Example of using std::variant to represent a value that can be one of several types
    std::variant<int, std::string> myVariant; // Create a variant that can hold either an int or a string

    myVariant = 42; // Assign an integer value to the variant

    if (std::holds_alternative<int>(myVariant)) {
        std::cout << "myVariant holds an int: " << std::get<int>(myVariant) << std::endl; // Output: myVariant holds an int: 42
    }

    myVariant = std::string("Hello"); // Assign a string value to the variant

    if (std::holds_alternative<std::string>(myVariant)) {
        std::cout << "myVariant holds a string: " << std::get<std::string>(myVariant) << std::endl; // Output: myVariant holds a string: Hello
    }

    if (std::holds_alternative<int>(myVariant)) {
        std::cout << "myVariant holds a int: " << std::get<int>(myVariant) << std::endl;
    } else {
        std::cout << "myVariant does not hold a int." << std::endl; // Output: myVariant does not hold a int.
    }
}

// std::any is a type-safe container for single values of any type, which can be used to store values of different types in a type-safe manner without the need for inheritance or type erasure techniques.
void Sample_Any()
{
    // Example of using std::any to store values of different types
    std::any myAny; // Create an any object that can hold a value of any type

    myAny = 42; // Assign an integer value to the any object

    if (myAny.type() == typeid(int)) {
        std::cout << "myAny holds an int: " << std::any_cast<int>(myAny) << std::endl; // Output: myAny holds an int: 42
    }

    myAny = std::string("Hello"); // Assign a string value to the any object

    if (myAny.type() == typeid(std::string)) {
        std::cout << "myAny holds a string: " << std::any_cast<std::string>(myAny) << std::endl; // Output: myAny holds a string: Hello
    }

    try {
        double value = std::any_cast<double>(myAny); // Attempt to cast the any object to a double
        std::cout << "myAny holds a double: " << value << std::endl;
    } catch (const std::bad_any_cast& e) {
        std::cout << "Failed to cast myAny to double: " << e.what() << std::endl; // Output: Failed to cast myAny to double: bad any cast
    }
}

// std::filesystem is a library for working with files and directories, which provides a modern and portable way to handle file system operations such as creating, deleting, and manipulating files and directories.
void Sample_Filesystem()
{
    // Example of using std::filesystem to create a directory and check if it exists
    std::filesystem::path dirPath = "example_directory"; // Define a path for the directory

    if (!std::filesystem::exists(dirPath)) {
        std::filesystem::create_directory(dirPath); // Create the directory if it does not exist
        std::cout << "Directory created: " << dirPath << std::endl; // Output: Directory created: example_directory
    } else {
        std::cout << "Directory already exists: " << dirPath << std::endl; // Output: Directory already exists: example_directory
    }
}
