#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<int> intersect(vector<int> &nums1, vector<int> &nums2) {
    std::unordered_map<int, int> count;
    for (auto num : nums1) {
      count[num]++;
    }
    vector<int> res;
    for (auto num : nums2) {
      auto find1 = count.find(num);
      if (find1 != count.end() && find1->second > 0) {
        res.emplace_back(num);
        find1->second--;
      }
    }
    return res;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(intersection_of_two_arrays_ii, demo) {
  Solution solution;

  vector<int> nums1{1, 2, 2, 1};
  vector<int> nums2{2, 2};
  vector<int> expect{2, 2};
  EXPECT_EQ(solution.intersect(nums1, nums2), expect);
}