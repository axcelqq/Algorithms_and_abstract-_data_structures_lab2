#include "expression.h"
#include <iostream>
#include <string>

int main() {
    std::string s;
    std::getline(std::cin, s);

    int result = 0;
    if (evaluateExpression(s, result)) {
        std::cout << result << '\n';
    } else {
        std::cout << "Ошибка\n";
    }

    return 0;
}