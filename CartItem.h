#ifndef CARTITEM_H
#define CARTITEM_H

#include "Product.h"

struct CartItem {
    Product product;
    int quantity;

    CartItem() : quantity(0) {}
    CartItem(const Product& product, int quantity)
        : product(product), quantity(quantity) {}

    double getSubtotal() const {
        return product.price * quantity;
    }
};

#endif // CARTITEM_H
