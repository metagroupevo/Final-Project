#include "input.h"
#include <iostream>
#include <sstream>
#include <cctype>

using namespace std;

string toLower(string value) {
    for (char& letter : value) {
        unsigned char character = letter;
        letter = static_cast<char>(tolower(character));
    }
    return value;
}

string readRequired() {
    while (true) {
        string value;
        getline(cin, value);

        for (unsigned char character : value) {
            if (!isspace(character)) {
                return value;
            }
        }
        cout << "Input cannot be empty. Try again: ";
    }
}

int readInt(int minimum, int maximum) {
    while (true) {
        string line = readRequired();
        // Read one number from the line and reject any extra text.
        istringstream input(line);
        int value;
        char extra;

        if ((input >> value) && !(input >> extra)) {
            if (value >= minimum && value <= maximum) {
                return value;
            }
        }
        cout << "Enter a whole number from " << minimum << " to " << maximum << ". Try again: ";
    }
}

double readDouble(double minimum, double maximum) {
    while (true) {
        string line = readRequired();
        istringstream input(line);
        double value;
        char extra;

        if ((input >> value) && !(input >> extra)) {
            if (value >= minimum && value <= maximum) {
                return value;
            }
        }
        cout << "Enter a number from " << minimum << " to " << maximum << ". Try again: ";
    }
}

string readChoice(const string choices[], int size) {
    while (true) {
        string value = readRequired();
        string lowerValue = toLower(value);
        for (int i = 0; i < size; i++) {
            if (lowerValue == toLower(choices[i])) {
                return choices[i];
            }
        }

        cout << "Valid values: ";
        for (int i = 0; i < size; i++) {
            if (i > 0) {
                cout << ", ";
            }
            cout << choices[i];
        }
        cout << ". Try again: ";
    }
}
