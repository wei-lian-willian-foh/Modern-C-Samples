#include <chrono>
#include <regex>

// C++11 introduced several new standard library features that provide additional functionality and convenience for developers.
// Some of the key features include:
// std::chrono: A library for working with time and durations, which provides a more modern and flexible way to handle time-related operations compared to the old C-style time functions.
// std::regex: A library for working with regular expressions, which provides powerful tools for pattern matching and text manipulation.


void Sample_Chrono()
{
    // Example of using std::chrono to work with time and durations
    auto start = std::chrono::high_resolution_clock::now(); // Get the current time point

    // Simulate some work by sleeping for 2 seconds
    std::this_thread::sleep_for(std::chrono::seconds(2));

    auto end = std::chrono::high_resolution_clock::now(); // Get the current time point after the work is done
    std::chrono::duration<double> elapsed = end - start; // Calculate the elapsed time

    std::cout << "Elapsed time: " << elapsed.count() << " seconds" << std::endl; // Output: Elapsed time: 2 seconds
}

void Sample_Chrono_Duration()
{
    // Example of using std::chrono to work with durations
    std::chrono::duration<int, std::milli> duration(500); // Create a duration of 500 milliseconds
    std::cout << "Duration in milliseconds: " << duration.count() << " ms" << std::endl; // Output: Duration in milliseconds: 500 ms

    // Convert the duration to seconds
    std::chrono::duration<double> durationInSeconds = duration; // Implicitly convert to seconds
    std::cout << "Duration in seconds: " << durationInSeconds.count() << " s" << std::endl; // Output: Duration in seconds: 0.5 s
}

// std::regex is a library for working with regular expressions, which provides powerful tools for pattern matching and text manipulation.
void Sample_Regex()
{
    // Example of using std::regex to work with regular expressions
    std::string text = "The quick brown fox jumps over the lazy dog.";
    std::regex wordRegex("\\b\\w+\\b"); // Regular expression to match words

    std::sregex_iterator it(text.begin(), text.end(), wordRegex); // Create an iterator to find matches
    std::sregex_iterator end; // End iterator

    std::cout << "Words in the text: ";
    for (; it != end; ++it) {
        std::cout << it->str() << " "; // Output each matched word
    }
    std::cout << std::endl;
}
