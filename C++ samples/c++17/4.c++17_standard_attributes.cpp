#include <iostream>
#include <stdexcept>

// standard attributes allow you to specify additional information about code elements, such as deprecation, fallthrough, nodiscard, and more, which can help improve code safety and maintainability.
[[nodiscard]] int Sample_Nodiscard() {
    return 42; // This function is marked as [[nodiscard]], which means that the compiler will generate a warning if the return value is discarded
}

[[deprecated("This function is deprecated and should not be used.")]] void OldFunction() {
    std::cout << "This is an old function." << std::endl;
}

[[maybe_unused]] void Sample_MaybeUnused() {
    // This function is marked as [[maybe_unused]], which means that the compiler will not generate a warning if it is not used
    std::cout << "This function may be unused." << std::endl;
}

[[noreturn]] void Sample_Noreturn() {
    throw std::runtime_error("This function does not return.");
    // [[noreturn]] indicates that this function will not return to the caller.
}

[[carries_dependency]] void Sample_CarriesDependency() {
    // [[carries_dependency]] is used to optimize memory operations in multi-threaded environments.
    // It is primarily a hint to the compiler and does not affect runtime behavior.
}

void Sample_Fallthrough() {
    int value = 1;
    switch (value) {
        case 1:
            std::cout << "Case 1" << std::endl;
            [[fallthrough]]; // This indicates that the fallthrough from case 1 to case 2 is intentional
        case 2:
            std::cout << "Case 2" << std::endl;
            break;
        default:
            std::cout << "Default case" << std::endl;
            break;
    }
}   

void Sample_Deprecated() {
    OldFunction(); // This will generate a warning because OldFunction is marked as deprecated
}


// type traits and compile-time utilities provide a way to perform type introspection and manipulation at compile time
// which can be useful for writing generic code and for optimizing performance by enabling certain operations to be performed at compile time rather than at runtime.
void Sample_TypeTraitsCPP17()
{
    // Example of using std::is_same to check if two types are the same
    std::cout << "Is int the same as int? " << std::boolalpha << std::is_same<int, int>::value << std::endl; // Output: Is int the same as int? true
    std::cout << "Is int the same as double? " << std::boolalpha << std::is_same<int, double>::value << std::endl; // Output: Is int the same as double? false

    // Example of using std::is_integral to check if a type is an integral type
    std::cout << "Is int an integral type? " << std::boolalpha << std::is_integral<int>::value << std::endl; // Output: Is int an integral type? true
    std::cout << "Is double an integral type? " << std::boolalpha << std::is_integral<double>::value << std::endl; // Output: Is double an integral type? false

    // is_invocable is a type trait that checks if a given type can be invoked as a function with a specified set of arguments, which can be useful for writing generic code that can work with different types of callable objects, such as functions, function pointers, and lambda expressions.
    auto lambda = [](int x) { return x * 2; }; // Define a lambda function that takes an int and returns its double
    std::cout << "Is the lambda invocable with an int? " << std::boolalpha 
    << std::is_invocable<decltype(lambda), int>::value << std::endl; // Output: Is the lambda invocable with an int? true
    std::cout << "Is the lambda invocable with a double? " << std::boolalpha 
    << std::is_invocable<decltype(lambda), double>::value << std::endl; // Output: Is the lambda invocable with a double? false

    // is_swappable is a type trait that checks if two types can be swapped using std::swap, which can be useful for writing generic code that can work with different types of objects and for optimizing performance by enabling certain operations to be performed at compile time rather than at runtime.
    std::cout << "Is int swappable? " << std::boolalpha << std::is_swappable<int>::value << std::endl; // Output: Is int swappable? true
    std::cout << "Is std::string swappable? " << std::boolalpha 
    << std::is_swappable<std::string>::value << std::endl; // Output: Is std::string swappable? true
}