#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  bool canBeEqual(vector<int> &target, vector<int> &arr) {
    std::unordered_map<int, int> numsCount;
    numsCount.reserve(arr.size());
    for (int &num : target) {
      numsCount[num]++;
    }

    for (int &num : arr) {
      if (0 > --numsCount[num]) {
        return false;
      }
    }
    return true;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(make_two_arrays_equal_by_reversing_subarrays, demo) {
  Solution solution;
  vector<int> target = {1, 2, 3, 4};
  vector<int> arr = {2, 4, 1, 3};
  ASSERT_TRUE(solution.canBeEqual(target, arr));

  target = std::vector<int>{7};
  arr = std::vector<int>{7};
  ASSERT_TRUE(solution.canBeEqual(target, arr));

  target = std::vector<int>{3, 7, 9};
  arr = std::vector<int>{3, 7, 11};
  ASSERT_FALSE(solution.canBeEqual(target, arr));
}