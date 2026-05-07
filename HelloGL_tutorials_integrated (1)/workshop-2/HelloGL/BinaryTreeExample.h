#pragma once

struct TreeNode
{
    char data;
    TreeNode* left;
    TreeNode* right;
};

class BinaryTreeExample
{
public:
    static TreeNode* MakeNode(char data);
    static TreeNode* MakeTree();
    static void PreOrder(TreeNode* node);
    static void InOrder(TreeNode* node);
    static void PostOrder(TreeNode* node);
    static void DeleteTree(TreeNode* node);
};
