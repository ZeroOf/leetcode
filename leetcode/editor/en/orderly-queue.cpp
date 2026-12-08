#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    string orderlyQueue(string s, int k) {
      if (k == 1) {
        return Move1(s);
      }
      return Reconstruct(s);
    }

  private:
    string Move1(string&s) {
      string min = s;
      string newS = s;
      for (int i = 1; i < s.size(); ++i) {
        if (min[0] < s[i]) {
          continue;
        }
        newS = s.substr(i) + s.substr(0, i);
        min = std::min(min, newS);
      }
      return min;
    }
    string Reconstruct(string&s) {
      std::sort(s.begin(), s.end());
      return s;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(orderly_queue, demo) {
  Solution solution;
  EXPECT_EQ(solution.orderlyQueue("cba", 1), "acb");
  EXPECT_EQ(solution.orderlyQueue("baaca", 3), "aaabc");
  EXPECT_EQ(solution.orderlyQueue("baaca", 1), "aacab");
}
