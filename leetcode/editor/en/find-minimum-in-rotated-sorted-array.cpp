#include <all.h>

namespace FindMinimumInRotatedSortedArray {

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
public:
  int findMin(vector<int>& nums) {
    int l = 0, r = nums.size() - 1;
    while (l < r) {
        const int mid = l + (r - l) / 2;
        if (nums[mid] > nums[r]) {
          l = mid + 1;
        } else {
          r = mid;
        }
    }

    return 0;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


}

TEST(FindMinimumInRotatedSortedArray, demo) {
  FindMinimumInRotatedSortedArray::Solution s;
  vector input = {1};
  EXPECT_EQ(s.findMin(input), 1);

  input = {1, 2};
  EXPECT_EQ(s.findMin(input), 1);

  input = {2, 1};
  EXPECT_EQ(s.findMin(input), 1);

  input = {1, 2, 3};
  EXPECT_EQ(s.findMin(input), 1);

  input = {3, 1, 2};
  EXPECT_EQ(s.findMin(input), 1);

  input = {2, 3, 1};
  EXPECT_EQ(s.findMin(input), 1);

  input = {3, 4, 5, 1, 2};
  EXPECT_EQ(s.findMin(input), 1);

  input = {4, 5, 6, 7, 0, 1, 2};
  EXPECT_EQ(s.findMin(input), 0);
}
