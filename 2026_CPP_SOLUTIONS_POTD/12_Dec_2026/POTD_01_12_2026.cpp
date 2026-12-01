// Detect Cycle in an Undirected Graph using BFS
/*
 *    1. The problem asks to determine whether an undirected graph
 *       contains a cycle or not.
 *
 *    2. Use BFS traversal while storing both the current node
 *       and its parent in the queue.
 *
 *    3. For every unvisited node:
 *       - Start a BFS traversal.
 *       - Mark nodes as visited when they are first discovered.
 *
 *    4. During traversal, for each adjacent node:
 *       - If it is unvisited, mark it visited and push it into the queue.
 *       - If it is already visited and is not the parent of the current node,
 *         then a cycle exists.
 *
 *    5. Since the graph may be disconnected,
 *       run BFS from every unvisited vertex.
 *
 *    6. Return true immediately when a cycle is found.
 *
 *    7. If all components are traversed without detecting a cycle,
 *       return false.
 *
 *    8. Time Complexity: O(V + E), Space Complexity: O(V).
 */
class Solution {
  public:

    bool bfs(int src, vector<vector<int>>& adj,
             vector<bool>& vis) {

        queue<pair<int, int>> q;
        vis[src] = true;
        q.push({src, -1});

        while (!q.empty()) {
            auto [node, parent] = q.front();
            q.pop();

            for (int nbr : adj[node]) {

                if (!vis[nbr]) {
                    vis[nbr] = true;
                    q.push({nbr, node});
                }
                else if (nbr != parent) {
                    return true;
                }
            }
        }

        return false;
    }

    bool isCycle(vector<vector<int>>& adj) {

        int V = adj.size();
        vector<bool> vis(V, false);

        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                if (bfs(i, adj, vis))
                    return true;
            }
        }

        return false;
    }
};

// Key Points
// 1. Uses BFS traversal with parent tracking.
// 2. Handles disconnected graph components.
// 3. A visited neighbor different from the parent indicates a cycle.
// 4. Each vertex is visited at most once.
// 5. Parent information