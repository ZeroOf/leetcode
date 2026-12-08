#include <all.h>

namespace SeparateTheDigitsInAnArray {

// leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<int> separateDigits(vector<int>& nums) {
    vector<int> ret;
    ret.reserve(nums.size() * 9);
    for (const auto num : nums) {
      vector<int> digits;
      int curNum = num;
      while (curNum > 0) {
        digits.push_back(curNum % 10);
        curNum /= 10;
      }
      for (auto i = digits.rbegin(); i != digits.rend(); ++i) {
        ret.push_back(*i);
      }
    }
    return ret;
  }
};
// leetcode submit region end(Prohibit modification and deletion)

}  // namespace SeparateTheDigitsInAnArray

TEST(SeparateTheDigitsInAnArray, demo) {
  SeparateTheDigitsInAnArray::Solution s;
  vector<int> nums = {12, 345};
  vector<int> expect = {1, 2, 3, 4, 5};
  EXPECT_EQ(s.separateDigits(nums), expect);

  nums = {123};
  expect = {1, 2, 3};
  EXPECT_EQ(s.separateDigits(nums), expect);

  nums = {12, 34, 56, 78, 90};
  expect = {1, 2, 3, 4, 5, 6, 7, 8, 9, 0};
  EXPECT_EQ(s.separateDigits(nums), expect);
}