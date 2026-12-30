#pragma once
#include <cstdint>
#include <string>
#include <unordered_map>

// Custom FNV-1a hash for string keys.
struct FnvHash {
    size_t operator()(const std::string& s) const {
        uint64_t h = 14695981039346656037ULL;
        for (unsigned char c : s) {
            h ^= c;
            h *= 1099511628211ULL;
        }
        return static_cast<size_t>(h);
    }
};

template <typename V>
using HashMap = std::unordered_map<std::string, V, FnvHash>;
