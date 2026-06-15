#include "ECommerceSystem.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <ctime>
#include <limits>

const std::string ECommerceSystem::PRODUCTS_FILE = "products.txt";
const std::string ECommerceSystem::ORDERS_FILE   = "orders.txt";

// ─────────────────────────────────────────────
// Constructor
// ─────────────────────────────────────────────
ECommerceSystem::ECommerceSystem() : nextOrderId(1) {
    loadProducts();
    loadOrders();
    if (!orders.empty()) {
        nextOrderId = orders.back().orderId + 1;
    }
}

// ─────────────────────────────────────────────
// Data persistence
// ─────────────────────────────────────────────
void ECommerceSystem::loadProducts() {
    std::ifstream inFile(PRODUCTS_FILE);
    if (!inFile.is_open()) {
        initializeDefaultProducts();
        saveProducts();
        return;
    }
    products.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (!line.empty()) {
            products.push_back(Product::deserialize(line));
        }
    }
    inFile.close();
}

void ECommerceSystem::saveProducts() {
    std::ofstream outFile(PRODUCTS_FILE);
    for (size_t i = 0; i < products.size(); i++) {
        outFile << products[i].serialize() << std::endl;
    }
    outFile.close();
}

void ECommerceSystem::loadOrders() {
    std::ifstream inFile(ORDERS_FILE);
    if (!inFile.is_open()) return;

    orders.clear();
    std::string line;
    while (std::getline(inFile, line)) {
        if (line == "ORDER_START") {
            orders.push_back(Order::deserialize(inFile));
        }
    }
    inFile.close();
}

void ECommerceSystem::saveOrders() {
    std::ofstream outFile(ORDERS_FILE);
    for (size_t i = 0; i < orders.size(); i++) {
        outFile << orders[i].serialize() << std::endl;
    }
    outFile.close();
}

void ECommerceSystem::initializeDefaultProducts() {
    products.clear();
    products.push_back(Product(1,  "Wireless Mouse",        "Ergonomic wireless mouse with USB receiver",     "Electronics",  29.99,  50));
    products.push_back(Product(2,  "Mechanical Keyboard",   "RGB backlit mechanical keyboard, blue switches",  "Electronics", 79.99,  30));
    products.push_back(Product(3,  "USB-C Hub",             "7-in-1 USB-C hub with HDMI and SD card reader",  "Electronics",  45.99,  40));
    products.push_back(Product(4,  "Laptop Stand",          "Adjustable aluminum laptop stand",                "Accessories",  34.99,  25));
    products.push_back(Product(5,  "Noise-Cancelling Headphones", "Over-ear ANC headphones, 30hr battery",    "Audio",       149.99,  20));
    products.push_back(Product(6,  "Webcam HD 1080p",       "Full HD webcam with built-in microphone",         "Electronics",  59.99,  35));
    products.push_back(Product(7,  "Desk Lamp LED",         "Adjustable LED desk lamp with USB charging port", "Home Office",  27.99,  60));
    products.push_back(Product(8,  "Monitor 27-inch",       "4K IPS monitor, 60Hz, HDMI/DP",                  "Electronics", 329.99,  15));
    products.push_back(Product(9,  "Wireless Charger",      "15W fast wireless charging pad",                  "Accessories",  19.99,  70));
    products.push_back(Product(10, "Portable SSD 1TB",      "USB 3.2 portable solid-state drive",             "Storage",      89.99,  45));
}

// ─────────────────────────────────────────────
// Utility helpers
// ─────────────────────────────────────────────
std::string ECommerceSystem::getCurrentDateTime() const {
    time_t now = time(0);
    struct tm* tstruct = localtime(&now);
    char buf[80];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", tstruct);
    return std::string(buf);
}

Product* ECommerceSystem::findProductById(int id) {
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].id == id) return &products[i];
    }
    return NULL;
}

void ECommerceSystem::printHeader(const std::string& title) const {
    std::cout << std::endl;
    std::cout << "  \033[1;35m╔══════════════════════════════════════════════════════╗\033[0m" << std::endl;
    int padding = (52 - (int)title.length()) / 2;
    if (padding < 0) padding = 0;
    std::cout << "  \033[1;35m║\033[0m" << std::string(padding, ' ')
              << "\033[1;37m" << title << "\033[0m"
              << std::string(52 - padding - (int)title.length(), ' ')
              << "\033[1;35m║\033[0m" << std::endl;
    std::cout << "  \033[1;35m╚══════════════════════════════════════════════════════╝\033[0m" << std::endl;
    std::cout << std::endl;
}

void ECommerceSystem::printSeparator() const {
    std::cout << "  \033[90m" << std::string(56, '-') << "\033[0m" << std::endl;
}

void ECommerceSystem::pressEnterToContinue() const {
    std::cout << std::endl << "  \033[90mPress Enter to continue...\033[0m";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int ECommerceSystem::getIntInput(const std::string& prompt) const {
    int value;
    std::cout << prompt;
    while (!(std::cin >> value)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "\033[31m  Invalid input. Please enter a number.\033[0m" << std::endl;
        std::cout << prompt;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

std::string ECommerceSystem::getStringInput(const std::string& prompt) const {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

// ─────────────────────────────────────────────
// Main application loop
// ─────────────────────────────────────────────
void ECommerceSystem::run() {
    while (true) {
        printHeader("PINNACLE E-COMMERCE SYSTEM");
        std::cout << "  \033[36m[1]\033[0m  Customer Mode" << std::endl;
        std::cout << "  \033[36m[2]\033[0m  Admin Mode" << std::endl;
        std::cout << "  \033[36m[0]\033[0m  Exit" << std::endl;
        std::cout << std::endl;

        int choice = getIntInput("  \033[1m> Enter your choice: \033[0m");

        switch (choice) {
            case 1: customerMenu(); break;
            case 2: adminLogin();   break;
            case 0:
                saveProducts();
                saveOrders();
                std::cout << std::endl;
                std::cout << "  \033[1;32m Thank you for using Pinnacle E-Commerce! Goodbye. \033[0m" << std::endl;
                std::cout << std::endl;
                return;
            default:
                std::cout << "\033[31m  Invalid choice. Please try again.\033[0m" << std::endl;
        }
    }
}

// ─────────────────────────────────────────────
// Customer Menu
// ─────────────────────────────────────────────
void ECommerceSystem::customerMenu() {
    while (true) {
        printHeader("CUSTOMER MENU");
        std::cout << "  \033[36m[1]\033[0m  Browse All Products" << std::endl;
        std::cout << "  \033[36m[2]\033[0m  Search Products by Category" << std::endl;
        std::cout << "  \033[36m[3]\033[0m  Add Product to Cart" << std::endl;
        std::cout << "  \033[36m[4]\033[0m  View Shopping Cart" << std::endl;
        std::cout << "  \033[36m[5]\033[0m  Update Cart Item Quantity" << std::endl;
        std::cout << "  \033[36m[6]\033[0m  Remove Item from Cart" << std::endl;
        std::cout << "  \033[36m[7]\033[0m  Checkout" << std::endl;
        std::cout << "  \033[36m[0]\033[0m  Back to Main Menu" << std::endl;
        std::cout << std::endl;

        int choice = getIntInput("  \033[1m> Enter your choice: \033[0m");

        switch (choice) {
            case 1: browseProducts();  break;
            case 2: searchProducts();  break;
            case 3: addToCart();       break;
            case 4: viewCart();        break;
            case 5: updateCart();      break;
            case 6: removeFromCart();  break;
            case 7: checkout();        break;
            case 0: return;
            default:
                std::cout << "\033[31m  Invalid choice.\033[0m" << std::endl;
        }
    }
}

void ECommerceSystem::browseProducts() {
    printHeader("ALL PRODUCTS");
    if (products.empty()) {
        std::cout << "\033[33m  No products available.\033[0m" << std::endl;
    } else {
        for (size_t i = 0; i < products.size(); i++) {
            products[i].display();
            printSeparator();
        }
    }
    pressEnterToContinue();
}

void ECommerceSystem::searchProducts() {
    printHeader("SEARCH BY CATEGORY");

    // Collect unique categories
    std::vector<std::string> categories;
    for (size_t i = 0; i < products.size(); i++) {
        bool found = false;
        for (size_t j = 0; j < categories.size(); j++) {
            if (categories[j] == products[i].category) { found = true; break; }
        }
        if (!found) categories.push_back(products[i].category);
    }

    std::cout << "  Available categories:" << std::endl;
    for (size_t i = 0; i < categories.size(); i++) {
        std::cout << "    \033[33m• " << categories[i] << "\033[0m" << std::endl;
    }
    std::cout << std::endl;

    std::string cat = getStringInput("  \033[1m> Enter category name: \033[0m");

    printSeparator();
    bool foundAny = false;
    for (size_t i = 0; i < products.size(); i++) {
        // Case-insensitive comparison
        std::string pCat = products[i].category;
        std::string sCat = cat;
        std::transform(pCat.begin(), pCat.end(), pCat.begin(), ::tolower);
        std::transform(sCat.begin(), sCat.end(), sCat.begin(), ::tolower);
        if (pCat == sCat) {
            products[i].display();
            printSeparator();
            foundAny = true;
        }
    }

    if (!foundAny) {
        std::cout << "\033[33m  No products found in category \"" << cat << "\".\033[0m" << std::endl;
    }
    pressEnterToContinue();
}

void ECommerceSystem::addToCart() {
    printHeader("ADD TO CART");
    int productId = getIntInput("  \033[1m> Enter Product ID: \033[0m");
    Product* p = findProductById(productId);
    if (p == NULL) {
        std::cout << "\033[31m  ✗ Product not found.\033[0m" << std::endl;
        pressEnterToContinue();
        return;
    }

    p->display();
    int qty = getIntInput("  \033[1m> Enter quantity: \033[0m");

    if (qty <= 0) {
        std::cout << "\033[31m  ✗ Quantity must be positive.\033[0m" << std::endl;
    } else if (qty > p->stockQty) {
        std::cout << "\033[31m  ✗ Insufficient stock. Available: " << p->stockQty << "\033[0m" << std::endl;
    } else {
        cart.addItem(*p, qty);
    }
    pressEnterToContinue();
}

void ECommerceSystem::viewCart() {
    printHeader("SHOPPING CART");
    cart.display();
    pressEnterToContinue();
}

void ECommerceSystem::updateCart() {
    printHeader("UPDATE CART ITEM");
    cart.display();
    if (cart.isEmpty()) {
        pressEnterToContinue();
        return;
    }
    int productId = getIntInput("  \033[1m> Enter Product ID to update: \033[0m");
    int newQty    = getIntInput("  \033[1m> Enter new quantity (0 to remove): \033[0m");

    // Validate against stock
    if (newQty > 0) {
        Product* p = findProductById(productId);
        if (p != NULL && newQty > p->stockQty) {
            std::cout << "\033[31m  ✗ Insufficient stock. Available: " << p->stockQty << "\033[0m" << std::endl;
            pressEnterToContinue();
            return;
        }
    }

    cart.updateItemQuantity(productId, newQty);
    pressEnterToContinue();
}

void ECommerceSystem::removeFromCart() {
    printHeader("REMOVE FROM CART");
    cart.display();
    if (cart.isEmpty()) {
        pressEnterToContinue();
        return;
    }
    int productId = getIntInput("  \033[1m> Enter Product ID to remove: \033[0m");
    cart.removeItem(productId);
    pressEnterToContinue();
}

void ECommerceSystem::checkout() {
    printHeader("CHECKOUT");

    if (cart.isEmpty()) {
        std::cout << "\033[33m  Your cart is empty. Add items before checking out.\033[0m" << std::endl;
        pressEnterToContinue();
        return;
    }

    cart.display();

    std::string customerName = getStringInput("  \033[1m> Enter your name: \033[0m");
    if (customerName.empty()) customerName = "Guest";

    // Validate stock availability for all items
    const std::vector<CartItem>& cartItems = cart.getItems();
    for (size_t i = 0; i < cartItems.size(); i++) {
        Product* p = findProductById(cartItems[i].product.id);
        if (p == NULL) {
            std::cout << "\033[31m  ✗ Product \"" << cartItems[i].product.name
                      << "\" is no longer available.\033[0m" << std::endl;
            pressEnterToContinue();
            return;
        }
        if (cartItems[i].quantity > p->stockQty) {
            std::cout << "\033[31m  ✗ Insufficient stock for \"" << p->name
                      << "\". Available: " << p->stockQty
                      << ", Requested: " << cartItems[i].quantity << "\033[0m" << std::endl;
            pressEnterToContinue();
            return;
        }
    }

    // Confirm
    std::cout << std::endl;
    std::cout << "  \033[1;33mTotal to pay: $" << std::fixed << std::setprecision(2)
              << cart.getTotal() << "\033[0m" << std::endl;
    std::string confirm = getStringInput("  \033[1m> Confirm order? (y/n): \033[0m");

    if (confirm != "y" && confirm != "Y") {
        std::cout << "\033[33m  Order cancelled.\033[0m" << std::endl;
        pressEnterToContinue();
        return;
    }

    // Deduct stock
    for (size_t i = 0; i < cartItems.size(); i++) {
        Product* p = findProductById(cartItems[i].product.id);
        if (p != NULL) {
            p->stockQty -= cartItems[i].quantity;
        }
    }

    // Create order
    Order order(nextOrderId++, customerName, getCurrentDateTime(),
                cartItems, cart.getSubtotal(), cart.getTax(), cart.getTotal());
    orders.push_back(order);

    // Persist
    saveProducts();
    saveOrders();

    // Show confirmation
    std::cout << std::endl;
    std::cout << "  \033[1;32m══════════════════════════════════════════════\033[0m" << std::endl;
    std::cout << "  \033[1;32m  ✓ ORDER PLACED SUCCESSFULLY!               \033[0m" << std::endl;
    std::cout << "  \033[1;32m══════════════════════════════════════════════\033[0m" << std::endl;
    order.display();

    // Clear cart
    cart.clear();

    pressEnterToContinue();
}

// ─────────────────────────────────────────────
// Admin Mode
// ─────────────────────────────────────────────
void ECommerceSystem::adminLogin() {
    printHeader("ADMIN LOGIN");
    std::string password = getStringInput("  \033[1m> Enter admin password: \033[0m");

    if (password != "admin123") {
        std::cout << "\033[31m  ✗ Invalid password. Access denied.\033[0m" << std::endl;
        pressEnterToContinue();
        return;
    }

    std::cout << "\033[32m  ✓ Login successful!\033[0m" << std::endl;
    adminMenu();
}

void ECommerceSystem::adminMenu() {
    while (true) {
        printHeader("ADMIN PANEL");
        std::cout << "  \033[36m[1]\033[0m  View All Products" << std::endl;
        std::cout << "  \033[36m[2]\033[0m  Add New Product" << std::endl;
        std::cout << "  \033[36m[3]\033[0m  Update Product" << std::endl;
        std::cout << "  \033[36m[4]\033[0m  Delete Product" << std::endl;
        std::cout << "  \033[36m[5]\033[0m  View All Orders" << std::endl;
        std::cout << "  \033[36m[0]\033[0m  Logout" << std::endl;
        std::cout << std::endl;

        int choice = getIntInput("  \033[1m> Enter your choice: \033[0m");

        switch (choice) {
            case 1: browseProducts(); break;
            case 2: addProduct();     break;
            case 3: updateProduct();  break;
            case 4: deleteProduct();  break;
            case 5: viewOrders();     break;
            case 0:
                std::cout << "\033[33m  Logged out.\033[0m" << std::endl;
                return;
            default:
                std::cout << "\033[31m  Invalid choice.\033[0m" << std::endl;
        }
    }
}

void ECommerceSystem::addProduct() {
    printHeader("ADD NEW PRODUCT");

    // Auto-generate next ID
    int newId = 1;
    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].id >= newId) newId = products[i].id + 1;
    }

    std::string name  = getStringInput("  \033[1m> Product Name: \033[0m");
    std::string desc  = getStringInput("  \033[1m> Description: \033[0m");
    std::string cat   = getStringInput("  \033[1m> Category: \033[0m");
    double price      = 0;
    std::cout << "  \033[1m> Price ($): \033[0m";
    std::cin >> price;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    int stock         = getIntInput("  \033[1m> Stock Quantity: \033[0m");

    Product p(newId, name, desc, cat, price, stock);
    products.push_back(p);
    saveProducts();

    std::cout << std::endl;
    std::cout << "\033[32m  ✓ Product added successfully (ID: " << newId << ")\033[0m" << std::endl;
    p.display();
    pressEnterToContinue();
}

void ECommerceSystem::updateProduct() {
    printHeader("UPDATE PRODUCT");
    int productId = getIntInput("  \033[1m> Enter Product ID to update: \033[0m");
    Product* p = findProductById(productId);

    if (p == NULL) {
        std::cout << "\033[31m  ✗ Product not found.\033[0m" << std::endl;
        pressEnterToContinue();
        return;
    }

    std::cout << "  Current product details:" << std::endl;
    p->display();
    std::cout << std::endl;
    std::cout << "  \033[90m(Leave blank and press Enter to keep current value)\033[0m" << std::endl;

    std::string input;

    input = getStringInput("  \033[1m> New Name [" + p->name + "]: \033[0m");
    if (!input.empty()) p->name = input;

    input = getStringInput("  \033[1m> New Description [" + p->description + "]: \033[0m");
    if (!input.empty()) p->description = input;

    input = getStringInput("  \033[1m> New Category [" + p->category + "]: \033[0m");
    if (!input.empty()) p->category = input;

    std::ostringstream priceStr;
    priceStr << std::fixed << std::setprecision(2) << p->price;
    input = getStringInput("  \033[1m> New Price [$" + priceStr.str() + "]: \033[0m");
    if (!input.empty()) p->price = std::stod(input);

    input = getStringInput("  \033[1m> New Stock [" + std::to_string(p->stockQty) + "]: \033[0m");
    if (!input.empty()) p->stockQty = std::stoi(input);

    saveProducts();
    std::cout << "\033[32m  ✓ Product updated successfully.\033[0m" << std::endl;
    p->display();
    pressEnterToContinue();
}

void ECommerceSystem::deleteProduct() {
    printHeader("DELETE PRODUCT");
    int productId = getIntInput("  \033[1m> Enter Product ID to delete: \033[0m");

    for (size_t i = 0; i < products.size(); i++) {
        if (products[i].id == productId) {
            std::cout << "  Product to delete:" << std::endl;
            products[i].display();
            std::string confirm = getStringInput("  \033[1m> Confirm deletion? (y/n): \033[0m");
            if (confirm == "y" || confirm == "Y") {
                products.erase(products.begin() + i);
                saveProducts();
                std::cout << "\033[32m  ✓ Product deleted successfully.\033[0m" << std::endl;
            } else {
                std::cout << "\033[33m  Deletion cancelled.\033[0m" << std::endl;
            }
            pressEnterToContinue();
            return;
        }
    }

    std::cout << "\033[31m  ✗ Product not found.\033[0m" << std::endl;
    pressEnterToContinue();
}

void ECommerceSystem::viewOrders() {
    printHeader("ORDER HISTORY");

    if (orders.empty()) {
        std::cout << "\033[33m  No orders have been placed yet.\033[0m" << std::endl;
    } else {
        std::cout << "  \033[1mTotal Orders: " << orders.size() << "\033[0m" << std::endl;
        printSeparator();
        for (size_t i = 0; i < orders.size(); i++) {
            orders[i].display();
        }
    }
    pressEnterToContinue();
}
