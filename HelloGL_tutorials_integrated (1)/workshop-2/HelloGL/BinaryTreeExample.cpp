#include "BinaryTreeExample.h"

#include <iostream>

TreeNode* BinaryTreeExample::MakeNode(char data)
{
    TreeNode* node = new TreeNode();
    node->data = data;
    node->left = nullptr;
    node->right = nullptr;
    return node;
}

TreeNode* BinaryTreeExample::MakeTree()
{
    TreeNode* root = MakeNode('A');
    root->left = MakeNode('B');
    root->right = MakeNode('C');
    root->left->left = MakeNode('D');
    root->left->right = MakeNode('E');
    root->right->right = MakeNode('F');
    return root;
}

void BinaryTreeExample::PreOrder(TreeNode* node)
{
    if (node == nullptr) return;
    std::cout << node->data << " ";
    PreOrder(node->left);
    PreOrder(node->right);
}

void BinaryTreeExample::InOrder(TreeNode* node)
{
    if (node == nullptr) return;
    InOrder(node->left);
    std::cout << node->data << " ";
    InOrder(node->right);
}

void BinaryTreeExample::PostOrder(TreeNode* node)
{
    if (node == nullptr) return;
    PostOrder(node->left);
    PostOrder(node->right);
    std::cout << node->data << " ";
}

void BinaryTreeExample::DeleteTree(TreeNode* node)
{
    if (node == nullptr) return;
    DeleteTree(node->left);
    DeleteTree(node->right);
    delete node;
}
