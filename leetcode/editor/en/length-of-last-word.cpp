#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int lengthOfLastWord(string s) {
    const size_t length = s.size();
    bool visitSpace = true;
    int res = 0;
    for (int i = length - 1; i >= 0; --i) {
      if (s[i] == ' ') {
        if (visitSpace) {
          continue;
        }
        return res;
      }
      visitSpace = false;
      ++res;
    }
    return res;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(length_of_last_word, demo) {
  Solution solution;
  EXPECT_EQ(solution.lengthOfLastWord("Hello World"), 5);
  EXPECT_EQ(solution.lengthOfLastWord("   fly me   to   the moon  "), 4);
  EXPECT_EQ(solution.lengthOfLastWord("luffy is still joyboy"), 6);
  EXPECT_EQ(solution.lengthOfLastWord("a"), 1);
  EXPECT_EQ(solution.lengthOfLastWord("aa"), 2);
  EXPECT_EQ(solution.lengthOfLastWord("aaa"), 3);
  EXPECT_EQ(solution.lengthOfLastWord("aaa "), 3);
  EXPECT_EQ(solution.lengthOfLastWord("aaa   "), 3);
  EXPECT_EQ(solution.lengthOfLastWord(" aaa"), 3);
  EXPECT_EQ(solution.lengthOfLastWord("  aaa"), 3);
  EXPECT_EQ(solution.lengthOfLastWord("   aaa"), 3);
  EXPECT_EQ(solution.lengthOfLastWord(" aaa "), 3);
}