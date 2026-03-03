#include <iostream>
using namespace std;
/*
Advantages of Enum Class Over Traditional Enums

No Implicit Conversion : Enum classes prevent accidental comparisons with unrelated types.

Scoped Names : Avoids conflicts when multiple enums have overlapping names.

Explicit Casting : To retrieve the integer value, you must use static_cast.

ref: https://stackoverflow.com/questions/18335861/why-is-enum-class-considered-safer-to-use-than-plain-enum
*/

enum Color { red, green, blue };                    // plain enum 
enum Card { red_card, green_card, yellow_card };    // another plain enum 
enum class Animal { dog, deer, cat, bird, human };  // enum class
enum class Mammal { kangaroo, deer, human };        // another enum class

//since c++11, enum and enum class can specify the underlying type, default is int
enum class Color2 : uint8_t { red, green, blue };           // another enum class with same names as plain enum                      

int main() {

    //-----------------------------------------------
    // examples of bad use of plain enum (not safe)
    Color eColor = Color::red;
    eColor = green;


    Color color = Color::red;
    Card card = Card::green_card;

    int num = color;    // no error (bad)

    if (color == Card::red_card) // no error (not safe, bad)
        cout << "bad" << endl;

    if (card == Color::green)   // no error (not safe, bad)
        cout << "bad" << endl;
    //-----------------------------------------------

    //-----------------------------------------------
    // examples of good use of enum classes (safe)
    Animal eAnimal = Animal::deer;
	eAnimal = bird; //compile error (good), must use Animal::bird only can access

    Animal a = Animal::deer;
    Mammal m = Mammal::deer;

    int num2 = a;   // error (good)
    if (m == a)         // error (good)
        cout << "bad" << endl;

    if (a == Mammal::deer) // error (good)
        cout << "bad" << endl;
    //-----------------------------------------------

}
