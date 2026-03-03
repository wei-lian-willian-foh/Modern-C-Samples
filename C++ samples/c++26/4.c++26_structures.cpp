
//in-place container
#include <inplace_vector>
#include <iostream>

void InplaceExample() {
    // A vector that lives entirely on the stack. Max capacity = 5.
    // No heap allocation occurs here!
    std::inplace_vector<int, 5> scores;

    scores.push_back(10);
    scores.push_back(20);

    std::cout << "Stack-based vector size: " << scores.size() << "\n";
    
    // Attempting to exceed capacity is handled safely
    if (scores.size() < scores.capacity()) {
        scores.push_back(30);
    }
}

//hive container
// A new container type designed for high-performance scenarios 
// where you need stable pointers and efficient insertions/deletions.
#include <hive>
#include <iostream>

struct Bullet {
    float x, y;
    int damage;
};

void HiveExample() {
    std::hive<Bullet> activeBullets;

    // 1. Efficiently add elements
    auto it1 = activeBullets.insert({10.0, 5.0, 100});
    auto it2 = activeBullets.insert({20.0, 15.0, 50});

    // 2. Stable pointers
    Bullet* bulletPtr = &(*it1);

    // 3. Remove an element (Fast!)
    // Unlike vector, this doesn't shift other elements.
    activeBullets.erase(it2);

    // 4. bulletPtr is STILL VALID and pointing to the same data.
    std::cout << "Bullet 1 damage: " << bulletPtr->damage << "\n";
}




//pack indexing
#include <iostream>
#include <string>
#include <type_traits>

template <size_t Index, typename... T>
void PrintNthElement(T... args) {
    // 1. Indexing a TYPE pack
    // We can extract the specific type at 'Index' directly
    using SelectedType = T...[Index];

    // 2. Indexing a VALUE pack
    // We access the specific argument at 'Index'
    auto value = args...[Index];

    std::cout << "Type at index " << Index << " is " << typeid(SelectedType).name() << "\n";
    std::cout << "Value at index " << Index << " is " << value << "\n";
}

int main() {
    // Index 0: int, Index 1: double, Index 2: string
    PrintNthElement<1>(100, 42.5, std::string("C++26")); 
    
    // Output:
    // Type at index 1 is double
    // Value at index 1 is 42.5
}

// place holder variable
void Sample_PlaceholderVariable()
{
    // The placeholder variable (underscore) is a special variable that can be used in certain contexts to indicate that a value is intentionally ignored or not needed.
    // It is often used in structured bindings, lambda expressions, and other situations where you want to ignore a specific value.

    // Example of using the placeholder variable in structured bindings
    std::pair<int, std::string> myPair = {42, "Hello"};
    auto [number, _] = myPair; // The second element of the pair is ignored using the placeholder variable

    std::cout << "The number is: " << number << std::endl; // Output: The number is: 42
}