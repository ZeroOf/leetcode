#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int maximalRectangle(vector<vector<char>> &matrix) {
    if (matrix.empty()) {
      return 0;
    }
    const int rowNum = matrix.size();
    const int columnNum = matrix[0].size();
    int left[columnNum], right[columnNum], height[columnNum];
    fill_n(left, columnNum, 0);
    fill_n(right, columnNum, columnNum);
    fill_n(height, columnNum, 0);
    int maxA = 0;
    for (int row = 0; row < rowNum; row++) {
      int cur_left = 0, cur_right = columnNum;
      // compute height (can do this from either side)
      for (int column = 0; column < columnNum; column++) {
        if (matrix[row][column] == '1') {
          height[column]++;
        } else {
          height[column] = 0;
        }
      }
      // compute left (from left to right)
      for (int column = 0; column < columnNum; column++) {
        if (matrix[row][column] == '1') {
          left[column] = max(left[column], cur_left);
        } else {
          left[column] = 0;
          cur_left = column + 1;
        }
      }
      // compute right (from right to left)
      for (int column = columnNum - 1; column >= 0; column--) {
        if (matrix[row][column] == '1') {
          right[column] = min(right[column], cur_right);
        } else {
          right[column] = columnNum;
          cur_right = column;
        }
      }
      // compute the area of rectangle (can do this from either side)
      for (int column = 0; column < columnNum; column++) {
        maxA = max(maxA, (right[column] - left[column]) * height[column]);
      }
    }
    return maxA;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(maximal_rectangle, demo) {
  Solution solution;
  vector<vector<char>> input{
      {'1', '0', '1', '0', '0'},
      {'1', '0', '1', '0', '1'},
      {'1', '1', '1', '1', '1'},
      {'1', '1', '0', '1', '0'}
  };
  EXPECT_EQ(solution.maximalRectangle(input), 5);
}