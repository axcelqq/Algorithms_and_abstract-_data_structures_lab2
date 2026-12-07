#include "lru_cache.h"
#include <iostream>
#include <string>

int main() {
    // ускорение ввода/вывода
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int capacity, Q;
    if (!(std::cin >> capacity >> Q)) return 0;

    LRUCache cache;
    initCache(cache, capacity);

    for (int i = 0; i < Q; ++i) {
        std::string cmd;
        std::cin >> cmd;

        if (cmd == "SET") {
            int x, y;
            std::cin >> x >> y;
            put(cache, x, y);
        } else if (cmd == "GET") {
            int x;
            std::cin >> x;
            std::cout << get(cache, x) << " ";
        }
    }
    std::cout << "\n";

    destroyCache(cache);
    return 0;
}