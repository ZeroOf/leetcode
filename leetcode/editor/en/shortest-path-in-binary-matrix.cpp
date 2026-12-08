#include <all.h>
#include <chrono>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    int shortestPathBinaryMatrix(vector<vector<int>>&grid) {
      int maxIdx = grid.size() - 1;
      if (grid[0][0] == 1 || grid[maxIdx][maxIdx] == 1) {
        return -1;
      }
      int step = 0;
      std::queue<std::pair<int, int>> pendingVisitedLayer;
      pendingVisitedLayer.push({0, 0});
      int currSize = 0;
      while (!pendingVisitedLayer.empty()) {
        ++step;
        currSize = pendingVisitedLayer.size();
        for (int i = 0; i < currSize; ++i) {
          const auto [curRow, curCol] = pendingVisitedLayer.front();
          pendingVisitedLayer.pop();

          if (curRow == maxIdx && curCol == maxIdx) {
            return step;
          }
          for (auto [rowChange, colChange] : dirs_) {
            const int nextRow = curRow + rowChange;
            const int nextCol = curCol + colChange;
            if (nextRow < 0 || nextRow > maxIdx || nextCol < 0 || nextCol > maxIdx || grid[nextRow][nextCol] == 1) {
              continue;
            }
            grid[nextRow][nextCol] = 1;
            pendingVisitedLayer.push({nextRow, nextCol});
          }
        }
      }
      return -1;
    }

  private:
    static constexpr std::array<std::pair<int, int>, 8> dirs_{
      {
        {1, 1}, {1, 0}, {0, 1}, {-1, 1},
        {-1, 0}, {-1, -1}, {0, -1}, {1, -1}
      }
    };
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(shortest_path_in_binary_matrix, demo) {
  Solution solution;
  vector<vector<int>> grid = {
    {0, 0, 0},
    {1, 1, 0},
    {1, 1, 0}
  };
  EXPECT_EQ(solution.shortestPathBinaryMatrix(grid), 4);

  grid = vector<vector<int>>{
    {0, 1},
    {1, 0}
  };

  EXPECT_EQ(solution.shortestPathBinaryMatrix(grid), 2);

  grid = {
    {1, 0, 0},
    {1, 1, 0},
    {1, 1, 0}
  };
  EXPECT_EQ(solution.shortestPathBinaryMatrix(grid), -1);

  grid = {
    {0, 1, 0, 0, 1, 1, 0},
    {1, 0, 0, 0, 0, 0, 0},
    {1, 0, 0, 1, 1, 1, 1},
    {0, 1, 0, 0, 0, 0, 0},
    {1, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 1, 0, 0, 0},
    {1, 0, 1, 0, 0, 1, 0}
  };

  EXPECT_EQ(solution.shortestPathBinaryMatrix(grid), 7);

  grid = {
    {0, 1, 1, 0, 0, 0},
    {0, 1, 0, 1, 1, 0},
    {0, 1, 1, 0, 1, 0},
    {0, 0, 0, 1, 1, 0},
    {1, 1, 1, 1, 1, 0},
    {1, 1, 1, 1, 1, 0}
  };
  EXPECT_EQ(solution.shortestPathBinaryMatrix(grid), 14);
};
