// Level of Node in Graph

/*
 *    1. The problem asks to find the level (shortest distance from node 0)
 *       of a given node x in an unweighted graph.
 *
 *    2. Use Breadth First Search (BFS) starting from node 0.
 *       - BFS naturally explores nodes level by level.
 *
 *    3. Maintain a visited array to ensure each node is processed only once.
 *
 *    4. Store pairs {node, level} in the queue.
 *       - level represents the distance from the source node.
 *
 *    5. While processing:
 *       - If the current node equals x, return its level.
 *
 *    6. Otherwise, visit all unvisited neighbors and push them into
 *       the queue with level + 1.
 *
 *    7. If BFS finishes without finding x, return -1.
 *       Time Complexity: O(V + E), Space Complexity: O(V).
 */

class Solution {
  public:
    int nodeLevel(vector<vector<int>> &adj, int x) {
        // code here

        int n = adj.size();

        vector<bool> vis(n, false);
        queue<pair<int, int>> q;

        q.push({0, 0});
        vis[0] = true;

        while (!q.empty()) {

            int node = q.front().first;
            int level = q.front().second;
            q.pop();

            if (node == x)
                return level;

            for (auto &nbr : adj[node]) {

                if (!vis[nbr]) {
                    vis[nbr] = true;
                    q.push({nbr, level + 1});
                }
            }
        }

        return -1;
    }
};

// Key Points
// 1. Uses BFS traversal starting from node 0.
// 2. BFS visits nodes level by level.
// 3. Queue stores both node and its level.
// 4. Visited array prevents revisiting nodes.
// 5. First time a node is reached gives its shortest level.
// 6. Returns -1 if the target node is unreachable.
// 7. Runs in O(V + E) time with O(V) extra space.