#ifndef ECOMMERCESYSTEM_H
#define ECOMMERCESYSTEM_H

#include <vector>
#include <string>
#include "Product.h"
#include "ShoppingCart.h"
#include "Order.h"

class ECommerceSystem {
private:
    std::vector<Product> products;
    std::vector<Order> orders;
    ShoppingCart cart;
    int nextOrderId;

    // File paths
    static const std::string PRODUCTS_FILE;
    static const std::string ORDERS_FILE;

    // Load/save data
    void loadProducts();
    void saveProducts();
    void loadOrders();
    void saveOrders();

    // Initialize default products if file doesn't exist
    void initializeDefaultProducts();

    // Generate current date/time string
    std::string getCurrentDateTime() const;

    // Find product by ID (returns pointer, or NULL)
    Product* findProductById(int id);

    // UI helpers
    void printHeader(const std::string& title) const;
    void printSeparator() const;
    void pressEnterToContinue() const;
    int getIntInput(const std::string& prompt) const;
    std::string getStringInput(const std::string& prompt) const;

public:
    ECommerceSystem();

    // Main application loop
    void run();

    // ---- Customer Menu ----
    void customerMenu();
    void browseProducts();
    void searchProducts();
    void viewCart();
    void addToCart();
    void updateCart();
    void removeFromCart();
    void checkout();

    // ---- Admin Menu ----
    void adminMenu();
    void adminLogin();
    void addProduct();
    void updateProduct();
    void deleteProduct();
    void viewOrders();
};

#endif // ECOMMERCESYSTEM_H
