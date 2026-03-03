#include <iostream>
#include <string>
#include <locale>
#include <codecvt>
#include <charconv>

// std::string_view is a non-owning view of a string
// which can be used to efficiently pass and manipulate strings without the overhead of copying or allocating memory for new string objects.
void Sample_StringView()
{
    // Example of using std::string_view to create a non-owning view of a string
    std::string str = "Hello, World!"; // Create a string object
    std::string_view strView(str); // Create a string_view that views the string object

    std::cout << "String view: " << strView << std::endl; // Output: String view: Hello, World!

    // Modifying the original string will affect the string_view since it is a non-owning view
    str[0] = 'h'; // Modify the original string

    std::cout << "Modified string view: " << strView << std::endl; // Output: Modified string view: hello, World!
}


// elementary string conversions provide a way to convert between different character encodings, such as UTF-8, UTF-16, and UTF-32, which can be useful for handling internationalization and working with different types of text data.
void Sample_StringConversions()
{
    // Example of using std::wstring_convert to convert between UTF-8 and UTF-16 strings
    std::string utf8String = u8"Hello, World!"; // Create a UTF-8 encoded string
    std::wstring_convert<std::codecvt_utf8_utf16<char>> converter; // Create a converter for UTF-8 to UTF-16

    std::wstring utf16String = converter.from_bytes(utf8String); // Convert the UTF-8 string to UTF-16
    std::cout << "UTF-16 string: " << reinterpret_cast<const char*>(utf16String.c_str()) << std::endl; // Output: UTF-16 string: Hello, World!

    std::string convertedBackUtf8String = converter.to_bytes(utf16String); // Convert the UTF-16 string back to UTF-8
    std::cout << "Converted back to UTF-8 string: " << reinterpret_cast<const char*>(convertedBackUtf8String.c_str()) << std::endl; // Output: Converted back to UTF-8 string: Hello, World!
}

// conversions between numbers and strings using to_chars and from_chars
void Sample_NumberStringConversions()
{
    // Example of using std::to_chars to convert a number to a string
    char buffer[20]; // Create a buffer to hold the string representation of the number
    int number = 42; // Define a number to convert

    auto result = std::to_chars(buffer, buffer + sizeof(buffer), number); // Convert the number to a string and store it in the buffer

    if (result.ec == std::errc()) {
        std::cout << "Number as string: " << buffer << std::endl; // Output: Number as string: 42
    }
    else {
        std::cout << "Failed to convert number to string." << std::endl;
    }

    // Example of using std::from_chars to convert a string to a number
    const char* str = "12345"; // Define a string to convert
    int convertedNumber; // Variable to hold the converted number

    auto fromResult = std::from_chars(str, str + std::strlen(str), convertedNumber); // Convert the string to a number

    if (fromResult.ec == std::errc()) {
        std::cout << "String converted to number: " << convertedNumber << std::endl; // Output: String converted to number: 12345
    }
    else {
        std::cout << "Failed to convert string to number." << std::endl;
    }
}