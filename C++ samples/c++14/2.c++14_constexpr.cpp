#include <iostream>

// relaxed constexpr restrictions in C++14 allow for more complex computations to be performed at compile time, which can lead to improved performance and reduced runtime overhead.
constexpr int factorial(int n) {
    return n <= 1 ? 1 : n * factorial(n - 1); // This recursive function can now be evaluated at compile time in C++14
}

int main() {
    std::cout << "Factorial of 5: " << factorial(5) << std::endl; // Output: Factorial of 5: 120
    return 0;
}

//variable templates allow you to define templates for variables, which can be useful for creating compile-time constants or for defining type traits.
template <typename T>
constexpr T pi = T(3.1415926535897932385); // Variable template for pi, which can be used with different types (e.g., float, double, long double)

void Sample_VariableTemplates()
{
    // Example of using a variable template to define a compile-time constant for pi
    std::cout << "Value of pi as double: " << pi<double> << std::endl; // Output: Value of pi as double: 3.14159...
    std::cout << "Value of pi as float: " << pi<float> << std::endl; // Output: Value of pi as float: 3.14159f
}