#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  string reverseParentheses(string s) {
//    return StackSolution(s);
    return WarmHole(s);
  }

 private:
  // solution 1
  static string StackSolution(string &s) {
    stack<size_t> st; // store the idx of '('
    for (size_t i = 0; i < s.size();) {
      switch (s[i]) {
        case ')':handleReverse(s, st, i);
          i -= 1;
          break;
        case '(':st.push(i);
        default:i++;
          break;
      }
    }
    return s;
  }

  static void handleReverse(string &s, stack<size_t> &st, size_t rightBraceIdx) {
    size_t leftBraceIdx = st.top();
    st.pop();

    reverse(s.begin() + leftBraceIdx + 1, s.begin() + rightBraceIdx);
    s.erase(rightBraceIdx, 1);
    s.erase(leftBraceIdx, 1);
  }

  // solution 2
  static string WarmHole(const string &s) {
    int n = s.length();
    stack<int> openParenthesesIndices;
    vector<int> pair(n);

    for (int i = 0; i < n; ++i) {
      if (s[i] == '(') {
        openParenthesesIndices.push(i);
      } else if (s[i] == ')') {
        int j = openParenthesesIndices.top();
        openParenthesesIndices.pop();
        pair[i] = j;
        pair[j] = i;
      }
    }

    string result;
    result.reserve(n);
    for (int currIdx = 0, direction = 1; currIdx < n; currIdx += direction) {
      if (s[currIdx] == '(' || s[currIdx] == ')') {
        currIdx = pair[currIdx];
        direction = -direction;
      } else {
        result += s[currIdx];
      }
    }
    return result;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(reverse_substrings_between_each_pair_of_parentheses, demo) {
  Solution solution;
  EXPECT_EQ(solution.reverseParentheses("(ed(et(oc))el)"), "leetcode");
}