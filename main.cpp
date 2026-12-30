// Quick commerce network: interactive store and discrete-event simulation (C++17).
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include "simulator.hpp"

std::string prompt(const std::string& label) {
    std::cout << label;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\nGoodbye.\n";
        std::exit(0);
    }
    return line;
}

// Reads a whole number in [lo, hi]. Returns false on bad input.
bool readInt(const std::string& label, int lo, int hi, int& out) {
    std::string s = prompt(label);
    if (s.empty() || s.size() > 6 || s.find_first_not_of("0123456789") != std::string::npos) return false;
    out = std::stoi(s);
    return out >= lo && out <= hi;
}

std::string rupees(long long paise) {
    std::string cents = std::to_string(paise % 100);
    return "Rs " + std::to_string(paise / 100) + "." + (cents.size() < 2 ? "0" : "") + cents;
}

std::string upper(std::string s) {
    for (char& c : s) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
    return s;
}

void show(const Catalog& catalog, const std::vector<std::string>& ids) {
    if (ids.empty()) std::cout << "No products found.\n";
    for (const auto& id : ids) {
        const Product& p = *catalog.find(id);
        std::cout << std::left << std::setw(6) << p.id << std::setw(22) << p.name << std::setw(12) << p.category
                  << std::setw(12) << rupees(p.price) << "stock " << p.stock << '\n';
    }
}

void showCart(const Catalog& catalog, const Cart& cart) {
    if (cart.empty()) {
        std::cout << "Cart is empty.\n";
        return;
    }
    long long total = 0;
    for (const auto& [id, qty] : cart.contents()) {
        const Product& p = *catalog.find(id);
        std::cout << std::left << std::setw(6) << id << std::setw(22) << p.name << "x" << std::setw(6) << qty
                  << rupees(p.price * qty) << '\n';
        total += p.price * qty;
    }
    std::cout << "Total: " << rupees(total) << '\n';
}

Catalog sampleCatalog() {
    Catalog c;
    for (const Product& p : std::initializer_list<Product>{
             {"P01", "Toned Milk 1L", "dairy", 7200, 40}, {"P02", "Paneer 200g", "dairy", 9500, 25},
             {"P03", "Curd 400g", "dairy", 4500, 30},     {"P04", "Brown Bread", "bakery", 5000, 20},
             {"P05", "Butter Cookies", "bakery", 6000, 35}, {"P06", "Banana 6pc", "fruits", 4800, 30},
             {"P07", "Apple 1kg", "fruits", 18000, 15},   {"P08", "Potato 1kg", "vegetables", 3500, 50},
             {"P09", "Tomato 500g", "vegetables", 3000, 40}, {"P10", "Potato Chips", "snacks", 2000, 60},
             {"P11", "Instant Noodles", "snacks", 1400, 80}, {"P12", "Cola 750ml", "beverages", 4000, 45}})
        c.add(p);
    return c;
}

int main() {
    Catalog catalog = sampleCatalog();
    HashMap<Cart> carts;  // one cart per user
    std::string user = "guest";

    while (true) {
        std::cout << "\n=== Quick Commerce (user: " << user << ") ===\n"
                     "1. Browse catalog\n2. Search\n3. Add to cart\n4. Remove from cart\n5. View cart\n"
                     "6. Checkout\n7. Switch user\n8. Run simulation\n0. Exit\n";
        const std::string choice = prompt("Choice: ");

        if (choice == "1") {
            show(catalog, catalog.ids());
        } else if (choice == "2") {
            show(catalog, catalog.search(prompt("Search: ")));
        } else if (choice == "3") {
            const std::string id = upper(prompt("Product ID: "));
            const Product* p = catalog.find(id);
            int qty = 0;
            if (!p) std::cout << "Unknown product.\n";
            else if (!readInt("Quantity: ", 1, 999, qty)) std::cout << "Invalid quantity.\n";
            else if (carts[user].quantity(id) + qty > p->stock) std::cout << "Not enough stock.\n";
            else {
                carts[user].add(id, qty);
                std::cout << "Added.\n";
            }
        } else if (choice == "4") {
            std::cout << (carts[user].remove(upper(prompt("Product ID: "))) ? "Removed.\n" : "Not in cart.\n");
        } else if (choice == "5") {
            showCart(catalog, carts[user]);
        } else if (choice == "6") {
            Receipt r = checkout(catalog, carts[user]);
            if (r.ok) std::cout << "Order placed. Paid " << rupees(r.total) << '\n';
            else if (r.unavailable.empty()) std::cout << "Cart is empty.\n";
            else {
                std::cout << "Not enough stock for:";
                for (const auto& id : r.unavailable) std::cout << ' ' << id;
                std::cout << "\nRemove these items and try again.\n";
            }
        } else if (choice == "7") {
            const std::string name = prompt("User name: ");
            if (!name.empty()) user = name;
        } else if (choice == "8") {
            int users = 0, seed = 0;
            if (!readInt("Number of users (1-100000): ", 1, 100000, users) || !readInt("Seed (0-999999): ", 0, 999999, seed)) {
                std::cout << "Invalid input.\n";
                continue;
            }
            Simulator sim(catalog, seed);
            Stats s = sim.run(users, users <= 5);
            std::cout << "\nOrders: " << s.orders << "\nAbandoned carts: " << s.abandoned
                      << "\nCheckout stock conflicts: " << s.stockConflicts << "\nLeft with nothing: " << s.emptyCarts
                      << "\nUnits sold: " << s.units << "\nRevenue: " << rupees(s.revenue)
                      << "\nSimulated time: " << s.endTime << " s\n";
        } else if (choice == "0") {
            std::cout << "Goodbye.\n";
            return 0;
        } else {
            std::cout << "Invalid choice.\n";
        }
    }
}
