#pragma once
#include <string>
#include <vector>
#include "cart.hpp"
#include "catalog.hpp"

struct Receipt {
    bool ok = false;
    long long total = 0;  // paise
    int units = 0;
    std::vector<std::string> unavailable;  // IDs without enough stock
};

// All-or-nothing: stock changes only if every item is available.
inline Receipt checkout(Catalog& catalog, Cart& cart) {
    Receipt r;
    if (cart.empty()) return r;
    for (const auto& [id, qty] : cart.contents()) {
        const Product* p = catalog.find(id);
        if (!p || p->stock < qty) r.unavailable.push_back(id);
    }
    if (!r.unavailable.empty()) return r;
    for (const auto& [id, qty] : cart.contents()) {
        Product* p = catalog.find(id);
        p->stock -= qty;
        r.total += p->price * qty;
        r.units += qty;
    }
    r.ok = true;
    cart.clear();
    return r;
}
