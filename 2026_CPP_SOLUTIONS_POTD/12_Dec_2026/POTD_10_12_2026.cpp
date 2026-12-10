// Shortest Cycle in an Undirected Graph

/*
 *    1. The problem asks to find the length of the shortest cycle
 *       present in an undirected graph.
 *
 *    2. Run Breadth First Search (BFS) from every vertex.
 *       - This allows detection of the shortest cycle involving that vertex.
 *
 *    3. For each BFS traversal, maintain:
 *       - dist[] = shortest distance from the source vertex.
 *       - parent[] = parent of each node in the BFS tree.
 *
 *    4. When an unvisited neighbor is encountered:
 *       - Set its distance.
 *       - Record its parent.
 *       - Push it into the queue.
 *
 *    5. If a visited neighbor is found that is not the parent,
 *       then a cycle has been detected.
 *
 *    6. The cycle length is computed as:
 *       - dist[u] + dist[v] + 1
 *       Update the minimum cycle length found so far.
 *
 *    7. After processing all vertices:
 *       - Return the minimum cycle length.
 *       - If no cycle exists, return -1.
 *       Time Complexity: O(V * (V + E)), Space Complexity: O(V).
 */

class Solution {
public:
    int shortCycle(vector<vector<int>>& adj) {
        int V = adj.size();
        int minCycle = INT_MAX;

        for (int start = 0; start < V; start++) {

            vector<int> dist(V, -1);
            vector<int> parent(V, -1);
            queue<int> q;

            dist[start] = 0;
            q.push(start);

            while (!q.empty()) {
                int u = q.front();
                q.pop();

                for (int v : adj[u]) {

                    if (dist[v] == -1) {
                        dist[v] = dist[u] + 1;
                        parent[v] = u;
                        q.push(v);
                    }
                    else if (parent[u] != v) {
                        minCycle = min(minCycle,
                                       dist[u] + dist[v] + 1);
                    }
                }
            }
        }

        return (minCycle == INT_MAX) ? -1 : minCycle;
    }
};

// Key Points
// 1. Uses BFS from every vertex.
// 2. Maintains distance and parent arrays.
// 3. Parent array prevents counting BFS tree edges as cycles.
// 4. A visited non-parent neighbor indicates a cycle.
// 5. Cycle length = dist[u] + dist[v] + 1.
// 6. Tracks the shortest cycle across all BFS traversals.
// 7. Runs in O(V * (V + E)) time with O(V) extra space.