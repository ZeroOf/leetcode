#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)

class Solution {
 public:
  ListNode *mergeNodes(ListNode *head) {
    head = head->next;
    ListNode *pCur = head;
    ListNode *pPre = pCur;
    while (pCur->next) {
      if (pCur->next->val == 0) {
        pPre = pCur;
        pCur = pCur->next;
        continue;
      }
      pCur->val += pCur->next->val;
      pCur->next = pCur->next->next;
    }
    pPre->next = nullptr;
    return head;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(merge_nodes_in_between_zeros, demo) {
  Solution solution;
  vector<int> input{0, 3, 1, 0, 4, 5, 2, 0};
  auto pHead = CreateList(input);
  auto pExpect = CreateList({4, 11});
  EXPECT_EQ(*solution.mergeNodes(pHead), *pExpect);

  pHead = CreateList({0, 1, 0});
  pExpect = CreateList({1});
  EXPECT_EQ(*solution.mergeNodes(pHead), *pExpect);
}