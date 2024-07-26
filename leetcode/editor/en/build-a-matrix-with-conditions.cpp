#include <all.h>

//leetcode submit region begin(Prohibit modification and deletion)
class Solution {
 public:
  vector<vector<int>> buildMatrix(int k, vector<vector<int>> &rowConditions,
                                  vector<vector<int>> &colConditions) {
    // Store the topologically sorted sequences.
    vector<int> orderRows = topoSort(rowConditions, k);
    vector<int> orderColumns = topoSort(colConditions, k);

    // If no topological sort exists, return empty array.
    if (orderRows.empty() or orderColumns.empty()) return {};

    vector<vector<int>> matrix(k, vector<int>(k, 0));
    for (int i = 0; i < k; i++) {
      for (int j = 0; j < k; j++) {
        if (orderRows[i] == orderColumns[j]) {
          matrix[i][j] = orderRows[i];
        }
      }
    }
    return matrix;
  }

 private:
  vector<int> topoSort(vector<vector<int>> &edges, int n) {
    vector<vector<int>> adj(n + 1);
    vector<int> order;
    // 0: not visited, 1: visiting, 2: visited
    vector<int> visited(n + 1, 0);
    bool hasCycle = false;

    // Build adjacency list
    for (auto &x : edges) {
      adj[x[0]].push_back(x[1]);
    }

    // Perform DFS for each node
    for (int i = 1; i <= n; i++) {
      if (visited[i] == 0) {
        dfs(i, adj, visited, order, hasCycle);
        // Return empty if cycle detected
        if (hasCycle) return {};
      }
    }
    // Reverse to get the correct order
    reverse(order.begin(), order.end());
    return order;
  }

  void dfs(int node, vector<vector<int>> &adj, vector<int> &visited,
           vector<int> &order, bool &hasCycle) {
    visited[node] = 1;  // Mark node as visiting
    for (int neighbor : adj[node]) {
      if (visited[neighbor] == 0) {
        dfs(neighbor, adj, visited, order, hasCycle);
        // Early exit if a cycle is detected
        if (hasCycle) return;
      } else if (visited[neighbor] == 1) {
        // Cycle detected
        hasCycle = true;
        return;
      }
    }
    // Mark node as visited
    visited[node] = 2;
    // Add node to the order
    order.push_back(node);
  }
};
//leetcode submit region end(Prohibit modification and deletion)


TEST(build_a_matrix_with_conditions, demo) {
  Solution solution;
  vector<vector<int>> rowConditions = {{1, 2}, {3, 2}};
  vector<vector<int>> colConditions = {{2, 1}, {3, 2}};
  auto res = solution.buildMatrix(3, rowConditions, colConditions);
  for (const auto &row : res) {
    for (const auto &item : row) {
      std::cout << item << " ";
    }
    std::cout << std::endl;
  }

  rowConditions = vector<vector<int>>{{1, 2}, {2, 3}, {3, 1}, {2, 3}};
  colConditions = vector<vector<int>>{{2, 1}};
  res = solution.buildMatrix(3, rowConditions, colConditions);
  EXPECT_EQ(res.size(), 0);

  rowConditions = vector<vector<int>>{{1, 2}, {7, 3}, {4, 3}, {5, 8}, {7, 8}, {8, 2}, {5, 8}, {3, 2}, {1, 3}, {7, 6},
                                      {4, 3}, {7, 4}, {4, 8}, {7, 3}, {7, 5}};
  colConditions = vector<vector<int>>{{5, 7}, {2, 7}, {4, 3}, {6, 7}, {4, 3}, {2, 3}, {6, 2}};
  res = solution.buildMatrix(8, rowConditions, colConditions);
  for (const auto &row : res) {
    for (const auto &item : row) {
      std::cout << item << " ";
    }
    std::cout << std::endl;
  }

}