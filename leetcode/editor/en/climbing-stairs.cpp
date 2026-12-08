#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int climbStairs(int n) {
    switch (n) {
      case 0:
      case 1:return 1;
      default:return climbStairs(n - 1) + climbStairs(n - 2);
    }
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(climbing_stairs, demo) {
  Solution solution;
  EXPECT_EQ(solution.climbStairs(2), 2);
}