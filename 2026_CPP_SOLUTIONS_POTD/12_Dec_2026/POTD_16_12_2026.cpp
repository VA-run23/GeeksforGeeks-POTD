// Euler Circuit and Path
/*
 *    1. The problem asks to determine whether an undirected graph:
 *       - has an Euler Circuit,
 *       - has an Euler Path,
 *       - or has neither.
 *
 *    2. First, find a vertex having at least one edge.
 *       - This will be the starting point for DFS traversal.
 *
 *    3. If no such vertex exists, then the graph contains no edges.
 *       - A graph with no edges is considered to have an Euler Circuit.
 *
 *    4. Perform DFS from the starting vertex.
 *       - This helps verify that all vertices with non-zero degree
 *         belong to the same connected component.
 *
 *    5. After DFS:
 *       - If any vertex having edges remains unvisited,
 *         the graph is disconnected.
 *       - Return 0 (Neither Euler Path nor Euler Circuit).
 *
 *    6. Count the number of vertices having odd degree.
 *
 *    7. Apply Euler's Theorem:
 *       - If odd count = 0  -> Euler Circuit exists.
 *       - If odd count = 2  -> Euler Path exists.
 *       - Otherwise         -> Neither exists.
 *
 *    8. Return:
 *       - 2 for Euler Circuit
 *       - 1 for Euler Path
 *       - 0 for Neither
 *
 *    Time Complexity: O(V + E)
 *    Space Complexity: O(V)
 */
class Solution {
  public:
    void dfs(int node, vector<vector<int>> &adj, vector<int> &vis) {
        vis[node] = 1;

        for (auto it : adj[node]) {
            if (!vis[it]) {
                dfs(it, adj, vis);
            }
        }
    }

    int isEulerCircuit(vector<vector<int>> &adj) {
        int V = adj.size();
        vector<int> vis(V, 0);
        int start = -1, odd = 0;

        for (int i = 0; i < V; i++) {
            if (!adj[i].empty()) {
                start = i;
                break;
            }
        }

        if (start == -1)
            return 2;

        dfs(start, adj, vis);

        for (int i = 0; i < V; i++) {

            if (!vis[i] && !adj[i].empty())
                return 0;

            if (adj[i].size() % 2 != 0)
                odd++;
        }

        if (odd == 0)
            return 2;

        if (odd == 2)
            return 1;

        return 0;
    }
};

/*
 * Key Points
 * 1. Uses DFS to check connectivity of all non-isolated vertices.
 * 2. Ignores isolated vertices while checking connectivity.
 * 3. Counts vertices with odd degree.
 * 4. Euler Circuit exists if all vertices have even degree.
 * 5. Euler Path exists if exactly two vertices have odd degree.
 * 6. Graph must be connected (excluding isolated vertices).
 * 7. Returns:
 *      2 -> Euler Circuit
 *      1 -> Euler Path
 *      0 -> Neither
 * 8. Runs in O(V + E) time with O(V) extra space.
 */