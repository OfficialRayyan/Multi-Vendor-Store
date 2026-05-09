#ifndef BUYER_H
#define BUYER_H

#include <string>
#include <vector>
#include "User.h"
#include "CartItem.h"
#include "Product.h"

using namespace std;

class Buyer : public User {
private:
    vector<CartItem> cart;

public:
    Buyer(string n, int i);
    
    bool login();
    void addToCart(Product& p);
    void viewCart() const;
    void removeFromCart(vector<Product>& products);
    void checkout(vector<Product>& products);
    
    void menu() override;
};

#endif