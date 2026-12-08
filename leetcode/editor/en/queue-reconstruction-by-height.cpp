#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    vector<vector<int>> reconstructQueue(vector<vector<int>>&people) {
      std::sort(people.begin(),
                people.end(),
                [](const std::vector<int>&lhs, const std::vector<int>&rhs) {
                  return lhs[0] > rhs[0] || lhs[0] == rhs[0] && lhs[1] < rhs[1];
                });
      const int peopleNum = people.size();
      for (int i = 0; i < peopleNum; ++i) {
        // all people higher than ith people are before
        if (people[i][1] == i) {
          continue;
        }
        // move people from people[i][1] to [i-1]
        for (int j = i; j > people[j][1]; --j) {
          swap(people[j], people[j - 1]);
        }
      }
      return people;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(queue_reconstruction_by_height, demo) {
  Solution solution;
  vector<vector<int>> people = {{7, 0}, {4, 4}, {7, 1}, {5, 0}, {6, 1}, {5, 2}};
  vector<vector<int>> expected = {{5, 0}, {7, 0}, {5, 2}, {6, 1}, {4, 4}, {7, 1}};
  EXPECT_EQ(solution.reconstructQueue(people), expected);

  people = vector<vector<int>>{{6, 0}, {5, 0}, {4, 0}, {3, 2}, {2, 2}, {1, 4}};
  expected = vector<vector<int>>{{4, 0}, {5, 0}, {2, 2}, {3, 2}, {1, 4}, {6, 0}};
  EXPECT_EQ(solution.reconstructQueue(people), expected);
}
