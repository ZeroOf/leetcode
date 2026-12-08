#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class MyCalendar {
  public:
    MyCalendar() {
    }

    bool book(int start, int end) {
      std::pair<int, int> timeSpan = {start, end};
      auto next = bookedTime_.lower_bound(timeSpan);
      if (next != bookedTime_.end() && next->first < end) {
        return false;
      }

      if (next != bookedTime_.begin()) {
        auto pre = std::prev(next);
        if (pre->second > start) {
          return false;
        }
      }
      return true;
    }

  private:
    std::set<std::pair<int, int>> bookedTime_;
};

/**
 * Your MyCalendar object will be instantiated and called as such:
 * MyCalendar* obj = new MyCalendar();
 * bool param_1 = obj->book(start,end);
 */
//leetcode submit region end(Prohibit modification and deletion)

TEST(my_calendar_i, demo) {
  MyCalendar solution;
}
