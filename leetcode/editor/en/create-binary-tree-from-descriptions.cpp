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
  TreeNode *createBinaryTree(vector<vector<int>> &descriptions) {
    std::unordered_set<int> orphans;
    std::unordered_map<int, TreeNode *> treeNodes;
    treeNodes.reserve(descriptions.size());
    for (int i = 0; i < descriptions.size(); ++i) {
      auto val = descriptions[i][0];
      auto childVal = descriptions[i][1];
      auto isLeft = descriptions[i][2];
      TreeNode *node = GetNode(val, orphans, treeNodes);
      if (isLeft) {
        node->left = GetNode(childVal, orphans, treeNodes);
      } else {
        node->right = GetNode(childVal, orphans, treeNodes);
      }
      orphans.erase(childVal);
    }
    return treeNodes[*orphans.begin()];
  }

 private:

  TreeNode *GetNode(int val, unordered_set<int> &orphans, unordered_map<int, TreeNode *> &treeNodes) {
    auto &node = treeNodes[val];
    if (nullptr == node) {
      node = new TreeNode(val);
      orphans.insert(val);
    }
    return node;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(create_binary_tree_from_descriptions, demo) {
  Solution solution;
  BinaryTree binaryTree("[50,20,80,15,17,19]");
  vector<vector<int>> descriptions = {{20, 15, 1}, {20, 17, 0}, {50, 20, 1}, {50, 80, 0}, {80, 19, 1}};
  auto root = solution.createBinaryTree(descriptions);
  EXPECT_EQ(*binaryTree.getRoot(), *root);
  binaryTree.printBT();
  binaryTree.printBT(root);
}