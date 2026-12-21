#include "input.h"

#include <iostream>
#include <limits>
#include <cstdlib>

using namespace std;

// Сбрасывает поток после некорректного ввода
static void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const string& prompt) {
    int value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            return value;
        }

        if (cin.eof()) {
            cout << "\nEnd of input. Exiting." << endl;
            exit(0);
        }

        cout << "Invalid input! Please enter an integer." << endl;
        clearInput();
    }
}

double readDouble(const string& prompt) {
    double value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            return value;
        }

        if (cin.eof()) {
            cout << "\nEnd of input. Exiting." << endl;
            exit(0);
        }

        cout << "Invalid input! Please enter a number." << endl;
        clearInput();
    }
}

bool readBool(const string& prompt) {
    while (true) {
        int value = readInt(prompt);

        if (value == 0) {
            return false;
        }
        if (value == 1) {
            return true;
        }

        cout << "Invalid input! Please enter 0 or 1." << endl;
    }
}

string readWord(const string& prompt) {
    string value;

    while (true) {
        cout << prompt;

        if (cin >> value) {
            return value;
        }

        if (cin.eof()) {
            cout << "\nEnd of input. Exiting." << endl;
            exit(0);
        }

        cout << "Invalid input!" << endl;
        clearInput();
    }
}
