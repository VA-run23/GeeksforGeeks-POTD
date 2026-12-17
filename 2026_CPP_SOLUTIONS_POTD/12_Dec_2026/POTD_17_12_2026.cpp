// Check Whether an Undirected Graph is a Tree

/*
 *    1. The problem asks to determine whether a given undirected graph
 *       is a valid tree.
 *
 *    2. A graph is a tree if it satisfies two conditions:
 *       - It must be connected (all vertices are reachable).
 *       - It must not contain any cycles.
 *
 *    3. Build an adjacency list from the given edges.
 *       - Since the graph is undirected, add edges in both directions.
 *       - If a self-loop exists (u == v), return false immediately.
 *
 *    4. Use Depth First Search (DFS) starting from vertex 0.
 *       - Maintain a visited array to track explored vertices.
 *       - Pass the parent node during recursion.
 *
 *    5. During DFS, check every adjacent vertex:
 *       - If unvisited, recursively explore it.
 *       - If already visited and not the parent, a cycle exists.
 *
 *    6. After DFS, verify that every vertex has been visited.
 *       - If any vertex remains unvisited, the graph is disconnected.
 *       - Otherwise, the graph is a valid tree.
 *
 *    7. Return true only if the graph is connected and acyclic.
 *       Time Complexity: O(V + E), Space Complexity: O(V + E).
 */

class Solution {
private:
    bool dfs(int node, vector<int>& vis,
             vector<vector<int>>& adj, int par) {

        vis[node] = 1;

        for (auto nbr : adj[node]) {

            if (!vis[nbr]) {
                if (dfs(nbr, vis, adj, node))
                    return true;
            }
            else if (nbr != par) {
                return true;
            }
        }

        return false;
    }

public:
    bool isTree(int V, vector<vector<int>>& edges) {

        vector<vector<int>> adj(V);

        // Build undirected graph
        for (auto i : edges) {
            int u = i[0];
            int v = i[1];

            if (u == v)
                return false;

            adj[u].push_back(v);
            adj[v].push_back(u);
        }

        vector<int> vis(V, 0);

        // Check for cycles
        if (dfs(0, vis, adj, -1))
            return false;

        // Check graph connectivity
        for (int i = 0; i < V; i++) {
            if (!vis[i])
                return false;
        }

        return true;
    }
};

// Key Points
// 1. A tree must be connected and contain no cycles.
// 2. Uses DFS with parent tracking for cycle detection.
// 3. Visited array prevents repeated exploration.
// 4. An already visited neighbor other than parent indicates a cycle.
// 5. Self-loops immediately make the graph invalid.
// 6. All vertices must be visited to ensure connectivity.
// 7. Runs in O(V + E) time with O(V + E) extra space.