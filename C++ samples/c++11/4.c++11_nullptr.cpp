// C++ 11 introduced the nullptr keyword to represent a null pointer constant to replace the old NULL macro. 
// nullptr is a type-safe pointer literal that can be used to indicate that a pointer does not point to any object or function. 
// It is of type std::nullptr_t and can be implicitly converted to any pointer type.

// Why use nullptr instead of NULL?
// Type safety: nullptr is a distinct type (std::nullptr_t) that can only be assigned to pointer types, while NULL is typically defined as 0 or ((void*)0), which can lead to ambiguity and type-related issues.
// Improved readability: nullptr clearly indicates that a pointer is being assigned a null value, while NULL can be confused with integer literals, especially in contexts where both pointers and integers are used.

#include <iostream>

void Sample_Nullptr()
{
    // Example of using nullptr to represent a null pointer
    int* ptr = nullptr; // ptr is a null pointer

    if (ptr == nullptr) {
        std::cout << "ptr is a null pointer." << std::endl;
    }
    else {
        std::cout << "ptr is not a null pointer." << std::endl;
    }

    // Example of using NULL in terms of integer literal
    int number = NULL;
    number = nullptr;
}