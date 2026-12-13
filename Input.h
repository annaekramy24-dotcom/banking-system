#pragma once
#include <iostream>
#include <limits>
#include <string>
using namespace std;

inline void skipRestOfLine() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Prints the prompt and reads a whole line. Returns false if the input ended.
inline bool readText(const string& prompt, string& text) {
    cout << prompt;
    return (bool)getline(cin, text);
}

// Prints the prompt and reads a number, asking again if it is not a number.
// Returns false if the input ended.
inline bool readDouble(const string& prompt, double& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) {
            skipRestOfLine();
            return true;
        }
        if (cin.eof())
            return false;
        cin.clear();
        skipRestOfLine();
        cout << "Invalid number" << endl;
    }
}
