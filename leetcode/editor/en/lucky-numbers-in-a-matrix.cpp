#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<int> luckyNumbers(vector<vector<int>> &matrix) {
    const auto rowNum = matrix.size();
    const auto columnNum = matrix[0].size();

    int maxOfRowMin = 0;
    for (const auto &row : matrix) {
      int minInCurrRow = INT_MAX;
      for (auto nodeInRow : row) {
        if (nodeInRow < minInCurrRow) {
          minInCurrRow = nodeInRow;
        }
      }
      if (minInCurrRow > maxOfRowMin) {
        maxOfRowMin = minInCurrRow;
      }
    }

    int minOfColumnMax = INT_MAX;
    for (int column = 0; column < columnNum; ++column) {
      int maxInCurrColumn = 0;
      for (int row = 0; row < rowNum; ++row) {
        if (matrix[row][column] > maxInCurrColumn) {
          maxInCurrColumn = matrix[row][column];
        }
      }
      if (maxInCurrColumn < minOfColumnMax) {
        minOfColumnMax = maxInCurrColumn;
      }
    }
    if (maxOfRowMin == minOfColumnMax) {
      return vector<int>{maxOfRowMin};
    }
    return vector<int>();
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(lucky_numbers_in_a_matrix, demo) {
  Solution solution;

  vector<vector<int>> matrix = {
      {3, 7, 8},
      {9, 11, 13},
      {15, 16, 17}
  };
  vector<int> expect = {15};
  EXPECT_EQ(solution.luckyNumbers(matrix), expect);

  matrix = vector<vector<int>>{
      {1, 10, 4, 2},
      {9, 3, 8, 7},
      {15, 16, 17, 12}
  };

  expect = vector<int>{12};
  EXPECT_EQ(solution.luckyNumbers(matrix), expect);

  matrix = vector<vector<int>>{
      {7, 8},
      {1, 2}
  };
  expect = vector<int>{7};
  EXPECT_EQ(solution.luckyNumbers(matrix), expect);
}