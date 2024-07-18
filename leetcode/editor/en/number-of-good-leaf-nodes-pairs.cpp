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
  int countPairs(TreeNode *root, int distance) {
    std::vector<int> leavesPath;
    int res = 0;
    dfs(root, leavesPath, res, distance);
    return res;
  }

 private:
  // path start with the left node, not contain the node which is visiting
  void dfs(TreeNode *pVisit, vector<int> &leavesPath, int &goodCount, const int distance) {
    // leaf node, check if there is a path less or equal than good
    if (nullptr == pVisit->left && nullptr == pVisit->right) {
      for_each(leavesPath.begin(), leavesPath.end(), [distance, &goodCount](const auto &path) {
        if (path <= distance) {
          ++goodCount;
        }
      });
      leavesPath.emplace_back(1);
      return;
    }

    const int sizeBeforeVisit = leavesPath.size();
    int sizeAfterVisit = sizeBeforeVisit;
    for_each(leavesPath.begin(), leavesPath.end(), [](auto &path) {
      ++path;
    });

    // visit left
    if (pVisit->left) {
      dfs(pVisit->left, leavesPath, goodCount, distance);
      for_each(leavesPath.begin() + sizeBeforeVisit, leavesPath.end(), [](auto &path) {
        ++path;
      });
      sizeAfterVisit = leavesPath.size();
    }

    if (pVisit->right) {
      dfs(pVisit->right, leavesPath, goodCount, distance);
      for_each(leavesPath.begin() + sizeAfterVisit, leavesPath.end(), [](auto &path) {
        ++path;
      });
    }

    for_each(leavesPath.begin(), leavesPath.begin() + sizeBeforeVisit, [](auto &path) {
      --path;
    });
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(number_of_good_leaf_nodes_pairs, demo) {
  Solution solution;
  {
    BinaryTree binaryTree("[1,2,3,null,4]");
    ASSERT_EQ(solution.countPairs(binaryTree.getRoot(), 3), 1);
  }

  {
    BinaryTree binaryTree("[1,2,3,4,5,6,7]");
    ASSERT_EQ(solution.countPairs(binaryTree.getRoot(), 3), 2);
  }

  {
    BinaryTree binaryTree("[7,1,4,6,null,5,3,null,null,null,null,null,2]");
    ASSERT_EQ(solution.countPairs(binaryTree.getRoot(), 3), 1);
  }
}