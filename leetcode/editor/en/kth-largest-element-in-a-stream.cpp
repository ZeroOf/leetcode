#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class KthLargest {
 public:
  KthLargest(int k, vector<int> &nums) : targetIdx(k) {
    int i = 0;
    for (; i < k && i < nums.size(); ++i) {
      largeFirstQueue.push(nums[i]);
    }
    while (i < nums.size()) {
      if (nums[i] > largeFirstQueue.top()) {
        largeFirstQueue.pop();
        largeFirstQueue.push(nums[i]);
      }
      i++;
    }
  }

  int add(int val) {
    if (largeFirstQueue.size() < targetIdx) {
      largeFirstQueue.push(val);
    } else if (largeFirstQueue.top() < val) {
      largeFirstQueue.pop();
      largeFirstQueue.push(val);
    }
    return largeFirstQueue.top();
  }

 private:
  std::priority_queue<int, deque<int>, std::greater<int>> largeFirstQueue;
  int targetIdx;
};

/**
 * Your KthLargest object will be instantiated and called as such:
 * KthLargest* obj = new KthLargest(k, nums);
 * int param_1 = obj->add(val);
 */
//leetcode submit region end(Prohibit modification and deletion)


TEST(kth_largest_element_in_a_stream, demo) {
  vector<int> input{4, 5, 8, 2};
  {
    KthLargest solution(3, input);
    EXPECT_EQ(solution.add(3), 4);
    EXPECT_EQ(solution.add(5), 5);
  }
  {
    input = {};
    KthLargest solution(1, input);
    EXPECT_EQ(solution.add(-3), -3);
    EXPECT_EQ(solution.add(-2), -2);
    EXPECT_EQ(solution.add(-4), -2);
    EXPECT_EQ(solution.add(0), 0);
    EXPECT_EQ(solution.add(4), 4);
    EXPECT_EQ(solution.add(5), 5);
  }
}