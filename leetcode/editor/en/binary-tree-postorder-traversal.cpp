#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    vector<int> postorderTraversal(TreeNode* root) {
      vector<int> res;
      PostOrderTraversalWithQ(root, res);
      return res;
    }

  private:
    static void PostOrderTraversal(TreeNode* root, vector<int>&res) {
      if (root->left) {
        PostOrderTraversal(root->left, res);
      }
      if (root->right) {
        PostOrderTraversal(root->right, res);
      }
      res.push_back(root->val);
    }
    static void PostOrderTraversalWithQ(TreeNode* root, vector<int>&res) {
      std::queue<TreeNode *> pendingVisit;
      std::stack<TreeNode *> visited;
      pendingVisit.push(root);
      while (!pendingVisit.empty()) {
        auto pCurNode = pendingVisit.front();
        pendingVisit.pop();
        if (nullptr == pCurNode) {
          continue;
        }
        visited.push(pCurNode);

        pendingVisit.push(pCurNode->right);
        pendingVisit.push(pCurNode->left);
      }
      while (!visited.empty()) {
        const auto pCurNode = visited.top();
        visited.pop();
        res.push_back(pCurNode->val);
      }
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(binary_tree_postorder_traversal, demo) {
  Solution solution;
  {
    BinaryTree binary_tree("[1,null,2,3]");
    binary_tree.printBT();
    const vector<int> expect{3, 2, 1};
    EXPECT_EQ(solution.postorderTraversal(binary_tree.getRoot()), expect);
  }
  {
    BinaryTree binary_tree("[3,2,4,null,null,1]");
    binary_tree.printBT();
    const vector<int> expect{2,1,3,4};
    EXPECT_EQ(solution.postorderTraversal(binary_tree.getRoot()), expect);
  }
}
