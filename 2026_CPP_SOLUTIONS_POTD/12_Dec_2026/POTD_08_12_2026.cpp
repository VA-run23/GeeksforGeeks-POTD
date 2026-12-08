// Minimum Spanning Tree (Prim's Algorithm)
/*
 *    1. The problem asks to find the total weight of the
 *       Minimum Spanning Tree (MST) of a connected,
 *       weighted, undirected graph.
 *
 *    2. Use Prim's Algorithm with a Min-Heap.
 *       - Always pick the edge with the minimum weight.
 *
 *    3. Maintain a visited array.
 *       - A vertex is added to the MST only once.
 *
 *    4. Store pairs {weight, node} in a priority queue.
 *       - The smallest weight edge is processed first.
 *
 *    5. Start from any node (here node 0).
 *       - Push {0, 0} into the min-heap.
 *
 *    6. Repeatedly:
 *       - Extract the minimum weight edge.
 *       - If the node is already included, skip it.
 *       - Otherwise add its weight to the answer.
 *
 *    7. For every adjacent vertex:
 *       - If not yet visited,
 *       - Push {edgeWeight, neighbor} into the heap.
 *
 *    8. Continue until the heap becomes empty.
 *       - Every vertex gets included exactly once.
 *
 *    9. The accumulated weight is the MST cost.
 *       Time Complexity: O(E log E)
 *       Space Complexity: O(E + V)
 */
class Solution {
public:
    int primMST(vector<vector<vector<int>>> &adj) {
        int n = adj.size();

        vector<bool> vis(n, false);

        priority_queue<
            pair<int, int>,
            vector<pair<int, int>>,
            greater<pair<int, int>>
        > pq;

        pq.push({0, 0});

        int ans = 0;

        while (!pq.empty()) {
            auto [wt, u] = pq.top();
            pq.pop();

            if (vis[u])
                continue;

            vis[u] = true;
            ans += wt;

            for (auto &edge : adj[u]) {
                int v = edge[0];
                int w = edge[1];

                if (!vis[v])
                    pq.push({w, v});
            }
        }

        return ans;
    }
};

// Key Points
// 1. Uses Prim's Algorithm to build the MST greedily.
// 2. Maintains a min-heap of candidate edges.
// 3. Always chooses the minimum weight edge available.
// 4. Visited array prevents cycles and duplicate inclusion.
// 5. Each vertex is added to the MST exactly once.
// 6. Sum of selected edge weights gives the MST cost.
// 7. Runs in O(E log E) time with O(E + V) space.