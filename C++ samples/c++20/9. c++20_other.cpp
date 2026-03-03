#include <iostream>
#include <format> // for std::format
#include <span> // for std::span
#include <chrono>

// std::format is a new formatting library that provides a more modern and flexible way to format strings, which can improve code readability and reduce the likelihood of formatting errors.
void Sample_Format()
{
    // Example of using std::format to format a string with variables
    int value = 42;
    std::string formattedString = std::format("The value is: {}", value); // Use std::format to create a formatted string
    std::cout << formattedString << std::endl; // Output: The value is: 42
}

// std::span is a non-owning view of a contiguous sequence of elements, which can be used to efficiently pass and manipulate arrays and other contiguous data structures without the overhead of copying or allocating memory for new objects.
void Sample_Span()
{
    // Example of using std::span to create a non-owning view of an array
    int arr[] = {1, 2, 3, 4, 5}; // Create a C-style array
    std::span<int> arrSpan(arr); // Create a span that views the array

    std::cout << "Elements in the span: ";
    for (int n : arrSpan) {
        std::cout << n << " "; // Output: Elements in the span: 1 2 3 4 5
    }
    std::cout << std::endl;

    // Modifying the original array will affect the span since it is a non-owning view
    arr[0] = 10; // Modify the original array

    std::cout << "Modified elements in the span: ";
    for (int n : arrSpan) {
        std::cout << n << " "; // Output: Modified elements in the span: 10 2 3 4 5
    }
    std::cout << std::endl;
}

// chrono library in c++20 expanded with new features such as calendar and timezone support, which can help improve the handling of date and time in C++ applications.
void Sample_Chrono()
{
    //chrono calendar support allows you to work with calendar dates and times, which can help improve the handling of date and time in C++ applications.
    std::chrono::year_month_day date{std::chrono::year{2024}, std::chrono::month{6}, std::chrono::day{30}}; // Create a calendar date using year_month_day
    std::cout << "Calendar date: " << date << std::endl; // Output: Calendar date: 2024-06-30

    //chrono timezone support allows you to work with time zones and perform time zone conversions, which can help improve the handling of date and time in C++ applications.
    std::chrono::zoned_time<std::chrono::seconds> zonedTime{std::chrono::current_zone(), std::chrono::system_clock::now()}; // Create a zoned_time that represents the current time in the current time zone
    std::cout << "Current time in current time zone: " << zonedTime << std::endl; // Output: Current time in current time zone: 2024-06-30 12:34:56 (example output, actual output will vary based on current time and time zone)
}
