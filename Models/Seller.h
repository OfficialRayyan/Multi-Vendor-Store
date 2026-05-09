#ifndef SELLER_H
#define SELLER_H

#include <string>
#include <vector>
#include "User.h"
#include "Product.h"

using namespace std;

class Seller : public User {
private:
    vector<Product> productlist;
    string sellerpass;

public:
    Seller(string n, int i, string pass);
    
    bool login();
    void setPassword(string p);
    void savePasswordToFile();
    void loadPasswordFromFile();
    void saveProductsToFile();
    void loadProductsFromFile();
    
    void addProduct();
    void viewProducts() const;
    void searchProduct() const;
    void sortProducts();
    
    vector<Product>& getProducts();
    void setProducts(const vector<Product>& products);
    
    void menu() override;
};

#endif