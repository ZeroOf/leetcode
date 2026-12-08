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
    vector<vector<int>> levelOrder(TreeNode* root) {
      std::queue<const TreeNode *> nextlayer;
      nextlayer.push(root);
      vector<vector<int>> res;
      if(nullptr == root) {
        return res;
      }
      int curSize = 0;
      while (!nextlayer.empty()) {
        curSize = nextlayer.size();
        vector<int> curLayer;
        curLayer.reserve(curSize);
        for (int i = 0; i < curSize; ++i) {
          const TreeNode* curNode = nextlayer.front();
          nextlayer.pop();
          curLayer.push_back(curNode->val);

          if (curNode->left != nullptr) {
            nextlayer.push(curNode->left);
          }
          if (curNode->right != nullptr) {
            nextlayer.push(curNode->right);
          }
        }
        res.push_back(std::move(curLayer));
      }

      return res;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(binary_tree_level_order_traversal, demo) {
  Solution solution; {
    const BinaryTree binary_tree("[3,9,20,null,null,15,7]");
    const vector<vector<int>> expect{{3}, {9, 20}, {15, 7}};
    EXPECT_EQ(solution.levelOrder(binary_tree.getRoot()), expect);
  } {
    const BinaryTree binary_tree{"[1]"};
    const vector<vector<int>> expect{{1}};
    EXPECT_EQ(solution.levelOrder(binary_tree.getRoot()), expect);
  } {
    const BinaryTree binary_tree{"[]"};
    constexpr vector<vector<int>> expect;
    EXPECT_EQ(solution.levelOrder(binary_tree.getRoot()), expect);
  }
}
