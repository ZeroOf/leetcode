#include <all.h>

namespace CheckIfArrayIsGood {

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  bool isGood(vector<int>& nums) {
    const int n = nums.size();
    vector count(n, 0);
    for (const auto num : nums) {
      if (num >= n ) {
        return false;
      }

      if (num  < n - 1 && count[num] > 0) {
        return false;
      }

      if (num == n - 1 && count[num] > 1) {
        return false;
      }

      ++count[num];
    }
    return true;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


}

TEST(CheckIfArrayIsGood, demo) {
  CheckIfArrayIsGood::Solution s;
  vector nums = {1,2,3, 3};
  EXPECT_TRUE(s.isGood(nums));
  nums = {2,1,3};
  EXPECT_FALSE(s.isGood(nums));
  nums = {5,4,3,2,1};
  EXPECT_TRUE(s.isGood(nums));
}