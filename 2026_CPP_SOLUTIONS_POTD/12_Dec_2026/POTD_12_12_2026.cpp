// Minimum Height Roots

/*
 *    1. The problem asks to find all root nodes that produce
 *       the minimum possible height of the tree.
 *
 *    2. Observe that the roots of Minimum Height Trees (MHTs)
 *       are always the centroids of the tree.
 *
 *    3. Compute the degree of every vertex and identify all leaf nodes
 *       (vertices having degree 1).
 *
 *    4. Insert all leaves into a queue.
 *       - These leaves form the outermost layer of the tree.
 *
 *    5. Repeatedly remove all current leaves level by level.
 *       - Decrease the degree of their neighbors.
 *       - Any neighbor whose degree becomes 1 becomes a new leaf.
 *
 *    6. Continue trimming leaves until at most two vertices remain.
 *       - The remaining vertices are the centroids of the tree.
 *
 *    7. Return the remaining one or two vertices as the answer.
 *       Time Complexity: O(V + E), Space Complexity: O(V).
 */

class Solution {
public:
    vector<int> minHeightRoot(vector<vector<int>>& adj) {
        int n = adj.size();

        if (n == 1)
            return {0};

        vector<int> degree(n, 0);

        // Compute degree of each node
        for (int i = 0; i < n; i++) {
            degree[i] = adj[i].size();
        }

        queue<int> q;

        // Push all initial leaves
        for (int i = 0; i < n; i++) {
            if (degree[i] == 1) {
                q.push(i);
            }
        }

        int remaining = n;

        // Remove leaves layer by layer
        while (remaining > 2) {
            int leaves = q.size();
            remaining -= leaves;

            while (leaves--) {
                int node = q.front();
                q.pop();

                for (int nei : adj[node]) {
                    degree[nei]--;

                    if (degree[nei] == 1) {
                        q.push(nei);
                    }
                }
            }
        }

        vector<int> ans;

        while (!q.empty()) {
            ans.push_back(q.front());
            q.pop();
        }

        return ans;
    }
};

// Key Points
// 1. Uses the centroid property of trees.
// 2. Initial leaves are nodes with degree 1.
// 3. Removes leaves level by level using BFS.
// 4. Degree array tracks remaining connections.
// 5. New leaves are formed when degree becomes 1.
// 6. Last one or two nodes are the MHT roots.
// 7. Runs in O(V + E) time with O(V) extra space.