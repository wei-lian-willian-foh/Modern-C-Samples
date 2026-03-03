#include <iostream>
#include <string_view>

struct Animal {
    virtual constexpr std::string_view speak() const = 0;
};

struct Dog : Animal {
    constexpr std::string_view speak() const override { return "Woof!"; }
};

// This function uses a void* to simulate low-level type erasure
constexpr std::string_view erasure_demo(const void* ptr) {
    // C++26: Casting from void* back to Dog* is now allowed in constexpr!
    auto dog = static_cast<const Dog*>(ptr);
    return dog->speak();
}

int main() {
    constexpr Dog myDog;
    // We can now evaluate this at compile-time
    constexpr auto sound = erasure_demo(&myDog);
    
    std::cout << sound << "\n"; // Output: Woof!
}



#include <new> // Required for placement new

struct Point {
    int x, y;
};

constexpr int construct_test() {
    alignas(Point) char buffer[sizeof(Point)];
    
    // C++26: Manual placement new in a constexpr context
    Point* p = new (buffer) Point{10, 20};
    
    int result = p->x + p->y;
    
    // Note: Manual destruction is still required
    p->~Point();
    return result;
}

static_assert(construct_test() == 30);