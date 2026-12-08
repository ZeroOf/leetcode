#include <all.h>

/*查找单入口空闲区域
题目描述
给定一个m x n 的矩阵，由若干字符'X' 和
'O'构成，'X'表示该处已被占据，'O'表示该处空闲，请找到最大的单入口空闲区域。
解释：
空闲区域是由连通的'O'组成的区域，位于边界的'O'可以构成入口，单入口空闲区域即有且
只有一个位于边界的'O'作为入口的由连通的'O'组成的区域。
如果两个元素在水平或垂直方向相邻，则称它们是“连通”的。
输入描述
第一行输入为两个数字，第一个数字为行数m，第二个数字列数n，两个数字以空格分隔
，1 <= m, n <= 200，
剩余各行为矩阵各行元素，元素为'X' 或'O'，各元素间以空格分隔。
输出描述
若有唯一符合要求的最大单入口空闲区域，输出三个数字，第一个数字为入口行坐标（范
围为0~行数-1），第二个数字为入口列坐标（范围为0~列数-
1），第三个数字为区域大小，三个数字以空格分隔；
若有多个符合要求的最大单入口空闲区域，输出一个数字，代表区域的大小；
若没有，输出NUL。*/

class Solution {
 public:
  // true is empty
  int FindMaxAreaOfSingleEntry(std::vector<std::vector<bool>> field) {
    int maxArea = 0;
    int row = field.size();
    int col = field[0].size();

    // first col and last col
    for (int i = 0; i < row; ++i) {
      if (field[i][0]) {
        maxArea = std::max(maxArea, CalculateArea(field, i, 0, row, col));
      }
      if (col != 1 && field[i][col - 1]) {
        maxArea = std::max(maxArea, CalculateArea(field, i, col - 1, row, col));
      }
    }
    // first row and last row without fist and last node
    for (int i = 1; i < col - 1; ++i) {
      if (field[0][i]) {
        maxArea = std::max(maxArea, CalculateArea(field, 0, i, row, col));
      }

      if (row > 1 && field[row - 1][i]) {
        maxArea = std::max(maxArea, CalculateArea(field, row - 1, i, row, col));
      }
    }
    // last col
    return maxArea;
  }

 private:
  static int CalculateArea(std::vector<std::vector<bool>> &field,
                           const int row,
                           const int col,
                           const int maxRow,
                           const int maxCol) {
    if (!field[row][col]) {
      return 0;
    }
    field[row][col] = false;

    std::queue<std::pair<int, int>> visited;
    visited.push({row, col});
    int area = 0;
    bool valid = true; // valid is false return 0 but still fill all empty room
    while (!visited.empty()) {
      auto [curRow, curCol] = visited.front();
      visited.pop();
      if (curRow - 1 >= 0 && field[curRow - 1][curCol]) {
        Visit(visited, field, curRow - 1, curCol, valid, maxRow, maxCol);
      }

      if (curRow + 1 < maxRow && field[curRow + 1][curCol]) {
        Visit(visited, field, curRow + 1, curCol, valid, maxRow, maxCol);
      }

      if (curCol - 1 >= 0 && field[curRow][curCol - 1]) {
        Visit(visited, field, curRow, curCol - 1, valid, maxRow, maxCol);
      }
      if (curCol + 1 < maxCol && field[curRow][curCol + 1]) {
        Visit(visited, field, curRow, curCol + 1, valid, maxRow, maxCol);
      }
      ++area;
    }
    return valid ? area : 0;
  }

  static void Visit(queue<std::pair<int, int>> &visited,
                    vector<std::vector<bool>> &field,
                    const int curRow,
                    const int curCol,
                    bool &valid,
                    const int maxRow,
                    const int maxCol) {
    field[curRow][curCol] = false;
    visited.push({curRow, curCol});
    if (curRow == 0 || curRow == maxRow - 1 || curCol == 0 || curCol == maxCol - 1) {
      valid = false;
    }
  }
};

TEST(find_max_area_of_single_entry, demo) {
  Solution solution;
  std::vector<std::vector<bool>> field = {
      {true, true, true, true},
      {true, false, false, true},
      {true, false, false, true},
      {true, true, true, true},
  };

  EXPECT_EQ(solution.FindMaxAreaOfSingleEntry(field), 0);

  field = std::vector<std::vector<bool>>{
      {true, false, true, true},
      {false, false, false, true},
      {true, false, false, true},
      {true, true, true, true},
  };

  EXPECT_EQ(solution.FindMaxAreaOfSingleEntry(field), 1);


  field = std::vector<std::vector<bool>>{
      {false, true, false, true},
      {false, true, true, false},
      {true, false, false, true},
      {true, true, true, true},
  };

  EXPECT_EQ(solution.FindMaxAreaOfSingleEntry(field), 3);
}