#include <iostream>

// binary literals and digit separators are new features in C++14 that improve the readability of numeric literals.
void Sample_BinaryLiteralsAndDigitSeparators()
{
    // Example of using binary literals and digit separators to improve readability of numeric literals
    int binaryValue = 0b101010; // Binary literal representing the value 42
    int largeNumber = 1'000'000; // Using digit separators to improve readability of a large number

    std::cout << "Binary value: " << binaryValue << std::endl; // Output: Binary value: 42
    std::cout << "Large number: " << largeNumber << std::endl; // Output: Large number: 1000000
}

// lambda capture expressions allow you to specify how variables are captured in a lambda function
// provide more control over the behavior of the lambda and improve readability.
void Sample_LambdaCaptureExpressions()
{
    int x = 5;
    int y = 10;

    // Example of using lambda capture expressions to specify how variables are captured
    auto add = [x, &y]() {
        return x + y; // x is captured by value, y is captured by reference
    };

    std::cout << "Result of adding x and y: " << add() << std::endl; // Output: Result of adding x and y: 15

    y = 20; // Modifying y will affect the result of the lambda since it is captured by reference
    std::cout << "Result of adding x and modified y: " << add() << std::endl; // Output: Result of adding x and modified y: 25
}
