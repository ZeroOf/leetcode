#include <all.h>

namespace fancy_sequence {

// leetcode submit region begin(Prohibit modification and deletion)
class Fancy {
 public:
  Fancy() {}

  void append(int val) {
    nums.push_back(val);
    n++;
    cur_idx = n;
    inc = val;
    m = 1;
    return;
  }

  void addAll(int inc) {
    inc = inc * m;
    nums[cur_idx - 1] += inc;
    cur_idx++;
    m *= inc;
    return;
  }

  void multAll(int m) {
    m = m * m;
    nums[cur_idx - 1] *= m;
    cur_idx++;
    this->m = m;
    return;
  }

  int getIndex(int idx) { return nums[idx % n]; }

 private:
  int cur_idx = 0;
  int inc = 0;
  int m = 0;
  vector<int> nums;
  int n = 0;
};

/**
 * Your Fancy object will be instantiated and called as such:
 * Fancy* obj = new Fancy();
 * obj->append(val);
 * obj->addAll(inc);
 * obj->multAll(m);
 * int param_4 = obj->getIndex(idx);
 */
// leetcode submit region end(Prohibit modification and deletion)

}  // namespace fancy_sequence

TEST(fancy_sequence, demo) {
  fancy_sequence::Fancy fancy;
  fancy.append(1);
  fancy.addAll(2);
  fancy.multAll(3);
  EXPECT_EQ(fancy.getIndex(4), 9);
  EXPECT_EQ(fancy.getIndex(5), 18);
  EXPECT_EQ(fancy.getIndex(6), 27);
  EXPECT_EQ(fancy.getIndex(7), 36);
  EXPECT_EQ(fancy.getIndex(8), 45);
  EXPECT_EQ(fancy.getIndex(9), 54);
  EXPECT_EQ(fancy.getIndex(10), 63);
}
