#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int passThePillow(int n, int time) {
    int left = time % (n - 1);
    int turn = time / (n - 1);
    bool isFromRight = turn % 2;
    if (isFromRight) {
      return n - left;
    } else {
      return 1 + left;
    }
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(pass_the_pillow, demo) {
  Solution solution;
  EXPECT_EQ(solution.passThePillow(4, 5), 2);
  EXPECT_EQ(solution.passThePillow(3, 2), 3);
}