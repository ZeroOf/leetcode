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
    TreeNode* buildTree(vector<int>&preorder, vector<int>&inorder) {
      return GetNext(preorder, inorder);
    }

  private:
    TreeNode* GetNext(vector<int> preorder, vector<int> inorder) {
      if (preorder.size() == 0) {
        return nullptr;
      }
      const int visitVal = preorder[0];
      TreeNode* pRoot = new TreeNode(visitVal);
      auto it = std::find(inorder.begin(), inorder.end(), visitVal);
      int leftSize = it - inorder.begin();
      pRoot->left = GetNext(std::vector<int>(preorder.begin() + 1, preorder.begin() + leftSize + 1),
                            std::vector<int>(inorder.begin(), it));
      pRoot->right = GetNext(std::vector<int>(preorder.begin() + leftSize + 1, preorder.end()),
                             std::vector<int>(it + 1, inorder.end()));
      return pRoot;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(construct_binary_tree_from_preorder_and_inorder_traversal, demo) {
  Solution solution; {
    vector<int> preorder = {3, 9, 20, 15, 7};
    vector<int> inorder = {9, 3, 15, 20, 7};
    BinaryTree binary_tree("[3,9,20,null,null,15,7]");
    EXPECT_EQ(*solution.buildTree(preorder,inorder), *binary_tree.getRoot());
  }

  {
    vector<int> preorder = {-1};
    vector<int> inorder = {-1};
    BinaryTree binary_tree("[-1]");
    EXPECT_EQ(*solution.buildTree(preorder, inorder), *binary_tree.getRoot());
  }
}
