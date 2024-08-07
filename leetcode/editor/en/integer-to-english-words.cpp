#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  string numberToWords(int num) {
    if (0 == num) {
      return std::string("Zero");
    }
    static const std::array<std::string, 4> levels{"", " Thousand", " Million", " Billion"};
    static const std::array<std::string, 10> tenBases{
        "", "", "Twenty", "Thirty", "Forty", "Fifty", "Sixty", "Seventy", "Eighty", "Ninety"};
    static const std::array<std::string, 10> unitsDigit{
        "", "One", "Two", "Three", "Four", "Five", "Six", "Seven", "Eight", "Nine"};
    static const std::array<std::string, 10> special2digits{
        "Ten", "Eleven", "Twelve", "Thirteen", "Fourteen", "Fifteen", "Sixteen", "Seventeen", "Eighteen", "Nineteen"};
    static const std::string hundred = "Hundred";
    std::string space = " ";
    std::string res;
    std::string curr3digitStr;
    for (int i = 0; i < 4; ++i) {
      int curr3digit = num % 1000;
      if (curr3digit == 0) {
        num /= 1000;
        continue;
      }
      int unit = curr3digit / 100;
      if (unit > 0) {
        curr3digitStr += unitsDigit[unit] + space + hundred;
      }

      unit = curr3digit % 100;
      if (unit < 20 && unit >= 10) {
        if (!curr3digitStr.empty()) {
          curr3digitStr += space;
        }
        curr3digitStr += special2digits[unit - 10];
      } else {
        if (unit / 10 > 0) {
          if (!curr3digitStr.empty()) {
            curr3digitStr += space;
          }
          curr3digitStr += tenBases[unit / 10];
        }
        if (unit % 10 > 0) {
          if (!curr3digitStr.empty()) {
            curr3digitStr += space;
          }
          curr3digitStr += unitsDigit[unit % 10];
        }
      }
      if (res.empty()) {
        res = curr3digitStr + levels[i];
      } else {
        res = curr3digitStr + levels[i] + space + res;
      }
      if ((num /= 1000) == 0) {
        break;
      }
      curr3digitStr.clear();
    }
    return res;
  }

};
//leetcode submit region end(Prohibit modification and deletion)


TEST(integer_to_english_words, demo) {
  Solution solution;
  EXPECT_EQ(solution.numberToWords(123), "One Hundred Twenty Three");
  EXPECT_EQ(solution.numberToWords(12345), "Twelve Thousand Three Hundred Forty Five");
  EXPECT_EQ(solution.numberToWords(1234567), "One Million Two Hundred Thirty Four Thousand Five Hundred Sixty Seven");
  EXPECT_EQ(solution.numberToWords(1234567891),
            "One Billion Two Hundred Thirty Four Million Five Hundred Sixty Seven Thousand Eight Hundred Ninety One");
  EXPECT_EQ(solution.numberToWords(0), "Zero");
  EXPECT_EQ(solution.numberToWords(1000000), "One Million");
}