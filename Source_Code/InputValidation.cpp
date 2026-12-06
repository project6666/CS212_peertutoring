#include "InputValidation.h"
#include <iostream>
#include <cstdlib>
using namespace std;

void stopIfNoInput() {
    if (cin.eof()) {
        cout << "\nNo more input. Goodbye.\n";
        exit(0);
    }
}

bool isBlank(string text) {
    for (int i = 0; i < (int)text.length(); i++) {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r')
            return false;
    }
    return true;
}

// ---------- readNumber ----------
int readNumber(string prompt) {
    int value;
    cout << prompt;
    while (!(cin >> value) || cin.peek() != '\n') {
        stopIfNoInput();
        cout << "Enter a whole number: ";
        cin.clear();
        cin.ignore(1000, '\n');
    }
    cin.ignore(1000, '\n');
    return value;
}

// ---------- readId ----------
int readId(string prompt) {
    int id = readNumber(prompt);
    while (id <= 0) {
        cout << "ID must be greater than 0\n";
        id = readNumber(prompt);
    }
    return id;
}

// ---------- readLine ----------
string readLine(string prompt) {
    string text;
    cout << prompt;
    getline(cin, text);
    stopIfNoInput();
    while (isBlank(text)) {
        cout << "This field cannot be empty\n";
        cout << prompt;
        getline(cin, text);
        stopIfNoInput();
    }
    return text;
}
