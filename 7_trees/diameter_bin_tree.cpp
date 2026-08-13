

#include <algorithm>
#include <cstddef>
#include <stack>
#include <utility>
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode()
        : val(0)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x)
        : val(x)
        , left(nullptr)
        , right(nullptr)
    {
    }
    TreeNode(int x, TreeNode* left, TreeNode* right)
        : val(x)
        , left(left)
        , right(right)
    {
    }
};

class Solution {
public:
    int diameterOfBinaryTree(TreeNode* root)
    {
        height(root);
        return maxDiam_;
    }

    int height(TreeNode* root)
    {
        if (root == nullptr)
            return 0;
        int height_left = height(root->left);
        int height_right = height(root->right);
        maxDiam_ = std::max(maxDiam_, height_left + height_right);
        return 1 + std::max(height_left, height_right);
    }

private:
    int maxDiam_ { 0 };
};