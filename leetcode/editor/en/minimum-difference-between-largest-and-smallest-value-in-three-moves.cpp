#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int minDifference(vector<int> &nums) {
    if (nums.size() <= 4) {
      return 0;
    }
    std::sort(nums.begin(), nums.end());
    int min = INT_MAX;
    for (int i = 0; i < 4; ++i) {
      min = std::min(*(nums.end() - 4 + i) - *(nums.begin() + i), min);
    }
    return min;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(minimum_difference_between_largest_and_smallest_value_in_three_moves, demo) {
  Solution solution;
  std::vector<int> input = {1, 2, 3, 4, 5, 6, 7};
  EXPECT_EQ(solution.minDifference(input), 3);
  input = {1, 5, 0, 10, 14};
  EXPECT_EQ(solution.minDifference(input), 1);
}