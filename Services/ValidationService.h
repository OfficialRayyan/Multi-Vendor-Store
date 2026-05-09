#ifndef VALIDATIONSERVICE_H
#define VALIDATIONSERVICE_H

#include <string>

using namespace std;

class ValidationService {
public:
    static bool isNumeric(const string& str);
    static int getValidInt(const string& prompt);
    static float getValidFloat(const string& prompt);
};

#endif