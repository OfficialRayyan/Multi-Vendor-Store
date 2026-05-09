#include "User.h"

User::User(string n, int i) : username(n), userid(i) {}

User::~User() {}

string User::getUsername() const {
    return username;
}

int User::getUserID() const {
    return userid;
}