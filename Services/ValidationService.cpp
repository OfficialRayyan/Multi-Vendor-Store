#include "ValidationService.h"
#include <iostream>
#include <cctype>
#include <limits>

using namespace std;

bool ValidationService::isNumeric(const string& str) {
    for (size_t i = 0; i < str.length(); i++)
        if (!isdigit(str[i])) return false;
    return true;
}

int ValidationService::getValidInt(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        cin >> input;
        if (isNumeric(input)) {
            int result = 0;
            for (size_t i = 0; i < input.length(); i++)
                result = result * 10 + (input[i] - '0');
            return result;
        }
        cout << "[ERROR] Invalid input! Please enter a number.\n";
    }
}

float ValidationService::getValidFloat(const string& prompt) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore();
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "[ERROR] Invalid input! Please enter a number.\n";
    }
}