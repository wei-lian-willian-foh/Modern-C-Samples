// c++ 23 introduces several new language features and standard library enhancements, including pattern matching, constexpr virtual functions, and more.
// Some of the key features include:
// pattern matching: Allow you to match values against patterns, which can simplify code that involves complex data structures and control flow.
// constexpr virtual functions: Allow you to declare virtual functions as constexpr, which can enable compile-time polymorphism and improve performance in certain cases.
// consteval and constinit: Allow you to declare functions and variables that must be evaluated or initialized at compile time, which can help improve code safety and performance.
// lambda support template parameter lists: Allow you to specify template parameters for lambda expressions, which can provide more flexibility and control over the behavior of lambdas.
// c++23 also includes several other features and improvements, such as improved support for coroutines, new standard library algorithms, and more.

//#include <iostream>and improvements, such as improved support for coroutines, new standard library algorithms, and more.

#include <iostream>

//explicit object parameter

struct MyClass {
    int value;

    void print(this MyClass& self) { // Explicit object parameter
        std::cout << "Value: " << self.value << std::endl;
    }
};

int main() {
    MyClass obj{42};
    obj.print(); // Calls the member function
    return 0;
}


// multidimensional subscript operator
#include <iostream>

struct Matrix {
    int data[3][3];

    int& operator()(int row, int col) { // Multidimensional subscript operator
        return data[row][col];
    }

    int& operator[](int row, int col) const {
        return data[row][col];
    }
};

int main() {
    Matrix matrix;
    matrix(0, 0) = 1; // Use the multidimensional subscript operator to set a value
    std::cout << "Value at (0, 0): " << matrix[0, 0] << std::endl; // Output: Value at (0, 0): 1
    return 0;
}


