#include "Product.h"

Product::Product() : id(0), price(0.0), stockQty(0) {}

Product::Product(int id, const std::string& name, const std::string& description,
                 const std::string& category, double price, int stockQty)
    : id(id), name(name), description(description),
      category(category), price(price), stockQty(stockQty) {}

void Product::display() const {
    std::cout << "\033[36m  [" << id << "]\033[0m "
              << "\033[1m" << name << "\033[0m" << std::endl;
    std::cout << "       " << description << std::endl;
    std::cout << "       Category: \033[33m" << category << "\033[0m"
              << "  |  Price: \033[32m$" << std::fixed << std::setprecision(2) << price << "\033[0m"
              << "  |  In Stock: \033[35m" << stockQty << "\033[0m" << std::endl;
}

std::string Product::serialize() const {
    std::ostringstream oss;
    oss << id << "|" << name << "|" << description << "|"
        << category << "|" << std::fixed << std::setprecision(2) << price << "|" << stockQty;
    return oss.str();
}

Product Product::deserialize(const std::string& line) {
    Product p;
    std::istringstream iss(line);
    std::string token;

    if (std::getline(iss, token, '|')) p.id = std::stoi(token);
    if (std::getline(iss, token, '|')) p.name = token;
    if (std::getline(iss, token, '|')) p.description = token;
    if (std::getline(iss, token, '|')) p.category = token;
    if (std::getline(iss, token, '|')) p.price = std::stod(token);
    if (std::getline(iss, token, '|')) p.stockQty = std::stoi(token);

    return p;
}
