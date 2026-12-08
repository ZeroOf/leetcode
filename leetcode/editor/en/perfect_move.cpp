
#include <all.h>

/*
获得完美走位
题目描述
在第一人称射击游戏中，玩家通过键盘的A、S、D、W 四个按键控制游戏人物分别向左、
向后、向右、向前进行移动，从而完成走位。假设玩家每按动一次键盘，游戏人物会向某
个方向移动一步，如果玩家在操作一定次数的键盘并且各个方向的步数相同时，此时游戏
人物必定会回到原点，则称此次走位为完美走位。
现给定玩家的走位（例如：ASDA）,请通过更换其中一段连续走位的方式
使得原走位能够变成一个完美走位。其中待更换的连续走位可以是相同长度的任何走位。
请返回待更换的连续走位的最小可能长度。
若果原走位本身是一个完美走位，则返回0。
输入描述
输入为由键盘字母表示的走位s，例如：ASDA
输出描述
输出为待更换的连续走位的最小可能长度
 */

/*
 * 包含指定个数字符的最小滑窗
 *
 */

class Solution {
 public:
  int PerfectMove(std::string moves) {
    std::map<char, int> dirCount;
    for (const char &c : moves) {
      ++dirCount[c];
    }

    int target = moves.size() / 4;

    if (dirCount['A'] == target && dirCount['S'] == target && dirCount['D'] == target && dirCount['W'] == target) {
      return 0;
    }

    int left = 0;
    int minSlide = moves.size();
    for (int right = 0; right < moves.size(); ++right) {
      dirCount[moves[right]]--;
      while (dirCount['A'] <= target && dirCount['S'] <= target && dirCount['D'] <= target && dirCount['W'] <= target) {
        minSlide = std::min(minSlide, right - left + 1);
        dirCount[moves[left]]++;
        left++;
      }
    }

    return minSlide;
  }

};

TEST(perfect_move, demo) {
  Solution solution;
  EXPECT_EQ(solution.PerfectMove("ASDA"), 1);
  EXPECT_EQ(solution.PerfectMove("ASAS"), 2);
}