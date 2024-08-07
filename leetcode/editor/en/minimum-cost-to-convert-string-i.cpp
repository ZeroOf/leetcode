#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  long long minimumCost(string source,
                        string target,
                        vector<char> &original,
                        vector<char> &changed,
                        vector<int> &cost) {
//    return Dijkstra(source, target, original, changed, cost);
    return FloydWarshall(source, target, original, changed, cost);
  }

 private:
  static long long FloydWarshall(const string &source,
                                 const string &target,
                                 const vector<char> &original,
                                 const vector<char> &changed,
                                 const vector<int> &cost) {
    vector<vector<long long>> minConversionCosts(26, vector<long long>(26, INT_MAX));

    for (int i = 0; i < original.size(); ++i) {
      int startChar = original[i] - 'a';
      int endChar = changed[i] - 'a';
      minConversionCosts[startChar][endChar] = min(minConversionCosts[startChar][endChar], (long long) cost[i]);
    }

    for (int k = 0; k < 26; ++k) {
      for (int i = 0; i < 26; ++i) {
        for (int j = 0; j < 26; ++j) {
          minConversionCosts[i][j] = min(minConversionCosts[i][j], minConversionCosts[i][k] + minConversionCosts[k][j]);
        }
      }
    }
    long long res = 0;
    for (size_t i = 0; i < source.size(); ++i) {
      if (source[i] == target[i]) {
        continue;
      }
      long long minCost = minConversionCosts[source[i] - 'a'][target[i] - 'a'];
      if (INT_MAX <= minCost) {
        return -1;
      }
      res += minCost;
    }
    return res;
  }

  static long long int Dijkstra(const string &source,
                                const string &target,
                                const vector<char> &original,
                                const vector<char> &changed,
                                const vector<int> &cost) {
    vector<vector<pair<int, int>>> adjacencyList(26);

    const size_t conversionCount = original.size();
    for (size_t i = 0; i < conversionCount; ++i) {
      adjacencyList[original[i] - 'a'].push_back({changed[i] - 'a', cost[i]});
    }

    vector<vector<long long>> minConversionCosts(26, vector<long long>(26));
    for (size_t i = 0; i < 26; ++i) {
      minConversionCosts[i] = dijkstra(i, adjacencyList);
    }

    return GetResult(source, target, minConversionCosts);
  }

  static long long int GetResult(const string &source,
                                 const string &target,
                                 const vector<vector<long long int>> &minConversionCosts) {
    long long res = 0;
    for (size_t i = 0; i < source.size(); ++i) {
      if (source[i] == target[i]) {
        continue;
      }
      long long minCost = minConversionCosts[source[i] - 'a'][target[i] - 'a'];
      if (-1 == minCost) {
        return -1;
      }
      res += minCost;
    }
    return res;
  }

 private:
  // Explore all possible conversion from the src char
  static vector<long long> dijkstra(size_t src, const vector<vector<pair<int, int>>> &adjacencyList) {
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> priorityQueue;

    priorityQueue.push({0, src});

    vector<long long> minCost(26, -1);

    while (!priorityQueue.empty()) {
      auto [currCost, currChar] = priorityQueue.top();
      priorityQueue.pop();

      // cost of path src->...->currChar not found or already find the cheaper path
      if (minCost[currChar] != -1 && minCost[currChar] < currCost) {
        continue;
      }

      for (auto &[targetChar, conversionCost] : adjacencyList[currChar]) {
        // cost of src->curr->targetChar
        long long newTotalCost = currCost + conversionCost;
        if (minCost[targetChar] == -1 // src-> targetChar not be found
            || newTotalCost < minCost[targetChar]) { // src->curr-targetChar more cheaper
          minCost[targetChar] = newTotalCost;

          priorityQueue.push({newTotalCost,
                              targetChar}); // cost of targetChar update, so every path for son of targetChar can be more cheaper
        }
      }
    }
    return minCost;
  }

};
//leetcode submit region end(Prohibit modification and deletion)


TEST(minimum_cost_to_convert_string_i, demo) {
  Solution solution;
  string source = "abcd";
  string target = "acbe";
  vector<char> original = {'a', 'b', 'c', 'c', 'e', 'd'};
  vector<char> changed = {'b', 'c', 'b', 'e', 'b', 'e'};
  vector<int> cost = {2, 5, 5, 1, 2, 20};
  EXPECT_EQ(solution.minimumCost(source, target, original, changed, cost), 28);

  source = "abcd";
  target = "abce";
  original = {'a'};
  changed = {'e'};
  cost = {10000};
  EXPECT_EQ(solution.minimumCost(source, target, original, changed, cost), -1);
}