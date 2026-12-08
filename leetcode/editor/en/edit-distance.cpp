#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  //
  int minDistance(string word1, string word2) {
    int length1 = word1.size(), length2 = word2.size();
    // dp[i][j] means from word1[i] to word2[j] need dp[i][j] step
    std::vector<std::vector<int>> dp(length1 + 1, vector<int>(length2 + 1, 0));
    for (int i = 1; i <= length1; ++i) {
      dp[i][0] = i;
    }
    for (int i = 1; i <= length2; ++i) {
      dp[0][i] = i;
    }

    for (int i = 1; i <= length1; ++i) {
      for (int j = 1; j <= length2; ++j) {
        if (word1[i - 1] == word2[j - 1]) {
          dp[i][j] = dp[i - 1][j - 1];
          continue;
        }

        dp[i][j] = 1 + std::min({dp[i][j - 1], // insert
                                 dp[i - 1][j], // delete
                                 dp[i - 1][j - 1]}); // replace
      }
    }
    return dp[length1][length2];
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(edit_distance, demo) {
  Solution solution;
  EXPECT_EQ(solution.minDistance("horse", "ros"), 3);

  EXPECT_EQ(solution.minDistance("intention", "execution"), 5);
}