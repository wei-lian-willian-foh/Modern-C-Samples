#include <iostream>

// lambda support template parameter lists allow you to specify template parameters for lambda expressions, which can provide more flexibility and control over the behavior of lambdas.
template <typename T>
void Sample_LambdaTemplateParameterLists()
{
    auto lambda = []<typename U>(U value) {
        return value;
    };

    auto lambda_add = []<typename U>(U value1, U value2) {
        return value1 + value2;
    };

    std::cout << "Lambda result: " << lambda(T{}) << std::endl;
    std::cout << "Lambda add result: " << lambda_add(1, 2) << std::endl;
    std::cout << "Lambda add result: " << lambda_add(1.3, 2.3) << std::endl;
}

class SampleClass
{
private:
    int x = 0;

public:
    // c++20 lambda updated capture clauses allow you to specify how variables are captured in a lambda expression, 
    // which can provide more control over the behavior of lambdas.
    void Sample_LambdaUpdatedCaptureClauses()
    {
        int y = 0;

        // [=, this] captures all variables by value and the current object by reference, 
        // allowing you to access member variables and functions of the current object within the lambda. 
        auto lambda = [=, this]() {
			this->x = 5; // Modifying member variable x of the current object
            std::cout << "Value of x: " << this->x << std::endl; // current object is captured by reference
            // You can also access member variables and functions of the current object using 'this'
            };

        // [&] captures all variables by reference
        auto lambda_capture_all = [&]() {
            y = 10;
			x = 5; // Modifying member variable x of the current object
            std::cout << "Value of x: " << x << std::endl; // x is captured by reference
            std::cout << "Value of y: " << y << std::endl; // y is captured by reference
            };

        // [&] captures all variables by reference, current object by value
        auto lambda_capture_all2 = [&, *this]() {
            y = 10;
            x = 5; // Modifying member variable x of the current object
            std::cout << "Value of x: " << x << std::endl; // x is captured by reference
            std::cout << "Value of y: " << y << std::endl; // y is captured by reference
            };

        auto lambda_pass_by_value = [=, *this]() {
            y = 10; //compile-error, the variable is passed by value and non-modifiable
            x = 5; //compile-error, the variable is passed by value and non-modifiable
            std::cout << "Value of x: " << x << std::endl;
            };
    }
};


int main()
{
    Sample_LambdaTemplateParameterLists<int>();
    SampleClass sample;
    sample.Sample_LambdaUpdatedCaptureClauses();
    return 0;
}