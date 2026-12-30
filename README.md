# Discrete-Event Simulation of Quick Commerce Networks

A command-line quick commerce backend in **C++17** with a catalog, search, carts, checkout and a discrete-event simulation of many shoppers.

## Build and run

```bash
g++ -std=c++17 -O2 -Wall -Wextra -o quickcommerce main.cpp
./quickcommerce        # Windows: .\quickcommerce.exe
```

## Modules

| File | Role |
|---|---|
| `hashing.hpp` | Custom FNV-1a hash and `HashMap` alias |
| `catalog.hpp` | Products and inverted-index search |
| `cart.hpp` | Per-user cart |
| `checkout.hpp` | All-or-nothing stock update and billing |
| `simulator.hpp` | Event queue and shopper behaviour |
| `main.cpp` | Command-line interface |

## How the simulation works

Events sit in a min-priority queue ordered by simulated time. Each shopper arrives within 10 minutes, picks 1 to 4 random products, then checks out or (15% chance) abandons the cart. Shoppers' events interleave, so stock can sell out between adding an item and paying for it.

Concurrency is **simulated**: the program is single-threaded. The simulation runs on a copy of the catalog.

## Complexity

| Operation | Cost |
|---|---|
| Cart add, remove, lookup | O(1) average |
| Product lookup by ID | O(1) average |
| Search | Depends on the number of matching IDs |
| Schedule or take an event | O(log E), where E is pending events |

## Limitations

- Data is in memory and resets on exit
- Search matches whole words only
- Fixed sample catalog
- The same seed may give different results with different compilers
