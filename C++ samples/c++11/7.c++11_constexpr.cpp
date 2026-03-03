#include <iostream>
// Example of using constexpr to define a compile-time function
constexpr int square(int x) {
    return x * x;
}

// constexpr enabled compile-time evaluation of functions and variables. 
// It allows you to define functions and variables that can be evaluated at compile time
// which can lead to improved performance and reduced runtime overhead.
void Sample_Constexpr()
{
    // Example of using constexpr to define a compile-time constant variable
    constexpr int maxSize = 100; // maxSize is a compile-time constant

    // The result of the square function can be evaluated at compile time
    constexpr int result = square(5); // result is evaluated to 25 at compile time



    int number = 4; // run-time init

    // The result of the square function can also be evaluated at runtime
    int runtimeResult = square(number); // runtimeResult is evaluated at runtime based on user input
}

void Sample_ConstVsConstexpr()
{
    //write a segment of code to compare const variable vs constexpr variable
    const int runtime_const = std::rand(); // OK: runtime init
    constexpr int compile_const = 42; // OK: compile-time init
    constexpr int invalid = std::rand(); // ERROR: not compile-time

    //runtime_const havent init when try to assign value to constexpr variable
    constexpr int new_variable = runtime_const;
    constexpr int new_variable2 = compile_const;

    //both variable already init when try to assign value to const variable
    const int new_variable = runtime_const;
    const int new_variable2 = compile_const;
}