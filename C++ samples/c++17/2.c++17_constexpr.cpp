#include <iostream>
#include <type_traits>

// if constexpr is a compile-time conditional statement that allows you to write code that is conditionally compiled based on compile-time conditions, which can help improve performance and reduce code bloat.
template <typename T>
void Sample_IfConstexpr(T value)
{
    if constexpr (std::is_integral_v<T>) {
        std::cout << "Value is an integral type: " << value << std::endl;
    }
    else {
        std::cout << "Value is not an integral type: " << value << std::endl;
    }
}