#pragma once
#include <iomanip>
#include <iostream>
#include <queue>
#include <random>
#include <vector>
#include "checkout.hpp"

struct Stats {
    int orders = 0, abandoned = 0, stockConflicts = 0, emptyCarts = 0, units = 0;
    long long revenue = 0;
    int endTime = 0;  // simulated seconds
};

// Users are interleaved on a simulated clock. This models concurrency
// without threads: the earliest pending event always runs next.
class Simulator {
    enum class Type { Browse, Checkout };
    struct Event {
        int time, seq, user;
        Type type;
        bool operator>(const Event& o) const {
            return time != o.time ? time > o.time : seq > o.seq;
        }
    };
    struct User {
        Cart cart;
        int itemsLeft = 0;
    };

    Catalog catalog;  // private copy, so real stock is untouched
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> queue;
    std::mt19937 rng;
    int seq = 0;

    int random(int lo, int hi) { return std::uniform_int_distribution<int>(lo, hi)(rng); }
    void schedule(int time, int user, Type type) { queue.push({time, seq++, user, type}); }

public:
    Simulator(const Catalog& c, unsigned seed) : catalog(c), rng(seed) {}

    Stats run(int userCount, bool trace) {
        Stats s;
        if (userCount <= 0 || catalog.ids().empty()) return s;
        std::vector<User> users(userCount);
        for (int u = 0; u < userCount; ++u) {
            users[u].itemsLeft = random(1, 4);
            schedule(random(0, 600), u, Type::Browse);  // arrivals over 10 minutes
        }
        while (!queue.empty()) {
            Event e = queue.top();
            queue.pop();
            User& user = users[e.user];
            s.endTime = e.time;
            if (e.type == Type::Browse) {
                const auto& ids = catalog.ids();
                const std::string& id = ids[random(0, static_cast<int>(ids.size()) - 1)];
                if (catalog.find(id)->stock > user.cart.quantity(id)) user.cart.add(id, 1);
                if (trace) std::cout << "t=" << e.time << "s user " << e.user + 1 << " browses " << catalog.find(id)->name << '\n';
                Type next = --user.itemsLeft > 0 ? Type::Browse : Type::Checkout;
                schedule(e.time + random(5, 60), e.user, next);
            } else if (user.cart.empty()) {
                ++s.emptyCarts;  // everything picked was out of stock
            } else if (random(1, 100) <= 15) {
                ++s.abandoned;
            } else {
                Receipt r = checkout(catalog, user.cart);
                if (!r.ok) {  // someone else bought the stock first: drop those items
                    ++s.stockConflicts;
                    for (const auto& id : r.unavailable) user.cart.remove(id);
                    r = checkout(catalog, user.cart);
                }
                if (r.ok) {
                    ++s.orders;
                    s.units += r.units;
                    s.revenue += r.total;
                } else {
                    ++s.emptyCarts;
                }
                if (trace) std::cout << "t=" << e.time << "s user " << e.user + 1 << (r.ok ? " places an order\n" : " leaves with nothing\n");
            }
        }
        return s;
    }
};
