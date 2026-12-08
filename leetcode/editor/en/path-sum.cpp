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
    bool hasPathSum(TreeNode* root, int targetSum) {
      if (nullptr == root) {
        return targetSum == 0;
      }
      return HasPathsum(root, targetSum, 0);
    }

  private:
    bool HasPathsum(TreeNode* root, const int targetSum, int curSum) {
      if (root->left == nullptr && root->right == nullptr) {
        return targetSum == curSum + root->val;
      }
      curSum += root->val;
      bool leftPathSum = true;
      if (nullptr != root->left) {
        if (HasPathsum(root->left, targetSum, curSum)) {
          return true;
        }
      }

      if (nullptr != root->right) {
        if (HasPathsum(root->right, targetSum, curSum)) {
          return true;
        }
      }
      return false;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(path_sum, demo) {
  Solution solution; {
    BinaryTree binary_tree("[5,4,8,11,null,13,4,7,2,null,null,null,1]");
    EXPECT_TRUE(solution.hasPathSum(binary_tree.getRoot(),22));
  } {
    BinaryTree binary_tree("[1,2,3]");
    EXPECT_FALSE(solution.hasPathSum(binary_tree.getRoot(), 5));
  }
  {
    BinaryTree binary_tree("[]");
    EXPECT_TRUE(solution.hasPathSum(binary_tree.getRoot(),0));
  }
}
