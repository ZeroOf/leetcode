#include <all.h>

#include <complex>

// leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  /**
   * 1. if candies are enough, the i th time distribute to the nth people,
   * will get
   * n + (num_people + n) + ... + (i-1)*num_people * + n = (i*n) + (i*(i-1)/2 *
   * numpeople)
   * 2. for total_times distribute, need (1+total_times)*total_times/2 candies
   * so
   */
  vector<int> distributeCandies(int candies, int num_people) {
    int ideal_distribute =  // ideal distribute count
        idealDistributeCount(candies);
    int ideal_turn = ideal_distribute / num_people;
    int last_idx = ideal_distribute % num_people;

    vector res(num_people, 0);
    int idx = 0;
    // before last_idx, every people should be distributed ideal_turn + 1 times
    // follow the rule
    for (; idx < last_idx; ++idx) {
      res[idx] = (ideal_turn + 1) * (idx + 1) +
                 (1 + ideal_turn) * ideal_turn / 2 * num_people;
    }

    // [idx,num_people), every people should be distributed ideal_turn times
    // follow the rule;
    for (; idx < num_people; ++idx) {
      res[idx] = (ideal_turn) * (idx + 1) +
                 (ideal_turn - 1) * ideal_turn / 2 * num_people;
    }

    res[last_idx] += candies - (ideal_distribute + 1) * ideal_distribute / 2;

    return res;
  }

 private:
  /**
   * (n+1)*n / 2 < candies
   * (n+1)*n  < candies * 2
   */
  static constexpr int idealDistributeCount(int y) {
    double a = 1.0;
    double b = 1.0;
    double c = -2.0 * y;               // 计算判别式 delta = b^2 - 4ac
    double delta = b * b - 4 * a * c;  // 如果 delta < 0, 无实根
    if (delta < 0) {
      throw std::runtime_error("No real roots");
    }
    // 计算两个根
    double sqrt_delta = std::sqrt(delta);
    double x1 = (-b + sqrt_delta) / (2 * a);
    double x2 = (-b - sqrt_delta) / (2 * a);
    // 因为 x 必须是非负整数，所以我们选择非负的整数解
    if (x1 >= 0) {
      return static_cast<int>(x1);
    }
    return static_cast<int>(x2);
  }
};
// leetcode submit region end(Prohibit modification and deletion)

TEST(distribute_candies_to_people, demo) {
  Solution solution;
  vector expect{1, 2, 3, 1};
  EXPECT_EQ(solution.distributeCandies(7, 4), expect);

  expect = {5, 2, 3};
  EXPECT_EQ(solution.distributeCandies(10, 3), expect);

  expect = {27, 18, 21, 24};
  EXPECT_EQ(expect, solution.distributeCandies(90, 4));
}
