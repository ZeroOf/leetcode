#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<vector<int>> restoreMatrix(vector<int> &rowSum, vector<int> &colSum) {
    const auto rowNum = rowSum.size();
    const auto columnNum = colSum.size();
    std::vector<std::vector<int>> res(rowNum, std::vector<int>(columnNum, 0));
    for (int row = 0; row < rowNum; ++row) {
      for (int col = 0; col < columnNum; ++col) {
        res[row][col] = std::min(rowSum[row], colSum[col]);
        rowSum[row] -= res[row][col];
        colSum[col] -= res[row][col];
      }
    }
    return res;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(find_valid_matrix_given_row_and_column_sums, demo) {
  Solution solution;
  std::vector<int> rowSum{3, 8};
  std::vector<int> colSum{4, 7};

  auto res = solution.restoreMatrix(rowSum, colSum);
  std::vector<vector<int>> expect = {{3, 0}, {1, 7}};
  EXPECT_EQ(res, expect);
}