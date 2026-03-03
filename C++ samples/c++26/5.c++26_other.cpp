#include <iostream>
#include <print>

void Sample_ErroneousBehavior() {
    // Previously: This is 'Undefined Behavior'. 'x' contains random garbage.
    //C++26: This is 'Erroneous Behavior'. 
    int x; 

    // The compiler is now required to initialize 'x' to a 
    // predictable "Erroneous" value (usually 0).
    
    // If you try to use it, modern static analysis and runtime 
    // checks in C++26 will flag this instantly.
    std::println("Value of uninitialized x: {}", x); 
}

struct LegacyBuffer {
    char data[1024]; // Uninitialized array
};

void ProcessBuffer() {
    LegacyBuffer buf; 
    // C++26 ensures 'buf.data' is filled with a fixed pattern 
    // (e.g., 0x00 or a specific trap value) instead of random RAM contents.
}




//print natively support utf-8 and other encodings
#include <print>

int main() {
    // Works perfectly in the C++26 out-of-the-box
    std::println("Current Status: 🟢 Online (User: {0})", "André"); 
}




//add_sat and sub_sat functions for safe arithmetic operations, 
// which can help prevent overflow and underflow errors when performing arithmetic operations on integers.
#include <numeric>

uint8_t val = 250;
uint8_t result = std::add_sat(val, 20); // Result is 255, NOT 14.




//linalg
//https://cppreference.net/cpp/numeric/linalg.html
#include <iostream>
#include <array>
#include <linalg>   // C++26 linear algebra header

int main() {
    // Define a 2x2 matrix and a 2D vector using std::mdspan
    std::array<double, 4> mat_data = { 1.0, 2.0,
                                       3.0, 4.0 };
    std::array<double, 2> vec_data = { 5.0, 6.0 };
    std::array<double, 2> result_data = { 0.0, 0.0 };

    // Create mdspan views (row-major layout)
    std::mdspan matrix(mat_data.data(), 2, 2);
    std::mdspan vector(vec_data.data(), 2);
    std::mdspan result(result_data.data(), 2);

    // Perform matrix-vector multiplication: result = matrix * vector
    std::linalg::matrix_vector_product(matrix, vector, result);

    // Output the result
    std::cout << "Result: [";
    for (size_t i = 0; i < result.extent(0); ++i) {
        std::cout << result(i);
        if (i + 1 < result.extent(0)) std::cout << ", ";
    }
    std::cout << "]\n";

    return 0;
}


// simd
// https://en.cppreference.com/w/cpp/header/simd.html
#include <iostream>
#include <simd>       // C++26 SIMD header
#include <vector>
#include <algorithm>  // for std::min

int main() {
    // Example data
    std::vector<float> a = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f};
    std::vector<float> b = {8.0f, 7.0f, 6.0f, 5.0f, 4.0f, 3.0f, 2.0f, 1.0f};
    std::vector<float> result(a.size());

    using simd_t = std::simd<float>; // SIMD type for float
    constexpr std::size_t simd_size = simd_t::size(); // elements processed in parallel

    std::size_t i = 0;
    for (; i + simd_size <= a.size(); i += simd_size) {
        // Load SIMD chunks
        simd_t va(&a[i], std::element_aligned);
        simd_t vb(&b[i], std::element_aligned);

        // Perform vectorized addition
        simd_t vr = va + vb;

        // Store result back to memory
        vr.copy_to(&result[i], std::element_aligned);
    }

    // Handle remaining elements (tail)
    for (; i < a.size(); ++i) {
        result[i] = a[i] + b[i];
    }

    // Output results
    std::cout << "Result: ";
    for (float val : result) {
        std::cout << val << " ";
    }
    std::cout << "\n";

    return 0;
}



// debugging
// https://www.en.cppreference.com/w/cpp/header/debugging.html
#include <iostream>
#include <debugging> // C++26 debugging utilities
#include <stdexcept>

int main() {
    try {
        std::cout << "Starting program...\n";

        // Check if a debugger is attached
        if (std::is_debugger_present()) {
            std::cout << "Debugger detected.\n";
        } else {
            std::cout << "No debugger detected.\n";
        }

        // Simulate a condition where we want to break into the debugger
        int value = 42;
        if (value == 42) {
            std::cout << "Triggering breakpoint...\n";
            std::breakpoint(); // Execution will pause if a debugger is attached
        }

        // Simulate an error
        throw std::runtime_error("Something went wrong!");

    } catch (const std::exception& ex) {
        std::cerr << "Error: " << ex.what() << "\n";

        // Optional: break into debugger on exception
        if (std::is_debugger_present()) {
            std::cout << "Breaking into debugger due to exception...\n";
            std::breakpoint();
        }
    }

    std::cout << "Program ended.\n";
    return 0;
}
