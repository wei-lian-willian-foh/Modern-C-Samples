#include <iostream>

// if consteval, conditionally compile code based on condition
consteval int OnlyAtCompileTime() { return 42; }

constexpr int FlexibleFunction(int n) {
    if consteval {
        return OnlyAtCompileTime(); // Valid in C++23!
    }
    else {
        return n * 2;
    }
}


//constexpr functions support complex structure (like vector) and dynamic memory during compile time
constexpr int GetCalculatedValue() {
    auto p = std::make_unique<int>(100); // Valid in C++23
    return *p * 2;
}
static_assert(GetCalculatedValue() == 200);


#include <array>

// A constexpr function that uses a local static constexpr variable
constexpr int GetFactorial(int n) {
    // C++23 allows static constexpr inside constexpr functions!
    // This table is built once at compile-time.
    static constexpr std::array<int, 13> lookupTable = {
        1, 1, 2, 6, 24, 120, 720, 5040, 40320, 362880, 3628800, 39916800, 479001600
    };

    if (n < 0 || n > 12) return -1; // Error handling
    return lookupTable[n];
}

int main() {
    // This is resolved entirely during compilation
    constexpr int result = GetFactorial(5);

    std::cout << "Factorial of 5 is: " << result << std::endl;
    return 0;
}