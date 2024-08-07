#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  int findTheCity(int n, vector<vector<int>> &edges, int distanceThreshold) {
    vector<vector<int>> distances(n, vector<int>(n, INT_MAX));
    for (const auto &edge : edges) {
      distances[edge[0]][edge[1]] = edge[2];
      distances[edge[1]][edge[0]] = edge[2];
    }
    for (int i = 0; i < n; ++i) {
      distances[i][i] = 0;
    }
    bool allLeast = true;
    do {
      allLeast = true;
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          if (i == j) {
            continue;
          }
          //check if there has a shorter path for i->j
          int &currDistance = distances[i][j];
          for (int k = 0; k < n; ++k) {
            if (k == i || k == j || INT_MAX == distances[i][k] || INT_MAX == distances[k][j])
              continue;
            int newDist = distances[i][k] + distances[k][j];
            if (currDistance <= newDist) {
              continue;
            }
            allLeast = false;
            currDistance = newDist;
          }
        }
      }
    } while (!allLeast);

    int minNeighboring = n;
    int res = n;
    for (int i = n - 1; i >= 0; --i) {
      int currNeighboring = 0;
      for (int j = 0; j < n; ++j) {
        if (i == j) {
          continue;
        }
        if (distances[i][j] > distanceThreshold) {
          continue;
        }
        ++currNeighboring;
      }
      if (currNeighboring >= minNeighboring) continue;
      minNeighboring = currNeighboring;
      res = i;
    }
    return res;
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(find_the_city_with_the_smallest_number_of_neighbors_at_a_threshold_distance, demo) {
  Solution solution;
  int n = 5;
  vector<vector<int>> edges = {{0, 1, 2}, {0, 4, 8}, {1, 2, 3}, {1, 4, 2}, {2, 3, 1}, {3, 4, 1}};
  int distanceThreshold = 2;
  int res = solution.findTheCity(n, edges, distanceThreshold);
  EXPECT_EQ(res, 0);

  n = 4;
  edges = {{0, 1, 3}, {1, 2, 1}, {1, 3, 4}, {2, 3, 1}};
  distanceThreshold = 4;
  res = solution.findTheCity(n, edges, distanceThreshold);
  EXPECT_EQ(res, 3);
}