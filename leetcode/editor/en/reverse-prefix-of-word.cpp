#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  string reversePrefix(string word, char ch) {
    int targetIdx = word.find_first_of(ch);
    if (string::npos == targetIdx) {
      return word;
    }
    int i = 0;
    while (i < targetIdx) {
      std::swap(word[i++], word[targetIdx--]);
    }
    return word;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(reverse_prefix_of_word, demo) {
  Solution solution;
  EXPECT_EQ("dcbaefd", solution.reversePrefix("abcdefd", 'd'));
  EXPECT_EQ("zxyxxe", solution.reversePrefix("xyxzxe", 'z'));
  EXPECT_EQ("h", solution.reversePrefix("h", 'h'));
  EXPECT_EQ("abcd", solution.reversePrefix("abcd", 'z'));
  EXPECT_EQ("abcd", solution.reversePrefix("abcd", 'a'));
  EXPECT_EQ("a", solution.reversePrefix("a", 'a'));
  EXPECT_EQ("a", solution.reversePrefix("a", 'b'));
}