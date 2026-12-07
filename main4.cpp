#include "dict.h"
#include <iostream>
#include <string>

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int n;
    if (!(std::cin >> n)) return 0;

    Dictionary dict;
    initDict(dict);

    for (int i = 0; i < n; ++i) {
        std::string word;
        std::cin >> word;
        addToDict(dict, word);
    }

    std::string word;
    int errors = 0;

    while (std::cin >> word) {
        errors += checkWord(dict, word);
    }

    std::cout << errors << "\n";
    destroyDict(dict);
    return 0;
}