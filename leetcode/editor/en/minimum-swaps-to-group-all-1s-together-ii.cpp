#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int minSwaps(vector<int> &nums) {
    int countOf1 = 0;
    for (int i = 0; i < nums.size(); ++i) {
      if (nums[i]) {
        ++countOf1;
      }
    }
    if (countOf1 == 0) {
      return 0;
    }
    int countOf0 = 0;
    int minCountOf0 = nums.size();
    for (int i = 0; i < nums.size(); ++i) {
      if (i < countOf1) {
        if (!nums[i]) {
          ++countOf0;
        }
        continue;
      }
      countOf0 -= nums[i] - nums[i - countOf1];
      minCountOf0 = std::min(countOf0, minCountOf0);
    }
    for (int i = 0; i < countOf1; ++i) {
      countOf0 -= nums[i] - nums[nums.size() + i - countOf1];
      minCountOf0 = std::min(countOf0, minCountOf0);
    }
    return minCountOf0;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(minimum_swaps_to_group_all_1s_together_ii, demo) {
  Solution solution;
  vector<int> nums{1, 0, 1, 0, 1};
  EXPECT_EQ(solution.minSwaps(nums), 1);

  vector<int> nums2{0, 0, 0, 1, 0};
  EXPECT_EQ(solution.minSwaps(nums2), 0);

  vector<int> nums3{1, 1, 0, 0, 1};
  EXPECT_EQ(solution.minSwaps(nums3), 0);

  vector<int> nums4{1, 0, 1, 0, 1, 0, 0, 1, 1, 0, 1};
  EXPECT_EQ(solution.minSwaps(nums4), 2);
}