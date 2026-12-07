// Shortest Path with At Most K Edges

/*
 *    1. The problem asks to find the minimum cost path from src to dst
 *       using at most k edges.
 *
 *    2. Use a modified Bellman-Ford algorithm.
 *       - Perform exactly k+1 relaxation rounds.
 *
 *    3. Let dist[i] represent the minimum cost to reach vertex i
 *       using at most the current number of edges.
 *
 *    4. Create a temporary copy temp of dist in every iteration.
 *       - This prevents updates within the same iteration from affecting
 *         other relaxations.
 *
 *    5. For every edge (u, v, w):
 *       - If u is reachable,
 *       - Relax v using dist[u] + w.
 *
 *    6. After processing all edges, assign temp back to dist.
 *       - Each iteration allows paths with one additional edge.
 *
 *    7. After k+1 iterations:
 *       - Return dist[dst] if reachable.
 *       - Otherwise return -1.
 *       Time Complexity: O((k + 1) * E), Space Complexity: O(V).
 */

class Solution {
  public:
    int shortestPath(int V, vector<vector<int>> &edges,
                     int src, int dst, int k) {

        vector<int> dist(V, INT_MAX);
        dist[src] = 0;

        for (int i = 0; i <= k; i++) {
            vector<int> temp = dist;

            for (auto &e : edges) {
                int u = e[0];
                int v = e[1];
                int w = e[2];

                if (dist[u] != INT_MAX &&
                    dist[u] + w < temp[v]) {
                    temp[v] = dist[u] + w;
                }
            }

            dist = temp;
        }

        return dist[dst] == INT_MAX ? -1 : dist[dst];
    }
};

// Key Points
// 1. Uses Bellman-Ford style edge relaxation.
// 2. Performs exactly k+1 iterations.
// 3. dist[i] stores the best cost found so far.
// 4. temp array prevents same-iteration chaining.
// 5. Supports graphs with arbitrary positive edge weights.
// 6. Returns -1 if destination is unreachable within k edges.
// 7. Runs in O((k+1) * E) time with O(V) extra space.