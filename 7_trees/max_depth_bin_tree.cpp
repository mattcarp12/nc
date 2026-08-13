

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
    int maxDepth(TreeNode* root)
    {
        if (root == nullptr)
            return 0;
        if (root->left == nullptr && root->right == nullptr)
            return 1;
        return 1 + std::max(maxDepth(root->left), maxDepth(root->right));
    }

    int maxDepth_stack(TreeNode* root)
    {
        if (root == nullptr)
            return 0;

        size_t maxDepth = 1;
        std::stack<std::pair<TreeNode*, size_t>> s;
        TreeNode* curr = root;
        s.emplace(curr, 1);
        while (!s.empty()) {
            auto top = s.top();
            s.pop();
            maxDepth = std::max(top.second, maxDepth);
            if (top.first->left != nullptr) {
                s.emplace(top.first->left, 1 + top.second);
            }
            if (top.first->right != nullptr) {
                s.emplace(top.first->right, 1 + top.second);
            }
        }
        return static_cast<int>(maxDepth);
    }
};