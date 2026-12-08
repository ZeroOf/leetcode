#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  // n-1 -> n-1  -> n-1 -> n-2 -> 1 -> n-3
  vector<vector<int>> generateMatrix(int n) {
    vector<vector<int>> res(n, vector<int>(n, -1));
    res[0][0] = 1;
    if (1 == n) {
      return res;
    }
    // 4个方向一个循环,
    static constexpr std::array<std::array<int, 2>, 4> dir{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
    static constexpr std::array<int, 4> costOfChangeDir{0, 1, 0, 1};
    int row = 0, col = -1, count = 1;
    while (n > 0) {
      for (int i = 0; i < 4; ++i) {
        n -= costOfChangeDir[i];
        for (int j = 0; j < n; ++j) {
          row += dir[i][0];
          col += dir[i][1];
          res[row][col] = count++;
        }
      }
    }
    return res;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(spiral_matrix_ii, demo) {
  Solution solution;

  std::vector<vector<int>> output{{1, 2, 3}, {8, 9, 4}, {7, 6, 5}};
  EXPECT_EQ(solution.generateMatrix(3), output);
  output = std::vector<vector<int>>{{1, 2, 3, 4}, {12, 13, 14, 5}, {11, 16, 15, 6}, {10, 9, 8, 7}};
  EXPECT_EQ(solution.generateMatrix(4), output);

  output = std::vector<vector<int>>{{1}};
  EXPECT_EQ(solution.generateMatrix(1), output);
  output = std::vector<vector<int>>{{1, 2}, {4, 3}};
  EXPECT_EQ(solution.generateMatrix(2), output);
}