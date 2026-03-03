#include <iostream>
#include <concepts> // for concepts

// concepts allow you to specify constraints on template parameters, which can help improve code readability, maintainability, and error messages.
// https://en.cppreference.com/w/cpp/header/concepts.html
template <typename T>
concept Incrementable = requires(T x) {
    { x++ } -> std::same_as<T>;
    { ++x } -> std::same_as<T&>;
};

template <typename T>
concept FloatingPointIncrementable = requires(T x) {
    { 0.1 } -> std::same_as<T>;
    { x++ } -> std::same_as<T>;
    { ++x } -> std::same_as<T&>;
};

//template <typename T>
//concept FloatingPointIncrementable = std::floating_point<T> && Incrementable<T>;


void Sample_Concepts()
{
    // Example of using a concept to constrain a template parameter
    auto increment = [](Incrementable auto& x) {++x; };
    auto fincrement = [](FloatingPointIncrementable auto& x) {++x; };

    int a = 5;
    increment(a); 

    double b = 3.14;
    increment(b);

    // This will compile successfully because double satisfies the FloatingPointIncrementable concept
    fincrement(b);
    // This will cause a compile-time error because int does not satisfy the FloatingPointIncrementable concept
	fincrement(a); 
}

//constraints
template <typename T>
concept FloatingPointIncrementable2 = std::floating_point<T> && Incrementable<T>;

template <typename T> requires FloatingPointIncrementable2<T>
T float_increment(T x) {
    return ++x;
}

//build error
FloatingPointIncrementable2 float_increment2(FloatingPointIncrementable2 x) {
    return ++x;
}

void Sample_Constraint()
{
    // Example of using a concept to constrain a template parameter
    auto increment = [](Incrementable auto& x) {++x; };
    auto fincrement = [](FloatingPointIncrementable2 auto& x) {++x; };

    int a = 5;
    increment(a); 

    double b = 3.14;
    increment(b);

    // This will compile successfully because double satisfies the FloatingPointIncrementable concept
    float_increment(b);
    // This will cause a compile-time error because int does not satisfy the FloatingPointIncrementable concept
    float_increment(a);
}


// atomic constraints
