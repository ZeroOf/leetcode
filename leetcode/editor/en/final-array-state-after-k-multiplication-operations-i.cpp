#include <all.h>
#include <cmath>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    vector<int> getFinalState(vector<int>&nums, int k, int multiplier) {
      std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
      for (int i = 0; i < nums.size(); ++i) {
        pq.push({nums[i], i});
      }
      std::pair<int, int> cur = {-1, -1};
      for (int i = 0; i < k; ++i) {
        cur = pq.top();
        pq.pop();
        cur.first *= multiplier;
        nums[cur.second] = cur.first;
        pq.push(cur);
      }
      return nums;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(final_array_state_after_k_multiplication_operations_i, demo) {
  Solution solution;
  vector<int> nums = {5, 6, 7};
  int k = 3;
  int multiplier = 2;
  vector<int> result = solution.getFinalState(nums, k, multiplier);
  vector<int> expected = {10, 12, 14};
  ASSERT_EQ(result, expected);

  nums = vector<int>{5, 6, 7};
  k = 3;
  multiplier = 3;
  result = solution.getFinalState(nums, k, multiplier);
  expected = vector<int>{15, 18, 21};
  ASSERT_EQ(result, expected);

  nums = {2, 1, 3, 5, 6};
  expected = {8, 4, 6, 5, 6};
  ASSERT_EQ(expected, solution.getFinalState(nums, 5,2));
}
