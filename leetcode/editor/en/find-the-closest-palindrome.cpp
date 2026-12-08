#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  public:
    /* 1. n is not palindromic, fill the back part us front
     *    1e+N
       2. n is palindromic, decrease 1 from middle
    */
    string nearestPalindromic(string n) {
      // 1 byte number
      size_t inputSize = n.size();
      if (inputSize == 1) {
        n[0] -= 1;
        return n;
      }
      string res = n;
      int64_t num = stoll(n.substr(1));
      if (0 == num && n[0] == '1') {
        return string(inputSize - 1, '9');
      }
      int front = 0, back = inputSize - 1;
      bool alreadyPalindromic = true;
      while (front < back) {
        if (n[back] != n[front]) {
          alreadyPalindromic = false;
        }
        n[back] = n[front];
        front++;
        back--;
      }

      if (alreadyPalindromic) {
        if (n == "11") {
          return "9";
        }

        Decrease(n, front, back);
      }
      return n;
    }

  private:
    static void Decrease(string&n, int front, int back) noexcept {
      // n '9' like "9999"
      if (n == "9") {
        n = "11";
      }
      if (n == string(n.size(), '9')) {
        n = string("1") + string(n.size() - 1, '0') + string("1");
        return;
      }

      // n 999999 n
      if (n.size() > 2 && n.substr(1, n.size() - 2) == string(n.size() - 2, '9')) {
        const string bothEnd(1, n[0] + 1);
        n = bothEnd + string(n.size() - 2, '0') + bothEnd;
        return;
      }
      if (front == back) {
        if (n[front] != '0') {
          n[front] -= 1;
          return;
        }
        n[front] = '9';
        ++front;
        --back;
      }
      while (n[front] == '0') {
        n[front] = '9';
        n[back] = '9';
        ++front;
        --back;
      }

      if (back == 0 && n[0] == '1') {
        n = string(n.size() - 1, '9');
        return;
      }
      n[front] -= 1;
      n[back] -= 1;
      return;
    }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(find_the_closest_palindrome, demo) {
  Solution solution;

  EXPECT_EQ(solution.nearestPalindromic("1"), "0");
  EXPECT_EQ(solution.nearestPalindromic("2"), "1");
  EXPECT_EQ(solution.nearestPalindromic("10"), "9");
  EXPECT_EQ(solution.nearestPalindromic("100"), "99");

  EXPECT_EQ(solution.nearestPalindromic("123"), "121");
  EXPECT_EQ(solution.nearestPalindromic("1234"), "1221");
  EXPECT_EQ(solution.nearestPalindromic("12345"), "12321");

  EXPECT_EQ(solution.nearestPalindromic("11"), "9");
  EXPECT_EQ(solution.nearestPalindromic("101"), "99");
  EXPECT_EQ(solution.nearestPalindromic("1001"), "999");

  EXPECT_EQ(solution.nearestPalindromic("2002"), "1991");
  EXPECT_EQ(solution.nearestPalindromic("202"), "191");

  EXPECT_EQ(solution.nearestPalindromic("99"), "101");
  EXPECT_EQ(solution.nearestPalindromic("88"), "77");
  EXPECT_EQ(solution.nearestPalindromic("1991"), "2002");
  EXPECT_EQ(solution.nearestPalindromic("191"), "202");
}
