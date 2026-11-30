// Count Paths Between Two Vertices in a DAG

/*
 *    1. The problem asks to count the number of distinct paths from source vertex u
 *       to destination vertex v in a directed graph.
 *
 *    2. Use DFS + Memoization (DP) to avoid recomputing paths from the same node.
 *
 *    3. Define solve(node) as:
 *       - Number of ways to reach destination v starting from node.
 *
 *    4. Base case:
 *       - If current node == destination, return 1.
 *
 *    5. For each neighboring node:
 *       - Recursively count paths from that neighbor.
 *       - Add the result to the current answer.
 *
 *    6. Store computed results in dp[].
 *       - If dp[node] is already computed, reuse it directly.
 *
 *    7. Time Complexity: O(V + E), Space Complexity: O(V).
 */

class Solution {
public:
    int mod = 1e9 + 7;
    int n;
    vector<int> dp;

    int solve(int u, int v, vector<vector<int>> &adj) {
        if (u == v)
            return 1;

        long long res = 0;

        for (auto it : adj[u]) {
            if (dp[it] != -1)
                res = (res + dp[it]) % mod;
            else
                res = (res + solve(it, v, adj)) % mod;
        }

        return dp[u] = res;
    }

    int countPaths(vector<vector<int>> &adj, int u, int v) {
        n = adj.size();

        dp = vector<int>(n, -1);

        return solve(u, v, adj);
    }
};

// Key Points
// 1. Uses DFS to explore all possible paths.
// 2. Memoization prevents redundant computations.
// 3. dp[node] stores paths from node to destination.
// 4. Destination node contributes exactly one path.
// 5. Path counts are accumulated from neighbors.
// 6. Uses modulo 1e9+7 to handle large answers.
// 7. Runs in O(V + E) time with O(V) extra space.