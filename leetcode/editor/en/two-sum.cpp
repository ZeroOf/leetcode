#include <all.h>

namespace two_sum {
// leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<int> twoSum(vector<int>& nums, int target) {
    map<int, int> v2idx;
    for (int i = 0; i < nums.size(); i++) {
      v2idx[nums[i]] = i;
    }

    auto front = v2idx.cbegin();
    auto back = --v2idx.cend();
    while (front != back) {
      const int sum = front->first + back->first;
      if (target == sum) {
        break;
      }
      if (sum > target) {
        --back;
        continue;
      }
      ++front;
    }

    return vector{front->second, back->second};
  }
};
// leetcode submit region end(Prohibit modification and deletion)

}  // namespace two_sum

TEST(twoSum, demo) {
  two_sum::Solution s;
  vector input = {2, 7, 11, 15};
  vector result = {0, 1};
  EXPECT_EQ(s.twoSum(input, 9), result);
}