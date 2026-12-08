
#include <all.h>

/*
日志采集系统
题目描述
日志采集是运维系统的的核心组件。日志是按行生成，每行记做一条，由采集系统分批上
报。
如果上报太频繁，会对服务端造成压力；如果上报太晚，会降低用户的体验；如果一次上
报的条数太多，会导致超时失败。
为此，项目组设计了如下的上报策略：
1、每成功上报一条日志，奖励1 分
2、每条日志每延迟上报1 秒，扣1 分
3、积累日志达到100 条，必须立即上报
给出日志序列，根据该规则，计算首次上报能获得的最多积分数
输入描述
按时序产生的日志条数T1,T2...Tn, 其中1<=n<=1000, 0<=Ti<=100
输出描述
首次上报最多能获得的积分数
 */

class Solution {
 public:
  // 1. number of log less than 100, max of numbers of every second
  // 2. number of log is more than 100,
  int ReportLog(vector<int> &logs2EverySecond) {
    int maxBefore100 = 0;
    int score4AllReport = 0;
    int allLogs = 0;
    int second = logs2EverySecond.size();
    for (int i = 0; i < second; ++i) {
      allLogs += logs2EverySecond[i];
      if (allLogs >= 100) {
        score4AllReport = logs2EverySecond[i];
        for (int j = i - 2; j >= 0; --j) {
          score4AllReport -= logs2EverySecond[j] * (i - j - 1);
        }
        return std::max(score4AllReport, maxBefore100);
      }

      maxBefore100 = std::max(maxBefore100, logs2EverySecond[i]);
    }
    return maxBefore100;
  }
};

TEST(report_log, demo) {
  Solution s;
  vector<int> input{1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  EXPECT_EQ(s.ReportLog(input), 10);

  vector<int> input2{1, 2, 3, 4, 5, 6, 7, 8, 100};
  EXPECT_EQ(s.ReportLog(input2), 16);

  vector<int> input3{1, 2, 3, 4, 5, 6, 7, 8, 80};
  EXPECT_EQ(s.ReportLog(input3), 8);
}