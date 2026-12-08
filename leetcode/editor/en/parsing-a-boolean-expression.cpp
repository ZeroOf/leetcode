#include <all.h>
#include <cmath>
#include <valarray>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
  enum Flag {
    TRUE, // t
    FALSE, // f
    AND, // $(
    OR, // |(
    NOT, // !(
    END // )
  };

 public:
  bool parseBoolExpr(string expression) {
    std::stack<bool> st;
    bool ret = false;
    std::string subExp;
    int subExpLen = 0;
    int quotaIdx = 0;
    while (!expression.empty()) {
      quotaIdx = expression.find(',');
      if (quotaIdx == std::string::npos) {
      }
    }
  }

 private:
  static std::queue<Flag> Parse(std::string &expression) {
    std::queue<Flag> res;
    int start = 0;
    do {
      switch (expression[start]) {
        case '&':res.push(AND);
          start += 2;
          break;
        case '|':res.push(OR);
          start += 2;
          break;
        case '!':res.push(NOT);
          start += 2;
          break;
        case 't':res.push(TRUE);
          start += 1;
          break;
        case 'f':res.push(FALSE);
          start += 1;
          break;
        case ')':res.push(END);
          start += 1;
          break;

        default:throw std::invalid_argument("invalid expression");
      }
      start = expression.find_first_of("&|!()tf", start);
    } while (start != std::string::npos);

    return res;
  }

  bool HandleAnd(std::string &expression) {
  }

  static bool HandleOr(std::string &expression) {
  }

  static bool HandleNot(std::string &expression) {
  }
};
//leetcode submit region end(Prohibit modification and deletion)

TEST(parsing_a_boolean_expression, demo) {
  Solution solution;
}
