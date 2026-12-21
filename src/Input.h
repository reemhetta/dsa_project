//
// Created by salma on 12/21/2026.
//

#ifndef DSA_PROJECT_INPUT_H
#define DSA_PROJECT_INPUT_H


#include <iostream>
#include <limits>
using namespace std;

// Reads an int. Returns false if the user typed something that isn't a number.
// Also throws away the rest of the line, so "12abc" leaves nothing behind in the buffer.

// inline lets function definition live in the header
inline bool readInt(int& value)
{
    cin >> value;
    bool ok = !cin.fail();
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return ok;
}

// Same thing for decimals (prices)
inline bool readDouble(double& value)
{
    cin >> value;
    bool ok = !cin.fail();
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return ok;
}

#endif //DSA_PROJECT_INPUT_H
