// modules provide a new way to organize and manage code, which can help improve compile times and reduce the need for header files.
export module MyModule; // Define a module named MyModule
#include <iostream>

export void Sample_Module()
{
    std::cout << "This is a sample module function." << std::endl;
}

// import the function
import MyModule;
int main() {
    Sample_Module(); // Call the function defined in the module
    return 0;
}

//differences of module and header file:
// 1. Modules provide better encapsulation and can help reduce name clashes, while header files can lead to issues with multiple definitions and name collisions.
// 2. Modules can improve compile times by allowing the compiler to skip parsing and processing of header files, while header files can lead to longer compile times due to the need to parse and process them for each translation unit.
// 3. Modules can provide better support for separate compilation and can help improve code organization, while header files can lead to issues with circular dependencies and can make it harder to manage code across multiple files.
