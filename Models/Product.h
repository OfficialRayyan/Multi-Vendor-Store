#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

using namespace std;

class Product {
public:
    int productid;
    string productname;
    float productprice;
    int productqty;

    Product(int id = 0, string n = "", float p = 0, int q = 0);
    
    void display() const;
};

#endif