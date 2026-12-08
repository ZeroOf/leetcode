#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    int findTargetSumWays(vector<int>&nums, int target) {
      int wayCount = 0;
      findTargetSumWays(nums, target, 0, 0, wayCount);
      return wayCount;
    }

  private:
    static void findTargetSumWays(const vector<int>&nums,
                                  const int target,
                                  const int nextIdx,
                                  const int curRes,
                                  int&wayCount) noexcept {
      if (nextIdx == nums.size()) {
        if (curRes == target) {
          ++wayCount;
        }
        return;
      }

      findTargetSumWays(nums, target, nextIdx + 1, curRes + nums[nextIdx], wayCount);
      findTargetSumWays(nums, target, nextIdx + 1, curRes - nums[nextIdx], wayCount);
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(target_sum, demo) {
  Solution solution;
  vector<int> nums = {1, 1, 1, 1, 1};
  EXPECT_EQ(solution.findTargetSumWays(nums, 3), 5);
  nums = {1};
  EXPECT_EQ(solution.findTargetSumWays(nums, 1), 1);
}
