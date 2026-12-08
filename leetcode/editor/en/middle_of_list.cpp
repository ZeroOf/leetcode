
#include <all.h>

/*
寻找链表的中间结点
题目描述
给定一个单链表L，请编写程序输出L
中间结点保存的数据。如果有两个中间结点，则输出第二个中间结点保存的数据。
例如：给定L 为1→7→5，则输出应该为7；给定L 为1→2→3→4，则输出应该为3。
输入描述
每个输入包含1 个测试用例。每个测试用例第1
行给出链表首结点的地址、结点总个数正整数N (≤105)。结点的地址是5
位非负整数，NULL 地址用
−1 表示。
接下来有N 行，每行格式为：
Address Data Next
其中Address 是结点地址，Data 是该结点保存的整数数据(0 ≤ Data ≤ 108)，Next
是下一结点的地址。
输出描述
对每个测试用例，在一行中输出L
中间结点保存的数据。如果有两个中间结点，则输出第二个中间结点保存的数据。
*/

class Solution {
 public:
  int GetValueOfMiddle(ListNode *head) {
    const ListNode *pSlow = head, *pQuick = head->next;
    while (pQuick != nullptr) {
      pQuick = pQuick->next;
      pSlow = pSlow->next;
      if (pQuick != nullptr) {
        pQuick = pQuick->next;
      }
    }
    return pSlow->val;
  }
};

TEST(middle_of_list, demo) {
  Solution s;
  auto pHead = CreateList({1, 2, 3, 4, 5});
  EXPECT_EQ(s.GetValueOfMiddle(pHead), 3);

  pHead = CreateList({1, 7, 5});
  EXPECT_EQ(s.GetValueOfMiddle(pHead), 7);

  pHead = CreateList({1});
  EXPECT_EQ(s.GetValueOfMiddle(pHead), 1);

  pHead = CreateList({1, 2});
  EXPECT_EQ(s.GetValueOfMiddle(pHead), 2);

  pHead = CreateList({1, 2, 3, 4, 5, 6});
  EXPECT_EQ(s.GetValueOfMiddle(pHead), 4);
}