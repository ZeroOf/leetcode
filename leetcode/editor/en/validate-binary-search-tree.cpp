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
    bool isValidBST(TreeNode* root) {
      return isValidBST(root, INT64_MAX, INT64_MIN);
    }

  private:
    static bool isValidBST(TreeNode* root, int64_t maxVal, int64_t minVal) {
      if (nullptr == root) {
        return true;
      }

      if (root->left == nullptr && root->right == nullptr) {
        return true;
      }

      if (nullptr == root->left) {
        return root->val < root->right->val && root->right->val < maxVal && isValidBST(root->right, maxVal, root->val);
      }
      if (nullptr == root->right) {
        return root->val > root->left->val && root->left->val > minVal && isValidBST(root->left, root->val, minVal);
      }

      return root->val < root->right->val && root->right->val < maxVal && isValidBST(root->right, maxVal, root->val) &&
          root->val > root->left->val && root->left->val > minVal && isValidBST(root->left, root->val, minVal);
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(validate_binary_search_tree, demo) {
  Solution solution; {
    BinaryTree binary_tree("[2,1,3]");
    EXPECT_TRUE(solution.isValidBST(binary_tree.getRoot()));
  } {
    BinaryTree binary_tree("[5,1,4,null,null,3,6]");
    EXPECT_FALSE(solution.isValidBST(binary_tree.getRoot()));
  } {
    BinaryTree binary_tree("[5,4,6,null,null,3,7]");
    EXPECT_FALSE(solution.isValidBST(binary_tree.getRoot()));
  } {
    BinaryTree binary_tree("[3,1,5,0,2,4,6,null,null,null,3]");
    binary_tree.printBT();
    EXPECT_FALSE(solution.isValidBST(binary_tree.getRoot()));
  }
}
