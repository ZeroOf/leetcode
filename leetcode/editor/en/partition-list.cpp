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
    ListNode* partition(ListNode* head, int x) {
      ListNode less_dummy(0); // Dummy head for nodes less than x
      ListNode greater_dummy(0); // Dummy head for nodes greater than or equal to x
      ListNode* less_head = &less_dummy;
      ListNode* greater_head = &greater_dummy;

      while (head) {
        if (head->val < x) {
          less_head->next = head;
          less_head = less_head->next;
        }
        else {
          greater_head->next = head;
          greater_head = greater_head->next;
        }
        head = head->next;
      }

      // Connect the two partitions
      less_head->next = greater_dummy.next;
      greater_head->next = nullptr;

      return less_dummy.next;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(partition_list, demo) {
  Solution solution;
  auto pHead = CreateList({1, 4, 3, 2, 5, 2});
  auto result = solution.partition(pHead, 3);
  while (nullptr != result) {
    std::cout << result->val << "\t";
    result = result->next;
  }
  std::cout << std::endl;
}
