#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  // the waiting time crease faster when what people is more
  // so always cook for the order nearly complete.
  double averageWaitingTime(vector<vector<int>> &customers) {
    std::queue<int> waitingCustoms;
    waitingCustoms.push(customers[0][1]);
    double totalWaitingTime = 0;
    // customers[i] is coming
    for (size_t i = 1; i < customers.size(); ++i) {
      auto cookTime = customers[i][0] - customers[i - 1][0];
      while (cookTime > 0 && !waitingCustoms.empty()) {
        auto &orderMostlyComplete = waitingCustoms.front();
        if (orderMostlyComplete > cookTime) {
          totalWaitingTime += cookTime * waitingCustoms.size();
          orderMostlyComplete -= cookTime;
          break;
        }

        cookTime -= orderMostlyComplete;
        totalWaitingTime += orderMostlyComplete * waitingCustoms.size();
        waitingCustoms.pop();
      }
      waitingCustoms.push(customers[i][1]);
    }
    while (!waitingCustoms.empty()) {
      totalWaitingTime += waitingCustoms.front() * waitingCustoms.size();
      waitingCustoms.pop();
    }
    return totalWaitingTime / customers.size();
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(average_waiting_time, demo) {
  Solution solution;
  vector<vector<int>> customers = {{1, 2}, {2, 5}, {4, 3}};
  EXPECT_EQ(solution.averageWaitingTime(customers), 5.0);

  customers = {{5, 2}, {5, 4}, {10, 3}, {20, 1}};
  EXPECT_EQ(solution.averageWaitingTime(customers), 3.25);
}