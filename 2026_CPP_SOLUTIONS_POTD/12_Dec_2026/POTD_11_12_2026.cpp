// Diameter of a Tree

/*
 *    1. The problem asks to find the diameter of a tree.
 *       - Diameter = length of the longest path between any two vertices.
 *
 *    2. Use the property that:
 *       - Starting from any node, the farthest reachable node is one end
 *         of the diameter.
 *
 *    3. Perform the first DFS from any vertex (here vertex 0).
 *       - Find the farthest node from it.
 *
 *    4. Let this farthest node be farNode.
 *       - It is guaranteed to be one endpoint of the diameter.
 *
 *    5. Perform a second DFS starting from farNode.
 *       - Find the maximum distance reachable from farNode.
 *
 *    6. The maximum distance obtained in the second DFS is the diameter.
 *
 *    7. Time Complexity: O(V + E), Space Complexity: O(V).
 */

class Solution {
public:
    void dfs(int node, vector<vector<int>>& adj, vector<bool>& vis,
             int dist, int& maxDist, int& farNode) {

        vis[node] = true;

        if (dist > maxDist) {
            maxDist = dist;
            farNode = node;
        }

        for (int nbr : adj[node]) {
            if (!vis[nbr]) {
                dfs(nbr, adj, vis, dist + 1, maxDist, farNode);
            }
        }
    }

    int diameter(vector<vector<int>>& adj) {
        int V = adj.size();

        int farNode = 0;
        int maxDist = 0;

        // First DFS to find one endpoint of diameter
        vector<bool> vis1(V, false);
        dfs(0, adj, vis1, 0, maxDist, farNode);

        // Second DFS to find actual diameter
        maxDist = 0;
        vector<bool> vis2(V, false);
        dfs(farNode, adj, vis2, 0, maxDist, farNode);

        return maxDist;
    }
};

// Key Points
// 1. Uses the two-DFS technique for finding tree diameter.
// 2. First DFS finds one endpoint of the diameter.
// 3. Second DFS starts from that endpoint.
// 4. Maximum distance obtained is the diameter.
// 5. Works because the graph is a tree.
// 6. Visits each vertex at most twice.
// 7. Runs in O(V + E) time with O(V) extra space.