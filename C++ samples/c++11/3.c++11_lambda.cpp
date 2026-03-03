#include <iostream>
#include <functional>
#include <vector>

// Lambda expressions are a powerful feature in C++ that allow you to define anonymous functions directly in the place where they are needed.
void Sample_Lambda()
{
    // Example of using a lambda expression to define an anonymous function
    auto add = [](int a, int b) {
        return a + b;
        };

    int result = add(5, 10); // result is 15
    std::cout << "The result of adding 5 and 10 is: " << result << std::endl;
}

void Sample_LambdaFind()
{
    //this code segment use lambda function to find the first element in vector that satisfy certain condition
    std::vector<int> nums = { 10, 20, 30, 25, 40 };
    auto it = std::find_if(nums.begin(), nums.end(), [](int n) { return n > 25; });

    if (it != nums.end())
        std::cout << "First >25: " << *it << "\n";
}