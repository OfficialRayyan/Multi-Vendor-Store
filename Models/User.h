#ifndef USER_H
#define USER_H

#include <string>

using namespace std;

class User {
protected:
    string username;
    int userid;

public:
    User(string n = "", int i = 0);
    virtual ~User();
    
    // Getters
    string getUsername() const;
    int getUserID() const;
    
    // Pure virtual function
    virtual void menu() = 0;
};

#endif