#include "ShoppingCart.h"
#include <iostream>
#include <iomanip>

void ShoppingCart::addItem(const Product& product, int quantity) {
    // Check if product already exists in cart
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].product.id == product.id) {
            items[i].quantity += quantity;
            std::cout << "\033[32m  ✓ Updated quantity of \"" << product.name
                      << "\" to " << items[i].quantity << ".\033[0m" << std::endl;
            return;
        }
    }
    items.push_back(CartItem(product, quantity));
    std::cout << "\033[32m  ✓ Added \"" << product.name
              << "\" (x" << quantity << ") to your cart.\033[0m" << std::endl;
}

bool ShoppingCart::updateItemQuantity(int productId, int newQuantity) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].product.id == productId) {
            if (newQuantity <= 0) {
                std::cout << "\033[33m  Removed \"" << items[i].product.name
                          << "\" from cart.\033[0m" << std::endl;
                items.erase(items.begin() + i);
            } else {
                items[i].quantity = newQuantity;
                std::cout << "\033[32m  ✓ Updated quantity to "
                          << newQuantity << ".\033[0m" << std::endl;
            }
            return true;
        }
    }
    std::cout << "\033[31m  ✗ Product not found in cart.\033[0m" << std::endl;
    return false;
}

bool ShoppingCart::removeItem(int productId) {
    for (size_t i = 0; i < items.size(); i++) {
        if (items[i].product.id == productId) {
            std::cout << "\033[33m  Removed \"" << items[i].product.name
                      << "\" from cart.\033[0m" << std::endl;
            items.erase(items.begin() + i);
            return true;
        }
    }
    std::cout << "\033[31m  ✗ Product not found in cart.\033[0m" << std::endl;
    return false;
}

void ShoppingCart::clear() {
    items.clear();
}

void ShoppingCart::display() const {
    if (items.empty()) {
        std::cout << "\033[33m  Your cart is empty.\033[0m" << std::endl;
        return;
    }

    std::cout << std::endl;
    std::cout << "  \033[1;4mYour Shopping Cart\033[0m" << std::endl;
    std::cout << "  " << std::string(60, '-') << std::endl;
    std::cout << "  " << std::left << std::setw(6) << "ID"
              << std::setw(25) << "Product"
              << std::setw(8) << "Qty"
              << std::setw(10) << "Price"
              << std::setw(12) << "Subtotal" << std::endl;
    std::cout << "  " << std::string(60, '-') << std::endl;

    for (size_t i = 0; i < items.size(); i++) {
        std::cout << "  \033[36m" << std::left << std::setw(6) << items[i].product.id << "\033[0m"
                  << std::setw(25) << items[i].product.name
                  << std::setw(8) << items[i].quantity
                  << "$" << std::right << std::setw(8) << std::fixed << std::setprecision(2) << items[i].product.price
                  << "  $" << std::setw(9) << items[i].getSubtotal()
                  << std::left << std::endl;
    }

    std::cout << "  " << std::string(60, '-') << std::endl;
    std::cout << "  " << std::right << std::setw(48) << "Subtotal: "
              << "\033[1m$" << std::setw(9) << std::fixed << std::setprecision(2) << getSubtotal() << "\033[0m" << std::endl;
    std::cout << "  " << std::setw(48) << "Tax (10%): "
              << "\033[1m$" << std::setw(9) << getTax() << "\033[0m" << std::endl;
    std::cout << "  " << std::setw(48) << "Total: "
              << "\033[1;32m$" << std::setw(9) << getTotal() << "\033[0m" << std::endl;
    std::cout << std::endl;
}

double ShoppingCart::getSubtotal() const {
    double total = 0.0;
    for (size_t i = 0; i < items.size(); i++) {
        total += items[i].getSubtotal();
    }
    return total;
}

double ShoppingCart::getTax() const {
    return getSubtotal() * 0.10;
}

double ShoppingCart::getTotal() const {
    return getSubtotal() + getTax();
}

bool ShoppingCart::isEmpty() const {
    return items.empty();
}

const std::vector<CartItem>& ShoppingCart::getItems() const {
    return items;
}
