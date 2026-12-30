#pragma once
#include <string>
#include "hashing.hpp"

// Product ID -> quantity. Add, remove and lookup are O(1) on average.
class Cart {
    HashMap<int> items;

public:
    void add(const std::string& id, int qty) {
        if (qty > 0) items[id] += qty;
    }
    bool remove(const std::string& id) { return items.erase(id) > 0; }
    int quantity(const std::string& id) const {
        auto it = items.find(id);
        return it == items.end() ? 0 : it->second;
    }
    bool empty() const { return items.empty(); }
    void clear() { items.clear(); }
    const HashMap<int>& contents() const { return items; }
};
