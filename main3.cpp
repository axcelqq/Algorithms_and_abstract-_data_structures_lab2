#include "set.h"
#include <iostream>
#include <string>

int main() {
    // отключение синхронизации для ускорения ввода-вывода
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::string genome1, genome2;
    if (!(std::cin >> genome1 >> genome2)) {
        return 0; // защита от пустого ввода
    }

    Set s;
    initSet(s);

    // 1. заносим все пары соседних букв из второго генома в множество
    for (size_t i = 0; i + 1 < genome2.length(); ++i) {
        std::string pair;
        pair += genome2[i];
        pair += genome2[i + 1];
        setAdd(s, pair); // дубликаты в множество не добавятся
    }

    // 2. Проверяем пары из первого генома
    int count = 0;
    for (size_t i = 0; i + 1 < genome1.length(); ++i) {
        std::string pair;
        pair += genome1[i];
        pair += genome1[i + 1];
        
        if (setAt(s, pair)) {
            ++count;
        }
    }

    std::cout << count << "\n";

    destroySet(s);
    return 0;
}