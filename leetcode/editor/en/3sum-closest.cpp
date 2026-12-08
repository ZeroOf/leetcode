#include <all.h>

namespace three_sum_closest {
// leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int threeSumClosest(vector<int>& nums, int target) {
    ranges::sort(nums);
    const int count = nums.size();
    int i = 0, j = 1, k = nums.size() - 1;

    int res = target;
    vector<int>::iterator equel_greater = nums.end();
    for (; i < count - 2; ++i) {
      if (i > 0 && nums[i - 1] == nums[i]) [[unlikely]] {
        continue;
      }
      for (j = i + 1; j < k; ++j) {
        res = target - nums[i] - nums[j];

        if (count == k) [[unlikely]] {
          equel_greater = lower_bound(nums.begin() + j, nums.end(), res);
        } else {
          equel_greater =
              lower_bound(nums.begin() + j, nums.begin() + k + 1, res);
        }
        if (nums.end() == equel_greater) {
          break;
        }
      }
    }

    return 0;
  }
};
// leetcode submit region end(Prohibit modification and deletion)
}  // namespace three_sum_closest

TEST(threeSumClosest, demo) {
  three_sum_closest::Solution s;
  vector<int> nums = {-1, 2, 1, -4};
  EXPECT_EQ(s.threeSumClosest(nums, 1), 2);

  nums = {0, 0, 0};
  EXPECT_EQ(s.threeSumClosest(nums, 1), 0);

  nums = {1, 1, 1};
  EXPECT_EQ(s.threeSumClosest(nums, 2), 3);
}
