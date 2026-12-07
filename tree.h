#ifndef TREE_H
#define TREE_H

struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
};

// вставка элемента в бинарное дерево поиска
TreeNode* insertTree(TreeNode* root, int val);

// проверка на АВЛ-сбалансированность.
// возвращает высоту, если дерево сбалансировано, или -1, если нет.
int checkAVL(TreeNode* root);

void destroyTree(TreeNode* root);

#endif