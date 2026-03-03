#include <vector>
// Type deduction allows the compiler to automatically deduce the type of a variable based on its initializer
// which can simplify code and improve readability.

void Sample_TypeDeduction()
{
    auto x = 5; // x is deduced to be of type int
    auto y = 3.14; // y is deduced to be of type double
    auto z = "Hello"; // z is deduced to be of type const char*

    // Type deduction can also be used with templates and functions
    std::vector<int> vec = { 1, 2, 3, 4, 5 };
    auto it = vec.begin(); // it is deduced to be of type std::vector<int>::iterator

    // Type deduction can also be used with lambda expressions
    auto lambda = [](int a, int b) { return a + b; }; // lambda is deduced to be of type std::function<int(int, int)>

    // Type deduction can also be used with decltype to deduce the type of an expression
    decltype(x) a = x; // a is deduced to be of type int
}

void Sample_TypeDeduction_Reference()
{
    // Type deduction can also be used with references
    int x = 5;
    auto& ref = x; // ref is deduced to be of type int& (reference to int)

    // Type deduction can also be used with const references
    const auto& constRef = x; // constRef is deduced to be of type const int& (const reference to int)

    decltype(constRef) anotherRef = ref; // anotherRef is deduced to be of type const int& (const reference to int)
}


int subtract(int a, int b) {
    return a - b;
}

// Type deduction can also be used to deduce the return type of a function based on the types of the parameters.
void Sample_TypeDeduction_Function() {
    decltype(subtract(0, 0)) result = subtract(5, 10);  // result is of type 'int'
}


// Type deduction can also be used in function templates to deduce the return type based on the types of the parameters.
template <typename T1, typename T2>
auto add(T1 a, T2 b) -> decltype(a + b) {
    return a + b;
}

int main() {
    add(5, 10.5);
    return 0;
}