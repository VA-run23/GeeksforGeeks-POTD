// Detect Cycle in a Directed Graph using DFS
/*
 *    1. The problem asks whether a directed graph contains a cycle.
 *
 *    2. Use DFS traversal and maintain the state of each node:
 *       - 0 = Unvisited
 *       - 1 = Currently visiting (present in recursion stack)
 *       - 2 = Completely processed
 *
 *    3. Start DFS from every unvisited node.
 *
 *    4. Mark the current node as visiting (state = 1).
 *
 *    5. Traverse all adjacent nodes:
 *       - If an adjacent node is also in visiting state (1),
 *         then a back edge exists and a cycle is found.
 *       - If the adjacent node is unvisited (0),
 *         recursively perform DFS on it.
 *
 *    6. After processing all neighbors,
 *       mark the current node as processed (state = 2).
 *
 *    7. If DFS completes without finding a back edge,
 *       the graph does not contain a cycle.
 *
 *    Time Complexity: O(V + E)
 *    Space Complexity: O(V)
 */
class Solution {
    bool dfs(int node, vector<vector<int>>& adj,
             vector<int>& vis) {

        vis[node] = 1; // Visiting

        for (int nei : adj[node]) {

            if (vis[nei] == 1) {
                return true; // Back edge found
            }

            if (vis[nei] == 0 &&
                dfs(nei, adj, vis)) {
                return true;
            }
        }

        vis[node] = 2; // Processed
        return false;
    }

public:
    bool isCyclic(vector<vector<int>>& adj) {

        int V = adj.size();
        vector<int> vis(V, 0);

        for (int i = 0; i < V; i++) {
            if (vis[i] == 0 &&
                dfs(i, adj, vis)) {
                return true;
            }
        }

        return false;
    }
};

// Key Points
// 1. Uses DFS traversal to detect cycles in a directed graph.
// 2. vis[i] = 0 means unvisited.
// 3. vis[i] = 1 means the node is in the current recursion stack.
// 4. vis[i] = 2 means the node has been completely processed.
// 5. Encountering a node with state 1 indicates a back edge.
// 6. A back edge in a directed graph implies a cycle.
// 7. Runs in O(V + E) time with O(V) auxiliary space.