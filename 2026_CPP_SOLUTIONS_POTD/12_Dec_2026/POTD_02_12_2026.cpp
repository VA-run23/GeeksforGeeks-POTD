// Check Whether a Graph is Bipartite

/*
 *    1. The problem asks to determine whether the given graph is bipartite.
 *
 *    2. A graph is bipartite if its vertices can be colored using two colors
 *       such that no two adjacent vertices have the same color.
 *
 *    3. Use BFS traversal and maintain a color array:
 *       - -1 = uncolored
 *       - 0 and 1 = the two colors
 *
 *    4. For every unvisited node, start BFS and assign an initial color.
 *
 *    5. During BFS:
 *       - If a neighbor has the same color as the current node,
 *         the graph is not bipartite.
 *       - Otherwise, assign the opposite color to uncolored neighbors.
 *
 *    6. Since the graph may be disconnected, run BFS from every
 *       uncolored vertex.
 *
 *    7. Time Complexity: O(V + E), Space Complexity: O(V).
 */

class Solution {
  public:

    bool bfs(int u, int currColor, vector<int>& color,
             vector<vector<int>>& adj) {

        queue<int> q;
        q.push(u);
        color[u] = currColor;

        while (!q.empty()) {

            int currNode = q.front();
            q.pop();

            for (int &v : adj[currNode]) {

                if (color[v] == color[currNode]) {
                    return false;
                }
                else if (color[v] == -1) {
                    color[v] = 1 - color[currNode];
                    q.push(v);
                }
            }
        }

        return true;
    }

    bool isBipartite(vector<vector<int>> &adj) {
        // code here

        int n = adj.size();
        vector<int> color(n, -1);

        for (int i = 0; i < n; i++) {

            if (color[i] == -1 &&
                bfs(i, 1, color, adj) == false) {
                return false;
            }
        }

        return true;
    }
};

// Key Points
// 1. Uses BFS-based graph coloring.
// 2. Bipartite graphs require only two colors.
// 3. Adjacent vertices must have different colors.
// 4. Color array tracks assigned colors.
// 5. A color conflict immediately implies non-bipartite.
// 6. Handles disconnected graphs by starting BFS from every component.
// 7. Runs in O(V + E) time with O(V) extra space.