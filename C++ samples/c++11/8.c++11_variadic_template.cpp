#include <string>
// Variadic templates allow you to define functions or classes that can take a variable number of template parameters, 
// which can be useful for creating flexible and reusable code.

// Example of a variadic template function that prints all the arguments
template <typename... Args>
void print(Args... args) {
    (std::cout << ... << args) << std::endl; // Fold expression to print all arguments
}

// Example of a variadic template class that holds a tuple of values
template <typename... Types>
class Tuple {
private:
    std::tuple<Types...> values; // Tuple to hold the values
};

void Sample_VariadicTemplates()
{
    print(1, 2.5, "Hello", 'A'); // This will print: 1 2.5 Hello A

    // Variadic templates can also be used to create more complex data structures, such as a tuple that can hold a variable number of values of different types.
    Tuple<int, double, std::string> myTuple; // This tuple can hold an int, a double, and a string

    myTuple = Tuple<int, double, std::string>{}; // Create an instance of the tuple


}