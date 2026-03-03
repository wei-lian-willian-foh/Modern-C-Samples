#include <iostream>
#include <vector>
#include <ranges>
#include <string>

void Example_Zip() {
    std::vector names = {"Alice", "Bob", "Charlie"};
    std::vector scores = {95, 88, 92};

    // Iterates until the shortest range is exhausted
    for (auto const& [name, score] : std::views::zip(names, scores)) {
        std::cout << name << " scored " << score << "\n";
    }
}

void Example_Enumerate() {
    std::vector fruits = {"Apple", "Banana", "Cherry"};

    for (auto const& [index, fruit] : std::views::enumerate(fruits)) {
        std::cout << "Item #" << index << " is " << fruit << "\n";
    }
}

void Example_Chunk() {
    std::vector data = {1, 2, 3, 4, 5, 6, 7};

    // Split data into groups of 3
    for (auto const& batch : data | std::views::chunk(3)) {
        std::cout << "Batch: ";
        for (auto const& val : batch) std::cout << val << " ";
        std::cout << "\n";
    }
    // Output:
    // Batch: 1 2 3 
    // Batch: 4 5 6 
    // Batch: 7 
}


#include <iostream>
#include <vector>
#include <ranges>
#include <algorithm>
#include <map>

void Example_RangesTo() {
    std::vector<int> numbers = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    // 1. Filter even numbers
    // 2. Square them
    // 3. Convert directly to a std::vector
    auto processed = numbers
        | std::views::filter([](int n) { return n % 2 == 0; })
        | std::views::transform([](int n) { return n * n; })
        | std::ranges::to<std::vector>();

    // 'processed' is now a real std::vector<int> containing {4, 16, 36, 64, 100}
    for (int n : processed) std::cout << n << " ";
}

void Map_Conversion() {
    std::vector<int> ids = { 101, 102, 103 };
    std::vector<std::string> names = { "Alice", "Bob", "Charlie" };

    // Zip them into pairs and convert to a Map
    auto userMap = std::views::zip(ids, names)
        | std::ranges::to<std::map<int, std::string>>();

    std::cout << "User 102: " << userMap.at(102) << std::endl;
}

void Nested_Conversion() {
    std::vector<int> flat_data = { 1, 2, 3, 4, 5, 6 };

    // Split into chunks of 2 and convert to a vector of vectors
    auto matrix = flat_data
        | std::views::chunk(2)
        | std::ranges::to<std::vector<std::vector<int>>>();

    // matrix[0] is {1, 2}
    // matrix[1] is {3, 4}
}