
#include <all.h>

/*核酸检测人员安排
题目描述
在系统、网络均正常的情况下组织核酸采样员和志愿者对人群进行核酸检测筛查。每名采
样员的效率不同，采样效率为N 人/小时。由于外界变化，采样员的效率会以M 人/小时为
粒度发生变化，M 为采样效率浮动粒度，M=N10%，输入保证N 10%的结果为整数。采样员
效率浮动规则：采样员需要一名志愿者协助组织才能发挥正常效率，在此基础上，每增加
一名志愿者，效率提升1M，最多提升3M；如果没有志愿者协助组织，效率下降2M。
怎么安排速度最快？求总最快检测效率（总检查效率为各采样人员效率值相加）。
输入描述
第一行：第一个值，采样员人数，取值范围[1,100]；第二个值，志愿者人数，取值范围[1,
500]；
第二行：各采样员基准效率值(单位人/小时)，取值范围[60,600]，保证序列中每项值计算1
0%为整数
输出描述
第一行：总最快检测效率(单位人/小时)*/

class Solution {
 public:
  int FastCovid19Check(int checker, int volunteer, int checkSpeed) {
    if (volunteer < checker) {
      return checkSpeed * checker - (checker - volunteer) * checkSpeed / 10 * 2 + volunteer * checker / 10;
    }

    int res = checker * checkSpeed;

    if (volunteer > checker * 3) {
      return res + checker * checkSpeed / 10 * 3;
    }

    return res + volunteer * checkSpeed / 10;
  }
};

TEST(fast_covid19_check, demo) {
  Solution solution;

  EXPECT_EQ(solution.FastCovid19Check(1, 1, 10), 11);

  EXPECT_EQ(solution.FastCovid19Check(1, 0, 10), 8);

  EXPECT_EQ(solution.FastCovid19Check(1, 2, 10), 12);

  EXPECT_EQ(solution.FastCovid19Check(1, 3, 10), 13);

  EXPECT_EQ(solution.FastCovid19Check(1, 4, 10), 13);

  EXPECT_EQ(solution.FastCovid19Check(1, 5, 10), 13);
}