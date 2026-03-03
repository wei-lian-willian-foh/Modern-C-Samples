// static reflection
// enabling compile-time introspection and manipulation of program elements
#include <iostream>
#include <reflection> // New C++26 Header
#include <string_view>

struct UserProfile {
    int id;
    std::string_view username;
    bool isActive;
};

// A generic function that can print ANY struct
template <typename T>
void PrintFields(const T& obj) {
    // 1. Reflect on the type T to get its metadata
    constexpr auto type_info = ^^T;

    // 2. Get the data members of the type
    // data_members_of returns a collection of reflection objects
    constexpr auto members = std::meta::data_members_of(type_info);

    std::cout << "Reflecting on: " << std::meta::name_of(type_info) << "\n";

    // 3. Use a template for-loop (C++20/23/26) to iterate over members
    template for (constexpr auto member : members) {
        // Get the name of the field as a string
        std::cout << " - " << std::meta::name_of(member) << ": ";

        // 4. Use 'splice' syntax [: :] to access the actual value on the object
        // This converts the metadata back into a real member access (obj.id, etc.)
        std::cout << obj.[:member:] << "\n";
    }
}

template<typename T>
void CheckType() {
    // In C++26, we can compare reflections like regular values
    if constexpr (^^T == ^^int) {
        std::cout << "This is a standard integer." << std::endl;
    } else if constexpr (^^T == ^^float) {
        std::cout << "This is a floating point." << std::endl;
    }
}

int main() {
    UserProfile dev = { 101, "Gemini_Dev", true };
    PrintFields(dev);
    return 0;
}



// C++26 Contracts provide a standardized way to define Pre-conditions, Post-conditions, and Assertions.
#include <iostream>

class BankAccount {
    double balance = 0.0;

public:
    BankAccount(double initial) : balance(initial) {}

    // CONTRACTS DEMO
    double withdraw(double amount)
        // Pre-condition: You can't withdraw negative money or more than you have
        [[pre: amount > 0]]
        [[pre: amount <= balance]]
        
        // Post-condition: The result must leave a non-negative balance
        // 'r' represents the return value of the function
        [[post r: balance >= 0]] 
    {
        balance -= amount;
        
        // Assert: Internal logic check
        [[assert: balance >= 0]];

        return balance;
    }

    double get_balance() const { return balance; }
};

int main() {
    BankAccount myAcc(100.0);

    // This works fine
    myAcc.withdraw(50.0);
    std::cout << "Balance: " << myAcc.get_balance() << "\n";

    // In VS 2026, if the compiler sees this, it can warn you at compile-time!
    // At runtime, if this violates a contract, it calls std::contract_violation_handler.
    // myAcc.withdraw(200.0); 

    return 0;
}




// detailed deletions
#include <iostream>
#include <memory>
#include <string_view>

class DataProcessor {
public:
    // The Modern API
    void process(std::string_view data) {
        std::cout << "Processing: " << data << "\n";
    }

    // DETAILED DELETION:
    // Instead of just '= delete;', we provide a reason.
    void process(const char* data) = delete(
        "Passing raw C-strings is deprecated for safety. "
        "Please wrap your string in a std::string_view or std::string."
    );

    // Preventing narrowing conversions with a reason
    void set_threshold(double val) { /* ... */ }
    
    void set_threshold(int val) = delete(
        "Integer thresholding leads to precision loss. "
        "Pass a double (e.g., 5.0 instead of 5) to acknowledge the scale."
    );
};

int main() {
    DataProcessor engine;

    // This works fine (Modern API)
    engine.process("Valid Data"sv); 

    // This would trigger a COMPILER ERROR in VS 2026.
    // The error message will explicitly include the string provided above.
    // engine.process("Legacy String"); 

    return 0;
}