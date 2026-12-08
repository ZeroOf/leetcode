#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  // can find a set of numbers which sum is half of all number
  bool canPartition(vector<int> &nums) {
    int sum = 0;
    int max = 0;
    for (int i = 0; i < nums.size(); ++i) {
      if (nums[i] > max) {
        max = nums[i];
      }
      sum += nums[i];
    }

    if (sum % 2) {
      return false;
    }

    sum /= 2;
    if (max > sum) {
      return false;
    }

    // dp[i][j] represent if any of first i nums can get a sum as j
    std::vector<vector<bool>> dp(nums.size() + 1, vector<bool>(sum + 1, false));
    dp[0][0] = true;
    for (int i = 1; i <= nums.size(); ++i) {
      for (int j = 0; j <= sum; ++j) {
        dp[i][j] = j >= nums[i - 1] && dp[i - 1][j - nums[i - 1]] // nums before i can achieve the sum of j-num[i]
                   || dp[i - 1][j]; // nums before i can achieve j
      }
    }

    return dp[nums.size()][sum];
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(partition_equal_subset_sum, demo) {
  Solution solution;

  vector<int> nums = {1, 5, 11, 5};
  EXPECT_TRUE(solution.canPartition(nums));

  nums = {1, 2, 3, 5};
  EXPECT_FALSE(solution.canPartition(nums));
}