//ref: https://stackoverflow.com/questions/13346879/const-vs-constexpr-on-variables
#include <cassert>
#include <type_traits> // for std::is_integral

// Example of using static_assert to perform a compile-time assertion
template <typename T>
void checkIntegral() {
    static_assert(std::is_integral<T>::value, "T must be an integral type"); // This will cause a compile-time error if T is not an integral type
}

void Sample_StaticAssert()
{
    checkIntegral<int>(); // This will compile successfully because int is an integral type
    checkIntegral<double>(); // This will cause a compile-time error because double is not an integral type
}

// static_assert is a powerful tool for enforcing constraints on template parameters and ensuring that certain conditions are met at compile time, which can help improve code safety and correctness.
void Sample_StaticAssertWithConstExpr()
{
    constexpr int value = 10;
    static_assert(value > 0, "Value must be greater than 0"); // This will compile successfully because value is greater than 0
    static_assert(value < 0, "Value must be less than 0"); // This will cause a compile-time error because value is not less than 0

    int runtime_value = 100;
    static_assert(runtime_value < 0, "Value must be less than 0"); // cannot compile, static_assert must use with constexpr value
    assert(runtime_value < 0, "Value must be less than 0"); // This will cause a run-time error
}