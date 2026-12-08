#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  // for a char c int t, c  + every the substr of CAfter is the substr gather
  bool isSubsequence(string s, string t) {
    const size_t targetSize = t.size();
    const size_t sSize = s.size();
    int i = 0, j = 0;
    bool isFind = false;
    for (; i < sSize; ++i) {
      isFind = false;
      for (; j < targetSize; ++j) {
        if (t[j] == s[i]) {
          isFind = true;
          ++j;
          break;
        }
      }

      if (!isFind) {
        return false;
      }
    }
    return true;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(is_subsequence, demo) {
  Solution solution;
  EXPECT_TRUE(solution.isSubsequence("abc", "ahbgdc"));
  EXPECT_FALSE(solution.isSubsequence("axc", "ahbgdc"));
  EXPECT_TRUE(solution.isSubsequence("", "ahbgdc"));
  EXPECT_FALSE(solution.isSubsequence("abc", ""));
  EXPECT_FALSE(solution.isSubsequence("aaaaaa", "bbaaaa"));
}