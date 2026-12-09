// Minimum Weight Cycle in an Undirected Weighted Graph

/*
 *    1. The problem asks to find the minimum weight cycle present
 *       in an undirected weighted graph.
 *
 *    2. Consider every edge (u, v, w) as a potential part of the answer.
 *
 *    3. Temporarily remove the current edge and run Dijkstra's algorithm
 *       from u to find the shortest path to v.
 *
 *    4. If a path from u to v still exists, then:
 *       - shortest path(u → v) + w
 *       forms a cycle containing the removed edge.
 *
 *    5. Compute the weight of this cycle and update the minimum answer.
 *
 *    6. Repeat the process for all edges and keep the smallest cycle weight.
 *       - The condition (u > v) avoids processing the same undirected edge twice.
 *
 *    7. After checking all edges:
 *       - Return the minimum cycle weight.
 *       - If no cycle exists, return -1.
 *       Time Complexity: O(E × (V + E) log V), Space Complexity: O(V).
 */

class Solution {
public:
    int findMinCycle(vector<vector<vector<int>>> &adj) {
        int V = adj.size();
        int minCycle = INT_MAX;

        for (int u = 0; u < V; u++) {

            for (auto &edge : adj[u]) {

                int v = edge[0];
                int w = edge[1];

                // Process each undirected edge only once
                if (u > v)
                    continue;

                vector<int> dist(V, INT_MAX);

                priority_queue<
                    pair<int, int>,
                    vector<pair<int, int>>,
                    greater<pair<int, int>>
                > pq;

                dist[u] = 0;
                pq.push({0, u});

                // Dijkstra after removing edge (u,v,w)
                while (!pq.empty()) {

                    auto [d, node] = pq.top();
                    pq.pop();

                    if (d > dist[node])
                        continue;

                    for (auto &nbr : adj[node]) {

                        int nei = nbr[0];
                        int wt = nbr[1];

                        // Skip the selected edge
                        if ((node == u && nei == v && wt == w) ||
                            (node == v && nei == u && wt == w))
                            continue;

                        if (dist[nei] > dist[node] + wt) {
                            dist[nei] = dist[node] + wt;
                            pq.push({dist[nei], nei});
                        }
                    }
                }

                // Form cycle using removed edge
                if (dist[v] != INT_MAX) {
                    minCycle = min(minCycle, dist[v] + w);
                }
            }
        }

        return (minCycle == INT_MAX ? -1 : minCycle);
    }
};

// Key Points
// 1. Checks every edge as a candidate cycle edge.
// 2. Removes the edge temporarily and runs Dijkstra.
// 3. Shortest remaining path reconnects the edge endpoints.
// 4. Cycle weight = shortest path + removed edge weight.
// 5. Processes each undirected edge only once.
// 6. Tracks the minimum cycle weight across all edges.
// 7. Runs in O(E × (V + E) log V) time with O(V) extra space.