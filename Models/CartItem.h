#ifndef CARTITEM_H
#define CARTITEM_H

#include "Product.h"

class CartItem {
public:
    Product prod;
    int qty;
    
    CartItem() : qty(0) {}
    CartItem(Product p, int q) : prod(p), qty(q) {}
};

#endif