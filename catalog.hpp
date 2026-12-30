#pragma once
#include <algorithm>
#include <cctype>
#include <iterator>
#include <set>
#include <sstream>
#include <string>
#include <vector>
#include "hashing.hpp"

struct Product {
    std::string id, name, category;
    long long price;  // in paise, to avoid floating-point errors
    int stock;
};

// Splits text into lower-case words.
inline std::vector<std::string> words(const std::string& text) {
    std::string clean;
    for (unsigned char c : text)
        clean += std::isalnum(c) ? static_cast<char>(std::tolower(c)) : ' ';
    std::istringstream in(clean);
    std::vector<std::string> out;
    for (std::string w; in >> w;) out.push_back(w);
    return out;
}

// Stores products and an inverted index: word -> set of product IDs.
class Catalog {
    HashMap<Product> products;
    HashMap<std::set<std::string>> index;
    std::vector<std::string> order;  // IDs in insertion order

public:
    void add(const Product& p) {
        if (!products.emplace(p.id, p).second) return;  // ignore duplicate IDs
        order.push_back(p.id);
        for (const auto& w : words(p.name + " " + p.category)) index[w].insert(p.id);
    }

    Product* find(const std::string& id) {
        auto it = products.find(id);
        return it == products.end() ? nullptr : &it->second;
    }

    const Product* find(const std::string& id) const {
        auto it = products.find(id);
        return it == products.end() ? nullptr : &it->second;
    }

    // Products matching every word of the query.
    std::vector<std::string> search(const std::string& query) const {
        std::set<std::string> result;
        bool first = true;
        for (const auto& w : words(query)) {
            auto it = index.find(w);
            if (it == index.end()) return {};
            if (first) {
                result = it->second;
                first = false;
            } else {
                std::set<std::string> common;
                std::set_intersection(result.begin(), result.end(), it->second.begin(), it->second.end(),
                                      std::inserter(common, common.begin()));
                result.swap(common);
            }
        }
        return {result.begin(), result.end()};
    }

    const std::vector<std::string>& ids() const { return order; }
};
