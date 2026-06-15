#include "Order.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>

Order::Order() : orderId(0), subtotal(0), tax(0), total(0) {}

Order::Order(int orderId, const std::string& customerName, const std::string& dateTime,
             const std::vector<CartItem>& items, double subtotal, double tax, double total)
    : orderId(orderId), customerName(customerName), dateTime(dateTime),
      items(items), subtotal(subtotal), tax(tax), total(total) {}

void Order::display() const {
    std::cout << std::endl;
    std::cout << "  \033[1;34m╔══════════════════════════════════════════════════════╗\033[0m" << std::endl;
    std::cout << "  \033[1;34m║\033[0m  \033[1mOrder #" << orderId << "\033[0m"
              << std::string(44 - std::to_string(orderId).length(), ' ')
              << "\033[1;34m║\033[0m" << std::endl;
    std::cout << "  \033[1;34m╠══════════════════════════════════════════════════════╣\033[0m" << std::endl;
    std::cout << "  \033[1;34m║\033[0m  Customer: \033[33m" << customerName << "\033[0m"
              << std::string(42 - customerName.length(), ' ')
              << "\033[1;34m║\033[0m" << std::endl;
    std::cout << "  \033[1;34m║\033[0m  Date:     " << dateTime
              << std::string(42 - dateTime.length(), ' ')
              << "\033[1;34m║\033[0m" << std::endl;
    std::cout << "  \033[1;34m╠══════════════════════════════════════════════════════╣\033[0m" << std::endl;

    for (size_t i = 0; i < items.size(); i++) {
        std::ostringstream line;
        line << items[i].product.name << " x" << items[i].quantity
             << " @ $" << std::fixed << std::setprecision(2) << items[i].product.price
             << " = $" << items[i].getSubtotal();
        std::string lineStr = line.str();
        int padding = 52 - (int)lineStr.length();
        if (padding < 0) padding = 0;
        std::cout << "  \033[1;34m║\033[0m  " << lineStr
                  << std::string(padding, ' ')
                  << "\033[1;34m║\033[0m" << std::endl;
    }

    std::cout << "  \033[1;34m╠══════════════════════════════════════════════════════╣\033[0m" << std::endl;

    std::ostringstream subLine, taxLine, totLine;
    subLine << "Subtotal: $" << std::fixed << std::setprecision(2) << subtotal;
    taxLine << "Tax (10%): $" << std::fixed << std::setprecision(2) << tax;
    totLine << "TOTAL: $" << std::fixed << std::setprecision(2) << total;

    std::string s1 = subLine.str(), s2 = taxLine.str(), s3 = totLine.str();
    std::cout << "  \033[1;34m║\033[0m  " << s1 << std::string(52 - s1.length(), ' ')
              << "\033[1;34m║\033[0m" << std::endl;
    std::cout << "  \033[1;34m║\033[0m  " << s2 << std::string(52 - s2.length(), ' ')
              << "\033[1;34m║\033[0m" << std::endl;
    std::cout << "  \033[1;34m║\033[0m  \033[1;32m" << s3 << "\033[0m"
              << std::string(52 - s3.length(), ' ')
              << "\033[1;34m║\033[0m" << std::endl;
    std::cout << "  \033[1;34m╚══════════════════════════════════════════════════════╝\033[0m" << std::endl;
    std::cout << std::endl;
}

std::string Order::serialize() const {
    std::ostringstream oss;
    oss << "ORDER_START" << std::endl;
    oss << orderId << "|" << customerName << "|" << dateTime << "|"
        << std::fixed << std::setprecision(2) << subtotal << "|" << tax << "|" << total << std::endl;
    oss << items.size() << std::endl;
    for (size_t i = 0; i < items.size(); i++) {
        oss << items[i].product.serialize() << "|" << items[i].quantity << std::endl;
    }
    oss << "ORDER_END";
    return oss.str();
}

Order Order::deserialize(std::ifstream& inFile) {
    Order order;
    std::string line;

    // Read order header line
    if (!std::getline(inFile, line)) return order;
    std::istringstream headerStream(line);
    std::string token;
    if (std::getline(headerStream, token, '|')) order.orderId = std::stoi(token);
    if (std::getline(headerStream, token, '|')) order.customerName = token;
    if (std::getline(headerStream, token, '|')) order.dateTime = token;
    if (std::getline(headerStream, token, '|')) order.subtotal = std::stod(token);
    if (std::getline(headerStream, token, '|')) order.tax = std::stod(token);
    if (std::getline(headerStream, token, '|')) order.total = std::stod(token);

    // Read item count
    if (!std::getline(inFile, line)) return order;
    int itemCount = std::stoi(line);

    // Read each item
    for (int i = 0; i < itemCount; i++) {
        if (!std::getline(inFile, line)) break;
        // Format: productId|name|desc|category|price|stockQty|cartQty
        std::istringstream itemStream(line);
        Product p;
        int qty = 0;
        if (std::getline(itemStream, token, '|')) p.id = std::stoi(token);
        if (std::getline(itemStream, token, '|')) p.name = token;
        if (std::getline(itemStream, token, '|')) p.description = token;
        if (std::getline(itemStream, token, '|')) p.category = token;
        if (std::getline(itemStream, token, '|')) p.price = std::stod(token);
        if (std::getline(itemStream, token, '|')) p.stockQty = std::stoi(token);
        if (std::getline(itemStream, token, '|')) qty = std::stoi(token);

        order.items.push_back(CartItem(p, qty));
    }

    // Read ORDER_END marker
    std::getline(inFile, line);

    return order;
}
