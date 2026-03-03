#include <iostream>
// inline variables allow you to define variables that have external linkage but are defined in a header file
// which can help reduce the need for separate source files and improve code organization.
inline int globalCounter = 0; // Define an inline variable that can be used across multiple translation units without violating the One Definition Rule (ODR)

void Sample_InlineVariable()
{
    // Example of using an inline variable to maintain a global counter
    globalCounter++; // Increment the global counter
    std::cout << "Global counter value: " << globalCounter << std::endl; // Output the current value of the global counter
}

// selection statements with initializers allow you to declare and initialize variables within the condition of an if or switch statement, which can improve code readability and reduce the scope of variables.
void Sample_SelectionWithInitializer()
{
    // Example of using an if statement with an initializer
    if (int x = 10; x > 5) {
        std::cout << "x is greater than 5: " << x << std::endl; // Output: x is greater than 5: 10
    } else {
        std::cout << "x is not greater than 5: " << x << std::endl;
    }
    // The variable x is only in scope within the if statement, which can help prevent accidental use of x outside of its intended context.
}


// guaranteed copy elision allows the compiler to optimize away unnecessary copy and move operations, 
// which can improve performance by eliminating the overhead associated with copying and moving objects.
struct MyStruct {
    int value;
};

MyStruct CreateMyStruct() {
    return MyStruct{42}; // This will be guaranteed to be elided, meaning that no copy or move operations will occur when returning the MyStruct object
}

int main() {
    MyStruct myStruct = CreateMyStruct(); // The MyStruct object is created directly in the location where it will be used, without any intermediate copies or moves
    std::cout << "Value in MyStruct: " << myStruct.value << std::endl; // Output: Value in MyStruct: 42
    return 0;
}



// class template argument deduction allows the compiler to automatically deduce the template arguments for class templates based on the constructor arguments, which can simplify code and improve readability.
template <typename T>
class MyClass {
public:
    MyClass(T value) : value_(value) {}
    void Print() const { std::cout << "Value: " << value_ << std::endl; }
private:
    T value_;
};

void Sample_ClassTemplateArgumentDeduction()
{
    // Example of using class template argument deduction to create an instance of MyClass without specifying the template argument
    MyClass myObject(42); // The compiler deduces that T is int based on the constructor argument
    myObject.Print(); // Output: Value: 42

    MyClass anotherObject(std::string("Hello")); // The compiler deduces that T is std::string based on the constructor argument
    anotherObject.Print(); // Output: Value: Hello
}