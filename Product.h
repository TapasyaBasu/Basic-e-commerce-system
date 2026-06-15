#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>

struct Product {
    int id;
    std::string name;
    std::string description;
    std::string category;
    double price;
    int stockQty;

    Product();
    Product(int id, const std::string& name, const std::string& description,
            const std::string& category, double price, int stockQty);

    // Display product info to console
    void display() const;

    // Serialize to a single line for file storage (pipe-delimited)
    std::string serialize() const;

    // Deserialize from a single line
    static Product deserialize(const std::string& line);
};

#endif // PRODUCT_H
