#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int minOperations(vector<string> &logs) {
    static constexpr string_view up("../");
    static constexpr string_view stay("./");
    int depth = 0;
    for (const auto &op : logs) {
      if (up == op) {
        if (depth > 0) {
          depth--;
        }
        continue;
      }

      if (stay == op) {
        continue;
      }

      depth++;
    }
    return depth;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(crawler_log_folder, demo) {
  Solution solution;
  vector<string> logs{"d1/", "d2/", "../", "d21/", "./"};
  ASSERT_EQ(solution.minOperations(logs), 2);

  vector<string> logs2{"d1/", "d2/", "./", "d3/", "../", "d31/"};
  ASSERT_EQ(solution.minOperations(logs2), 3);

  vector<string> logs3{"d1/", "../", "../", "../"};
  ASSERT_EQ(solution.minOperations(logs3), 0);
}