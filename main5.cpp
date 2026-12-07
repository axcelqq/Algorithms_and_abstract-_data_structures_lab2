#include "tree.h"
#include <iostream>

int main() {
    // ускорение ввода-вывода
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    TreeNode* root = nullptr;
    int val;
    
    while (std::cin >> val && val != 0) {
        root = insertTree(root, val);
    }
    
    // проверка баланса
    if (checkAVL(root) != -1) {
        std::cout << "YES\n";
    } else {
        std::cout << "NO\n";
    }
    
    destroyTree(root);
    return 0;
}