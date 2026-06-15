#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include "CartItem.h"

class Order {
public:
    int orderId;
    std::string customerName;
    std::string dateTime;
    std::vector<CartItem> items;
    double subtotal;
    double tax;
    double total;

    Order();
    Order(int orderId, const std::string& customerName, const std::string& dateTime,
          const std::vector<CartItem>& items, double subtotal, double tax, double total);

    // Display order details
    void display() const;

    // Serialize order to multi-line block for file storage
    std::string serialize() const;

    // Deserialize order from lines read from file
    static Order deserialize(std::ifstream& inFile);
};

#endif // ORDER_H
