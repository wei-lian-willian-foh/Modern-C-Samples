#include <ranges> // for ranges
#include <vector>
#include <iostream>

// std::ranges provide a new way to work with sequences of elements, 
// which can simplify code that involves iterating over containers and performing transformations.
void Sample_Ranges()
{
    // Example of using std::ranges to filter and transform a vector of integers
    std::vector<int> numbers = { 1, 2, 3, 4, 5, 6 };

    auto evenNumbers = numbers | std::views::filter([](int n) { return n % 2 == 0; }); // Filter even numbers
    auto squaredEvenNumbers = evenNumbers | std::views::transform([](int n) { return n * n; }); // Square the even 

    std::cout << "Squared even numbers: ";
    for (int n : squaredEvenNumbers) {
        std::cout << n << " "; // Output: Squared even numbers: 4 16 36
    }
    std::cout << std::endl;

    auto sampleMultiChain = numbers
        | std::views::filter([](auto n) {return n % 2 == 1; })
        | std::views::transform([](auto n) {return -n; });

    std::cout << "Negative odd numbers: ";
    for (auto n : sampleMultiChain) {
        std::cout << n << " "; // Output: Squared even numbers: -1 -3 -5
    }
    std::cout << std::endl;
}

int main()
{
    Sample_Ranges();
}