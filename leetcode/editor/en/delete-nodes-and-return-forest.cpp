#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
 public:
  vector<TreeNode *> delNodes(TreeNode *root, vector<int> &to_delete) {
    vector<TreeNode *> res;
    std::unordered_set<int> toDelete;
    std::copy(to_delete.begin(), to_delete.end(), std::inserter(toDelete, toDelete.begin()));
    delNodes(root, toDelete, res, true);
    return res;
  }

 private:
  bool delNodes(TreeNode *root, const unordered_set<int> &to_delete, vector<TreeNode *> &res, bool isRoot) {
    if (root == nullptr) {
      return false;
    }

    if (to_delete.contains(root->val)) {
      delNodes(root->left, to_delete, res, true);
      delNodes(root->right, to_delete, res, true);
      return true;
    }

    if (isRoot) {
      res.push_back(root);
    }

    if (delNodes(root->left, to_delete, res, false)) {
      root->left = nullptr;
    }
    if (delNodes(root->right, to_delete, res, false)) {
      root->right = nullptr;
    }
    return false;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(delete_nodes_and_return_forest, demo) {
  Solution solution;
}