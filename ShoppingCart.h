#ifndef SHOPPINGCART_H
#define SHOPPINGCART_H

#include <vector>
#include "CartItem.h"

class ShoppingCart {
private:
    std::vector<CartItem> items;

public:
    // Add a product to the cart (or increase qty if already present)
    void addItem(const Product& product, int quantity);

    // Update the quantity of an item in the cart
    bool updateItemQuantity(int productId, int newQuantity);

    // Remove an item from the cart
    bool removeItem(int productId);

    // Clear the entire cart
    void clear();

    // Display all cart items
    void display() const;

    // Get subtotal before tax
    double getSubtotal() const;

    // Get tax amount (10%)
    double getTax() const;

    // Get total including tax
    double getTotal() const;

    // Check if cart is empty
    bool isEmpty() const;

    // Get all items (for checkout processing)
    const std::vector<CartItem>& getItems() const;
};

#endif // SHOPPINGCART_H
