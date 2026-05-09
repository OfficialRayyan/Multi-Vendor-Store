#include "Product.h"

Product::Product(int id, string n, float p, int q)
    : productid(id), productname(n), productprice(p), productqty(q) {}

void Product::display() const {
    cout << "ID: " << productid << " | " << productname 
         << " | Rs." << productprice;
    if (productqty <= 0)
        cout << " | OUT OF STOCK" << endl;
    else
        cout << " | Qty: " << productqty << endl;
}