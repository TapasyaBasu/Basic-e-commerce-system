# Basic E-Commerce System in C++

A premium, object-oriented console-based E-commerce System developed in C++. It allows customers to browse products, search by category, manage a shopping cart, and complete checkouts. It also features a secure administrative panel for product catalog management (CRUD operations) and transaction history tracking.

All data (products database and orders history) is fully persisted across sessions using local flat-file storage.

---

## Features

### 🛒 Customer Interface
- **Browse Catalog:** Clean, formatted list of all available items.
- **Search Category:** Filter products by department (case-insensitive).
- **Cart Management:** Add products, update quantities, remove items, or clear cart.
- **Checkout Process:** Validates stock levels, updates inventory database, generates a structured order receipt, and saves details.

### 🛡️ Administrative Portal
- **Protected Access:** Password-secured administrative gate (`admin123`).
- **Product Management:** Add new items, update details, or delete items from catalog.
- **Order History:** Audit-trail listing all placed orders, customers, timestamps, subtotals, taxes, and totals.

### 💾 Data Persistence
- **Products Database:** Maintained in `products.txt`.
- **Order History Database:** Maintained in `orders.txt`.

---

## Code Architecture

- **`main.cpp`**: Launch point and bootstrap.
- **`Product` (`Product.h`/`.cpp`)**: Representation of single products, serialization utility.
- **`CartItem` (`CartItem.h`)**: Cart wrapper linking a product and desired quantity.
- **`ShoppingCart` (`ShoppingCart.h`/`.cpp`)**: Collection of cart items and pricing logic (tax calculations).
- **`Order` (`Order.h`/`.cpp`)**: Record of complete checkouts and receipt visualization.
- **`ECommerceSystem` (`ECommerceSystem.h`/`.cpp`)**: Central orchestrator, menu controls, file handlers.

---

## Setup & Compilation

Ensure you have a C++ compiler installed (e.g., GCC/MinGW).

### Compile
```bash
g++ -std=c++11 -o ecommerce.exe main.cpp Product.cpp ShoppingCart.cpp Order.cpp ECommerceSystem.cpp
```

### Run
```bash
# Windows
.\ecommerce.exe

# Linux / macOS
./ecommerce.exe
```

*Admin Password: `admin123`*
