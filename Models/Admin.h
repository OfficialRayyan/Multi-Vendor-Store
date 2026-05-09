#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include "User.h"
#include "Seller.h"
#include "Buyer.h"

using namespace std;

class Admin : public User {
private:
    string adminpass;

public:
    Admin(string n, int i, string p);
    
    bool login();
    void changePassword(Seller& s);
    void viewOrders() const;
    void clearOrders();
    void savePasswordToFile();
    void loadPasswordFromFile();
    
    void menu() override;
    void menu(Buyer& b, Seller& s);
};

#endif