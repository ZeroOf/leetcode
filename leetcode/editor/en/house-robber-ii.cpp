#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    /* 2 situation
     *    1. rob first but pardon last
     *    2. pardon first
     */
    int rob(vector<int>&nums) {
      if (nums.size() <= 3) {
        return *std::max_element(nums.begin(), nums.end());
      }

      return std::max(rob(std::span(nums.begin(), nums.size() - 1)), rob(std::span(nums.begin() + 1, nums.size() - 1)));
    }

  private:
    int rob(std::span<int> nums) {
      std::vector<int> money(nums.size(), 0);
      money[0] = nums[0];
      money[1] = std::max(nums[0], nums[1]);
      for (int i = 2; i < nums.size(); ++i) {
        if (nums[i] + money[i - 2] > money[i - 1]) {
          money[i] = nums[i] + money[i - 2];
        }
        else {
          money[i] = money[i-1];
        }
      }
      return money[nums.size()-1];
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(house_robber_ii, demo) {
  Solution solution;
  vector<int> nums = {1,2,3,1};
  EXPECT_EQ(solution.rob(nums), 4);
  nums = vector<int>{2,7,9,3,1};
  EXPECT_EQ(solution.rob(nums), 11);
  nums = vector<int>{2,3,2};
  EXPECT_EQ(solution.rob(nums), 3);
  nums = vector<int>{1,2,3};
  EXPECT_EQ(solution.rob(nums), 3);
}
