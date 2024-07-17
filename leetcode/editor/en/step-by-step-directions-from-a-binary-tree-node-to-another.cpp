#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)

class Solution {
 public:
  // dfs find the tow string of path from root to val
  // then cut the same part, reverse the path to start, then cat the path to dest
  string getDirections(TreeNode *root, int startValue, int destValue) {
    string path2start, path2dest, currPath;
    findVal(root, startValue, path2start);
    findVal(root, destValue, path2dest);
    int i = 0;
    for (; i < std::min(path2dest.size(), path2start.size()); ++i) {
      if (path2start[i] != path2dest[i]) {
        break;
      }
    }
    path2start = std::string(path2start.size() - i, 'U');
    path2dest = path2dest.substr(i);
    return path2start + path2dest;
  }

 private:

  bool findVal(const TreeNode *cur, const int target, std::string &path2CurrentNode) {
    if (nullptr == cur) {
      return false;
    }

    if (target == cur->val) {
      return true;
    }

    path2CurrentNode.push_back('L');
    if (findVal(cur->left, target, path2CurrentNode)) {
      return true;
    }
    path2CurrentNode.back() = 'R';
    if (findVal(cur->right, target, path2CurrentNode)) {
      return true;
    }
    path2CurrentNode.pop_back();
    return false;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(step_by_step_directions_from_a_binary_tree_node_to_another, demo) {
  Solution solution;
  {
    BinaryTree input("[5,1,2,3,null,6,4]");
    ASSERT_EQ(solution.getDirections(input.getRoot(), 3, 6), "UURL");
  }

  {
    BinaryTree input("[2,1]");
    ASSERT_EQ(solution.getDirections(input.getRoot(), 2, 1), "L");
  }
}