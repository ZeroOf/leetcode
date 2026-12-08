#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<vector<int>> spiralMatrixIII(int rows, int cols, int rStart, int cStart) {
    static constexpr std::array<std::pair<int, int>, 4> dir{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};
    vector<vector<int>> traversed;
    traversed.reserve(rows * cols);

    for (int step = 1, direction = 0; traversed.size() < rows * cols;) {
      for (int i = 0; i < 2; ++i) {
        for (int j = 0; j < step; ++j) {
          if (rStart >= 0 && rStart < rows && cStart >= 0 && cStart < cols) {
            traversed.push_back({rStart, cStart});
          }

          rStart += dir[direction].first;
          cStart += dir[direction].second;
        }
        direction = (direction + 1) % 4;
      }
      ++step;
    }
    return traversed;
  }

};
//leetcode submit region end(Prohibit modification and deletion)


TEST(spiral_matrix_iii, demo) {
  Solution solution;
  vector<vector<int>> ret;

  ret = solution.spiralMatrixIII(1, 4, 0, 0);
  vector<vector<int>> expect{
      {0, 0},
      {0, 1},
      {0, 2},
      {0, 3},
  };
  EXPECT_EQ(ret, expect);

}