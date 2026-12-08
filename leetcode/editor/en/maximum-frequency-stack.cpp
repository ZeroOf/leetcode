#include <all.h>
#include <list>

//leetcode submit region begin(Prohibit modification and deletion)
class FreqStack {
  public:
    // order the element by count and last insert time;
    FreqStack() {
    }

    void push(int val) {
      auto&position = val2position[val];
      if (!position.empty()) {
        count2value_.erase({position.size(), position.top()});
      }
      position.push(pushTime_);

      count2value_[{position.size(), pushTime_}] = val;
      ++pushTime_;
    }

    int pop() {
      const auto last = prev(count2value_.end());
      const int res = last->second;
      int maxFreq = last->first.first;
      count2value_.erase({maxFreq, last->first.second});
      auto& positions = val2position[res];
      positions.pop();
      if(!positions.empty()) {
        count2value_[{maxFreq-1, positions.top()}] = res;
      }
      return res;
    }

  private:
    std::map<std::pair<int, int>, int> count2value_;
    std::unordered_map<int, std::stack<int>> val2position;
    int pushTime_ = 0;
};

/**
 * Your FreqStack object will be instantiated and called as such:
 * FreqStack* obj = new FreqStack();
 * obj->push(val);
 * int param_2 = obj->pop();
 */
//leetcode submit region end(Prohibit modification and deletion)

TEST(maximum_frequency_stack, demo) {
  FreqStack solution;
  solution.push(5);
  solution.push(7);
  solution.push(5);
  solution.push(7);
  solution.push(4);
  solution.push(5);
  ASSERT_EQ(solution.pop(), 5);
  ASSERT_EQ(solution.pop(), 7);
  ASSERT_EQ(solution.pop(), 5);
  ASSERT_EQ(solution.pop(), 4);
  ASSERT_EQ(solution.pop(), 7);
  ASSERT_EQ(solution.pop(), 5);
}
