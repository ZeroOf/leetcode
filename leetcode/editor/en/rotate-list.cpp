#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
  public:
    ListNode* rotateRight(ListNode* head, int k) {
      if (nullptr == head || nullptr == head->next) {
        return head;
      }


      ListNode *pCur = head, *pNext = head->next, *pTmp = nullptr;
      while (pNext != nullptr) {
        pTmp = pNext->next;
        pNext->next = pCur;
        pCur = pNext;
        pNext = pTmp;
      }
      return pCur;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(rotate_list, demo) {
  Solution solution;

  ListNode* pHead = CreateList({1, 2, 3, 4, 5});
}
