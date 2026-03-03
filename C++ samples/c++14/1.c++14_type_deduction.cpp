// auto: C++14 allows the use of auto in function return types and lambda parameters, enabling more concise and readable code.
// decltype(auto): Used to deduce the exact type of an expression, including references and cv-qualifiers.
// generic lambdas: C++14 allows lambdas to have auto parameters, making them more flexible and reusable.
// return type deduction: C++14 allows the compiler to deduce the return type of a function automatically, reducing boilerplate code.

#include <iostream>

//Generic lambdas allow you to define lambda functions that can accept parameters of any type, making them more flexible and reusable.
void Sample_GenericLambdas()
{
    // Example of using a generic lambda to define a function that can accept parameters of any type
    auto add = [](auto a, auto b) {
        return a + b;
    };

    std::cout << "Adding integers: " << add(5, 10) << std::endl; // Output: Adding integers: 15
    std::cout << "Adding doubles: " << add(3.14, 2.71) << std::endl; // Output: Adding doubles: 5.85
    std::cout << "Adding strings: " << add(std::string("Hello, "), std::string("world!")) << std::endl; // Output: Adding strings: Hello, world!
}

// Return type deduction allows the compiler to deduce the return type of a function automatically, reducing boilerplate code and improving readability.
auto Sample_ReturnTypeDeduction() {
    // Example of using return type deduction to define a function that returns the sum of two numbers
    auto add = [](auto a, auto b) {
        return a + b; // The return type is deduced based on the types of a and b
    };

    return add(5, 10); // The return type of this function will be deduced to be int
}

// decltype(auto) is used to deduce the exact type of an expression, including references and cv-qualifiers.
void Sample_DecltypeAuto()
{
    int x = 5;
    decltype(x) a = x; // a is deduced to be of type int
    a = 10; // Modifying a will not affect x

    decltype(auto) ref = x; // ref is deduced to be of type int& (reference to int)
    ref = 10; // Modifying ref will also modify x

    std::cout << "Value of x after modifying ref: " << x << std::endl; // Output: Value of x after modifying ref: 10
}