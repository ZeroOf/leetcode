
#include <all.h>

/*
 单词倒叙
题目描述
输入单行英文句子，里面包含英文字母，空格以及,.?
三种标点符号，请将句子内每个单词进行倒序，并输出倒序后的语句
输入描述
输入字符串S，S 的长度1≤N≤100
输出描述
输出逆序后的字符串
 */

class Solution {
 public:
  std::string ReverseWord(std::string sentence) {
    int start = 0;
    int end = 0;

    int size = sentence.size();
    for (; start < size;) {
      if (!std::isalpha(sentence[start])) {
        ++start;
        continue;
      }
      for (end = start + 1; end < size; ++end) {
        if (!std::isalpha(sentence[end])) {
          break;
        }
      }

      std::reverse(sentence.begin() + start, end == size ? sentence.end() : sentence.begin() + end);
      start = end + 1;
    }
    return sentence;
  }
};

TEST(ReverseWord, demo) {
  Solution solution;
  EXPECT_EQ(solution.ReverseWord("hello world"), "olleh dlrow");
  EXPECT_EQ(solution.ReverseWord("hello world, I am a student."), "olleh dlrow, I ma a tneduts.");
  EXPECT_EQ(solution.ReverseWord("hello world, I am a student"), "olleh dlrow, I ma a tneduts");
  EXPECT_EQ(solution.ReverseWord("hello world, I am a student?"), "olleh dlrow, I ma a tneduts?");
}