#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    int lengthOfLongestSubstring(string s) {
      std::unordered_map<char, int> charPosition;

      // substr is [start, i]
      int start = 0, max = 0;
      for (int i = 0; i < s.size(); ++i) {
        if (!charPosition.contains(s[i])) {
          charPosition[s[i]] = i;
          max = std::max(i - start + 1, max);
        }
        else {
          if (int&currCharPos = charPosition[s[i]]; currCharPos < start) {
            currCharPos = i;
            max = std::max(i - start + 1, max);
          }
          else {
            start = currCharPos + 1;
            currCharPos = i;
          }
        }
      }
      return max;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(longest_substring_without_repeating_characters, demo) {
  Solution solution;
  EXPECT_EQ(solution.lengthOfLongestSubstring("abcabcbb"), 3);
  EXPECT_EQ(solution.lengthOfLongestSubstring("bbbbb"), 1);
  EXPECT_EQ(solution.lengthOfLongestSubstring("pwwkew"), 3);
  EXPECT_EQ(solution.lengthOfLongestSubstring("abcab1cbb"), 4);
  EXPECT_EQ(solution.lengthOfLongestSubstring("abcab+1cbb"), 5);
  EXPECT_EQ(solution.lengthOfLongestSubstring(" "), 1);
}
