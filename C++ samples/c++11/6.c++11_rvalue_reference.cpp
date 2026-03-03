// R-value references and move semantics are important features in C++ that allow for efficient resource management and improved performance.
// R-value references enable us to bind to temporary objects (r-values) and implement move semantics, which can avoid unnecessary copying of resources and improve performance.
#include <utility> // for std::move

void Sample_RValueReferences()
{
    // Example of using r-value references in a constructor
    int x = 5;
    int y = 10;

    //wrong example (lvalue reference to a temporary object)
    int& lvalueRef = y - x; // This would be incorrect because y - x is a temporary object

    int& lvalueRef = x; // lvalueRef is an l-value reference to x
    int&& rvalueRef = y - x; // rvalueRef is an r-value reference to the temporary result of y - x

    //this syntax avoid unnecessary copying of the temporary object, and allows us to use move semantics if needed.
}

class SampleObject
{
private:
    /* data */
    int value;
public:
    SampleObject(int value) : value(value) {};
    ~SampleObject() {};

    // Move constructor (this function will move the resources from the other object to this object)
    SampleObject(SampleObject&& other) noexcept : value(std::move(other.value)) {}

    // Copy constructor (this function will perform deep copy of the object)
    SampleObject(const SampleObject& other) : value(other.value) {}
};

// Use SampleObject in a function to demonstrate move semantics and copy semantics
void Sample_RValueReferences_Constructor()
{
    SampleObject obj1(10); // Create an object with value 10
    SampleObject obj2 = obj1; // Copy constructor is called (deep copy)
    SampleObject obj3 = std::move(obj1); // Move constructor is called (move semantics)

    // At this point, obj1's resources have been moved to obj3, and obj1 is in a valid but unspecified state.
}