#include <iostream>

// immediate functions (consteval) allow you to define functions that are evaluated at compile time, 
// which can be used for compile-time computations and optimizations.
consteval int Sample_ConstevalFunction(int x) {
    return x * x; // This function will be evaluated at compile time when called with a constant expression
}

constexpr int Sample_ConstexprFunction(int x) {
    return x * x; // This function can be evaluated at compile time if called with a constant expression, but can also be called at runtime
}

void Sample_Consteval()
{
    constexpr int result = Sample_ConstevalFunction(5); // result is evaluated to 25 at compile time
    std::cout << "Result of consteval function: " << result << std::endl; // Output: Result of consteval function: 25
}

// constinit allows you to declare variables that must be initialized at compile time, 
// which can help ensure that certain variables are initialized before they are used and can improve code safety.
constinit int globalCounter = 0; // globalCounter must be initialized at compile time

void Sample_Constinit()
{
    // compile error: constinit variable cannot be initialized within function scope
    constinit int anotherGlobalCounter = 0;

    globalCounter++; // Increment the global counter
    std::cout << "Global counter value: " << globalCounter << std::endl; // Output the current value of the global counter
}

int main()
{
    Sample_Consteval(); // Call the function to demonstrate consteval
    Sample_Constinit(); // Call the function to demonstrate constinit

    int example2 = 10;
    // This will cause a compile-time error because example2 is not a constant expression
	Sample_ConstevalFunction(example2); 
    // This will work because Sample_ConstexprFunction can be evaluated at runtime
	Sample_ConstexprFunction(example2); 

	constexpr int example3 = 100;
	// This will work because example3 is a constant expression
	Sample_ConstevalFunction(example3);
	// This will also work because example3 is a constant expression
	Sample_ConstexprFunction(example3);
    return 0;
}
