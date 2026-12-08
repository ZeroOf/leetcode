#include <all.h>

namespace SumOfDistances {

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
public:
  vector<long long> distance(vector<int>& nums) {
    const int n = nums.size();
    vector<long long> res(n, 0);

    struct ValIndex {
      int val;
      int idx;
    };

    vector<ValIndex> sorted_nums(n);
    for (int i = 0; i < n; ++i) {
      sorted_nums[i] = {nums[i], i};
    }

    ranges::sort(sorted_nums,
         [](const ValIndex& a, const ValIndex& b) {
           if (a.val != b.val) return a.val < b.val;
           return a.idx < b.idx;
         });

    for (int i = 0; i < n;) {
      int j = i;
      long long total_sum = 0;
      while (j < n && sorted_nums[j].val == sorted_nums[i].val) {
        total_sum += sorted_nums[j].idx;
        j++;
      }

      const int m = j - i;
      long long prefix_sum = 0;
      for (int k = 0; k < m; ++k) {
        const int cur_idx = sorted_nums[i + k].idx;

        const long long left_dist = static_cast<long long>(k) * cur_idx - prefix_sum;
        const long long right_dist = (total_sum - prefix_sum - cur_idx) -
                               static_cast<long long>(m - 1 - k) * cur_idx;

        res[cur_idx] = left_dist + right_dist;
        prefix_sum += cur_idx;
      }
      i = j;
    }

    return res;
  }
};
//leetcode submit region end(Prohibit modification and deletion)

}

TEST(SumOfDistances, demo) {
    SumOfDistances::Solution s;
    vector<int> nums1 = {1, 3, 1, 1, 2};
    vector<long long> expected1 = {5, 0, 3, 4, 0};
    EXPECT_EQ(s.distance(nums1), expected1);

    vector<int> nums2 = {0, 5, 3};
    vector<long long> expected2 = {0, 0, 0};
    EXPECT_EQ(s.distance(nums2), expected2);
}