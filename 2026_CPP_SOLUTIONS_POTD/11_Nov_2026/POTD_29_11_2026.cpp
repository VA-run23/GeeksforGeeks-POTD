// Minimum Edges Between Two Vertices

/*
 *    1. The problem asks to find the minimum number of edges required
 *       to reach vertex v from vertex u.
 *
 *    2. Since all edges have equal weight, Breadth First Search (BFS)
 *       guarantees the shortest path in terms of edges.
 *
 *    3. Initialize a distance array with -1 to indicate unvisited vertices.
 *
 *    4. Start BFS from vertex u:
 *       - Set dist[u] = 0.
 *       - Push u into the queue.
 *
 *    5. For every extracted vertex, visit all its unvisited neighbors.
 *       - Set dist[nbr] = dist[curr] + 1.
 *
 *    6. If neighbor v is reached, return its distance immediately
 *       since BFS explores nodes level by level.
 *
 *    7. If BFS finishes without reaching v, return -1.
 *       Time Complexity: O(V + E), Space Complexity: O(V).
 */

class Solution {
  public:
    int minEdges(vector<vector<int>> &adj, int u, int v) {
        // code here

        if (u == v)
            return 0;

        int V = adj.size();
        vector<int> dist(V, -1);
        queue<int> q;

        dist[u] = 0;
        q.push(u);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();

            for (int nbr : adj[curr]) {
                if (dist[nbr] == -1) {
                    dist[nbr] = dist[curr] + 1;

                    if (nbr == v)
                        return dist[nbr];

                    q.push(nbr);
                }
            }
        }

        return -1;
    }
};

// Key Points
// 1. Uses BFS to find the shortest path in an unweighted graph.
// 2. Distance array stores minimum edges from source.
// 3. Queue ensures level-order traversal.
// 4. Each vertex is visited at most once.
// 5. Returns immediately when destination is reached.
// 6. Returns -1 if no path exists.
// 7. Runs in O(V + E) time with O(V) extra space.