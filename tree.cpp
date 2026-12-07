#include "tree.h"
#include <algorithm> 
#include <cmath>  

TreeNode* insertTree(TreeNode* root, int val) {
    if (root == nullptr) {
        TreeNode* newNode = new TreeNode;
        newNode->data = val;
        newNode->left = nullptr;
        newNode->right = nullptr;
        return newNode;
    }
    
    if (val < root->data) {
        root->left = insertTree(root->left, val);
    } else if (val > root->data) {
        root->right = insertTree(root->right, val);
    }
    // Если val == root->data, дубликат игнорируется
    
    return root;
}

int checkAVL(TreeNode* root) {
    if (root == nullptr) {
        return 0; 
    }
    
    int leftHeight = checkAVL(root->left);
    if (leftHeight == -1) return -1; 
    
    int rightHeight = checkAVL(root->right);
    if (rightHeight == -1) return -1;
    
    // Проверка баланса текущего узла
    if (std::abs(leftHeight - rightHeight) > 1) {
        return -1;
    }
    
    // Возвращаем высоту текущего поддерева
    return 1 + std::max(leftHeight, rightHeight);
}

void destroyTree(TreeNode* root) {
    if (root != nullptr) {
        destroyTree(root->left);
        destroyTree(root->right);
        delete root;
    }
}