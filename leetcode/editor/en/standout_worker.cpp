#include <all.h>

/*
优秀学员统计
    题目描述
公司某部门软件教导团正在组织新员工每日打卡学习活动，他们开展这项学习活动已经一
    个月了，所以想统计下这个月优秀的打卡员工。每个员工会对应一个id，每天的打卡记录
    记录当天打卡员工的id 集合，一共30 天。
请你实现代码帮助统计出打卡次数top5 的员工。假如打卡次数相同，将较早参与打卡的员
    工排在前面，如果开始参与打卡的时间还是一样，将id 较小的员工排在前面。
注：不考虑并列的情况，按规则返回前5 名员工的id 即可，如果当月打卡的员工少于5 个，
按规则排序返回所有有打卡记录的员工id。
输入描述
    第一行输入为新员工数量N，表示新员工编号id 为0 到N-1，N 的范围为[1,100]
第二行输入为30 个整数，表示每天打卡的员工数量，每天至少有1 名员工打卡
之后30 行为每天打卡的员工id 集合，id 不会重复
输出描述
    按顺序输出打卡top5 员工的id，用空格隔开
*/

class Solution {
  public:
    vector<int> top5(vector<int>&nums) {
      unordered_map<int, int> mp;
      for (int i = 0; i < nums.size(); i++) {
        mp[nums[i]]++;
      }
      vector<pair<int, int>> vec;
      for (auto&it : mp) {
        vec.push_back({it.second, it.first});
      }
      sort(vec.begin(),
           vec.end(),
           [](pair<int, int>&a, pair<int, int>&b) {
             if (a.first == b.first) {
               return a.second < b.second;
             }
             return a.first > b.first;
           });
      vector<int> res;
      for (int i = 0; i < min(5, (int)vec.size()); i++) {
        res.push_back(vec[i].second);
      }
      return res;
    }
};

TEST(Solution, top5) {
  Solution s;
  vector<int> nums = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  const vector<int> res = s.top5(nums);
  const vector<int> exp{9, 8, 7, 6, 5};
  EXPECT_EQ(res, exp);
}
