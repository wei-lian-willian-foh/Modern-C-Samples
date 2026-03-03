#include <iostream>
#include <vector>
#include <mdspan> // Required header

void Example_2D_Mdspan() {
    // A flat vector of 12 elements
    std::vector<int> data = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12};

    // View the data as a 3x4 matrix (3 rows, 4 columns)
    // We use CTAD (Constructor Template Argument Deduction) here
    auto matrix = std::mdspan(data.data(), 3, 4);

    // Access elements using the new C++23 multidimensional subscript
    matrix[1, 2] = 100; // Sets the element at row 1, col 2

    std::cout << "Element at [1,2]: " << matrix[1, 2] << "\n";
    std::cout << "Rows: " << matrix.extent(0) << ", Cols: " << matrix.extent(1) << "\n";

    // Traditional nested loop looks much cleaner now
    for (size_t i = 0; i < matrix.extent(0); ++i) {
        for (size_t j = 0; j < matrix.extent(1); ++j) {
            std::cout << matrix[i, j] << " ";
        }
        std::cout << "\n";
    }
}



//flat_map stores its data in contiguous sorted vectors. 
// This makes it significantly faster for lookups because it is "cache-friendly."
#include <iostream>
#include <flat_map> // New in C++23
#include <string>

void Example_FlatMap() {
    // 1. Initialization (similar to std::map)
    std::flat_map<int, std::string> registry = {
        {101, "Server_Alpha"},
        {404, "Not_Found_Service"},
        {200, "Gateway_Primary"}
    };

    // 2. Insertion: Maintains sorted order automatically
    registry[301] = "Redirect_Service";

    // 3. Lookup: Highly optimized for modern CPU caches
    if (auto it = registry.find(200); it != registry.end()) {
        std::cout << "ID 200 is: " << it->second << "\n";
    }

    // 4. Iteration: Extremely fast because memory is contiguous
    for (const auto& [id, name] : registry) {
        std::cout << id << " -> " << name << "\n";
    }
}

#include <flat_set>
#include <vector>
#include <algorithm>

void Example_FlatSet() {
    // You can initialize from an existing vector efficiently
    std::vector<int> raw_data = {5, 1, 9, 1, 3}; // Contains duplicates
    
    // std::flat_set will sort and remove duplicates during construction
    std::flat_set<int> sorted_unique_set(std::from_range, raw_data);

    // sorted_unique_set now contains {1, 3, 5, 9}
    bool has_five = sorted_unique_set.contains(5); // Returns true
}


// stacktrace
// can now include the stack trace in your log files for production crashes, 
// making it much easier to debug issues you can't reproduce locally.
#include <iostream>
#include <stacktrace> // New in C++23
#include <string>

void DeepFunction() {
    // Capture the current stack trace
    std::stacktrace trace = std::stacktrace::current();

    std::cout << "--- Error Detected! Stack Trace Below ---\n";
    
    // You can iterate through the trace entries
    for (const auto& entry : trace) {
        std::cout << "File: " << entry.source_file() 
                  << " | Line: " << entry.source_line() 
                  << " | Function: " << entry.description() << "\n";
    }
}

void IntermediateFunction(int x) {
    if (x < 0) DeepFunction();
}

int main() {
    IntermediateFunction(-1);
    return 0;
}

void LogError(std::string_view message) {
    auto trace = std::stacktrace::current();
    std::cerr << "Log: " << message << "\n" 
              << std::to_string(trace) << "\n";
}