#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int numWaterBottles(int numBottles, int numExchange) {
    int res = numBottles;
    while (numBottles >= numExchange) {
      res += numBottles / numExchange;
      numBottles = numBottles / numExchange + numBottles % numExchange;
    }
    return res;
  }


};
//leetcode submit region end(Prohibit modification and deletion)


TEST(water_bottles, demo) {
  Solution solution;
  EXPECT_EQ(solution.numWaterBottles(6, 3), 8);
  EXPECT_EQ(solution.numWaterBottles(9, 3), 13);
}