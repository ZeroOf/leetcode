#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    bool validateStackSequences(vector<int>&pushed, vector<int>&popped) {
      std::stack<int> stack;
      int popIdx = 0;
      for (const int&v : pushed) {
        stack.push(v);
        while (!stack.empty() && stack.top() == popped[popIdx]) {
          stack.pop();
          ++popIdx;
        }
      }
      return stack.empty();
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(validate_stack_sequences, demo) {
  Solution solution;
  vector<int> pushed = {1, 2, 3, 4, 5};
  vector<int> popped = {4, 5, 3, 2, 1};
  ASSERT_TRUE(solution.validateStackSequences(pushed, popped));

  pushed = std::vector<int>{1, 2, 3, 4, 5};
  popped = std::vector<int>{4, 3, 5, 1, 2};
  ASSERT_FALSE(solution.validateStackSequences(pushed, popped));
}
