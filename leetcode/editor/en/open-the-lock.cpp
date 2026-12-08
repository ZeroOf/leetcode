#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    int openLock(vector<string>&deadends, string target) {
      const int iTarget = stoi(target);
      std::bitset<10000> visited;

      int curDeadEnd = 0;
      for (const std::string&deadEnd : deadends) {
        curDeadEnd = stoi(deadEnd);
        if (curDeadEnd == 0 || curDeadEnd == iTarget) {
          return -1;
        }
        visited[stoi(deadEnd)] = true;
      }
      std::queue<int> num4NextVisit;
      num4NextVisit.push(0);

      int curNum = 0;
      int nextNum = 0;
      int curLayerSize = 0;
      int visitingBit = 1;
      int step = -1;
      while (!num4NextVisit.empty()) {
        ++step;
        curLayerSize = num4NextVisit.size();
        for (int i = 0; i < curLayerSize; ++i) {
          curNum = num4NextVisit.front();
          num4NextVisit.pop();
          if (curNum == iTarget) {
            return step;
          }
          visitingBit = 1;
          for (int j = 0; j < 4; ++j) {
            int optNum = curNum % (visitingBit * 10) / (visitingBit);
            if (optNum == 0) {
              nextNum = curNum - optNum * visitingBit + visitingBit * 9;
              Visit(visited, num4NextVisit, nextNum);

              nextNum = curNum - optNum * visitingBit + visitingBit;
              Visit(visited, num4NextVisit, nextNum);
            }
            else if (optNum == 9) {
              nextNum = curNum - optNum * visitingBit;
              Visit(visited, num4NextVisit, nextNum);
              nextNum = curNum - optNum * visitingBit + visitingBit * 8;
              Visit(visited, num4NextVisit, nextNum);
            }
            else {
              nextNum = curNum - visitingBit;
              Visit(visited, num4NextVisit, nextNum);
              nextNum = curNum + visitingBit;
              Visit(visited, num4NextVisit, nextNum);
            }
            visitingBit *= 10;
          }
        }
      }
      return -1;
    }

  private :
    static void Visit(std::bitset<10000>&visited, std::queue<int>&num4NextVisit, const int nextNum) noexcept {
      if (!visited[nextNum]) {
        visited[nextNum] = true;
        num4NextVisit.push(nextNum);
      }
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(open_the_lock, demo) {
  Solution solution;
  std::vector<std::string> deadends = {"0201", "0101", "0102", "1212", "2002"};
  EXPECT_EQ(solution.openLock(deadends, "0202"), 6);

  deadends = {"8888"};
  EXPECT_EQ(solution.openLock(deadends, "0009"), 1);

  deadends = {"8887", "8889", "8878", "8898", "8788", "8988", "7888", "9888"};
  EXPECT_EQ(solution.openLock(deadends, "8888"), -1);
}
