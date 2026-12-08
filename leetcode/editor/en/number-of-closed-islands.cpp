#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    int closedIsland(vector<vector<int>>&grid) {
      const int row = grid.size();
      const int col = grid[0].size();
      int res = 0;
      for (int i = 0; i < row; ++i) {
        for (int j = 0; j < col; ++j) {
          if (grid[i][j] == 0 && checkClosed(grid, i, j, row, col)) {
            ++res;
          }
        }
      }
      return res;
    }

  private:
    static constexpr bool IsEdge(const int i, const int j, const int row, const int col) {
      return i == 0 || i == row - 1 || j == 0 || j == col - 1;
    }
    static constexpr bool IsValidNode(const int i, const int j, const int row, const int col) {
      return i >= 0 && i < row && j >= 0 && j < col;
    }
    bool checkClosed(std::vector<std::vector<int>>&grid, int i, int j, const int row, const int col) {
      static thread_local std::queue<std::pair<int, int>> visitingNode;
      bool isClosed = true;
      visitingNode.push({i, j});
      while (!visitingNode.empty()) {
        auto [curRow, curCol] = visitingNode.front();
        visitingNode.pop();
        grid[curRow][curCol] = 1;

        if (IsEdge(curRow, curCol, row, col)) {
          isClosed = false;
        }
        for (const auto&[rowChange, colChange] : dirs_) {
          const int nextRow = curRow + rowChange;
          const int nextCol = curCol + colChange;
          if (!IsValidNode(nextRow, nextCol, row, col)) {
            continue;
          }

          if (grid[nextRow][nextCol] == 1) {
            continue;
          }

          visitingNode.push({nextRow, nextCol});
        }
      }
      return isClosed;
    }
    static constexpr std::array<std::pair<int, int>, 4> dirs_{{{1, 0}, {0, 1}, {-1, 0}, {0, -1}}};
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(number_of_closed_islands, demo) {
  Solution solution;
  vector<vector<int>> grid = {
    {1, 1, 1, 1, 1, 1, 1, 0},
    {1, 0, 0, 0, 0, 1, 1, 0},
    {1, 0, 1, 0, 1, 1, 1, 0},
    {1, 0, 0, 0, 0, 1, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 0}
  };

  EXPECT_EQ(solution.closedIsland(grid), 2);

  grid = {
    {0, 0, 1, 0, 0},
    {0, 1, 0, 1, 0},
    {0, 1, 1, 1, 0}
  };

  EXPECT_EQ(solution.closedIsland(grid), 1);

  grid = {
    {1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 1},
    {1, 0, 1, 1, 1, 0, 1},
    {1, 0, 1, 0, 1, 0, 1},
    {1, 0, 1, 1, 1, 0, 1},
    {1, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1}
  };
  EXPECT_EQ(solution.closedIsland(grid), 2);
}
