#include <iostream>

// Example of using the three-way comparison operator (spaceship operator) to define a single operator for all comparison operations
struct MyStruct {
    int value;
    auto operator<=>(const MyStruct&) const = default; // Use the default implementation of the spaceship operator

    //manual implementation
    auto operator<=>(const MyStruct& other) const
    {
        return this->value <=> other.value;
    }
};

void Sample_SpaceshipOperator()
{
    MyStruct a{ 10 };
    MyStruct b{ 20 };

    if (a < b) {
        std::cout << "a is less than b" << std::endl; // Output: a is less than b
    }
    else if (a > b) {
        std::cout << "a is greater than b" << std::endl;
    }
    else {
        std::cout << "a is equal to b" << std::endl;
    }
}

//designated initializers allow you to specify the names of the members being initialized in an initializer list, which can improve code readability and reduce errors when initializing complex data structures.
struct Point {
    int x;
    int y;
};

void Sample_DesignatedInitializers()
{
    // Example of using designated initializers to initialize a Point struct
    Point p = { .x = 10, .y = 20 }; // Use designated initializers to specify the member names being initialized
    std::cout << "Point coordinates: (" << p.x << ", " << p.y << ")" << std::endl; // Output: Point coordinates: (10, 20)
}
