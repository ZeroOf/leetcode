#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
/*
// Definition for a Node.
class Node {
public:
    int val;
    Node* left;
    Node* right;
    Node* next;

    Node() : val(0), left(NULL), right(NULL), next(NULL) {}

    Node(int _val) : val(_val), left(NULL), right(NULL), next(NULL) {}

    Node(int _val, Node* _left, Node* _right, Node* _next)
        : val(_val), left(_left), right(_right), next(_next) {}
};
*/

class Solution {
  public:
    Node* connect(Node* root) {
      if (nullptr == root) {
        return nullptr;
      }
      std::queue<Node *> visitingNodes;
      Node* preNode = nullptr;
      visitingNodes.push(root);
      int layerSize = 0;
      while (!visitingNodes.empty()) {
        layerSize = visitingNodes.size();
        preNode = nullptr;
        for (int i = 0; i < layerSize; ++i) {
          Node* visitNode = visitingNodes.front();
          visitingNodes.pop();
          if (nullptr != preNode) {
            preNode->next = visitNode;
          }
          preNode = visitNode;
          if (visitNode->left != nullptr) {
            visitingNodes.push(visitNode->left);
          }
          if (visitNode->right != nullptr) {
            visitingNodes.push(visitNode->right);
          }
        }
      }
      return root;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(populating_next_right_pointers_in_each_node_ii, demo) {
  Solution solution;
}
