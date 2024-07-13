#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<int> survivedRobotsHealths(vector<int> &positions, vector<int> &healths, string directions) {
    // sort robots by position
    std::map<int, size_t> position2Idx;
    for (int i = 0; i < positions.size(); ++i) {
      position2Idx[positions[i]] = i;
    }
    std::stack<int> RHealths;
    for (auto position : position2Idx) {
      auto idx = position.second;
      if ('R' == directions[idx]) {
        RHealths.push(idx);
      } else {
        while (!RHealths.empty()) {
          auto lastRight = RHealths.top();
          if (healths[lastRight] > healths[idx]) {
            healths[lastRight]--;
            healths[idx] = 0;
            break;
          } else if (healths[lastRight] < healths[idx]) {
            RHealths.pop();
            healths[lastRight] = 0;
            healths[idx]--;
          } else {
            healths[lastRight] = 0;
            healths[idx] = 0;
            RHealths.pop();
            break;
          }
        }
      }
    }

    vector<int> res;
    std::copy_if(healths.begin(), healths.end(), std::back_inserter(res), [](int i) {
      return i != 0;
    });
    return res;
  }

};
//leetcode submit region end(Prohibit modification and deletion)


TEST(robot_collisions, demo) {
  Solution solution;
  vector<int> positions = {5, 4, 3, 2, 1};
  vector<int> healths = {1, 2, 3, 4, 5};
  string directions = "RRRRR";
  vector<int> res = solution.survivedRobotsHealths(positions, healths, directions);
  vector<int> expect = {1, 2, 3, 4, 5};
  ASSERT_EQ(res, expect);

  positions = std::vector<int>{3, 5, 2, 6};
  healths = std::vector<int>{10, 10, 15, 12};
  directions = "RLRL";
  res = solution.survivedRobotsHealths(positions, healths, directions);
  expect = std::vector<int>{14};
  ASSERT_EQ(res, expect);

  positions = std::vector<int>{1, 2, 5, 6};
  healths = std::vector<int>{10, 10, 11, 11};
  directions = "RLRL";
  res = solution.survivedRobotsHealths(positions, healths, directions);
  expect = std::vector<int>{};
  ASSERT_EQ(res, expect);
}