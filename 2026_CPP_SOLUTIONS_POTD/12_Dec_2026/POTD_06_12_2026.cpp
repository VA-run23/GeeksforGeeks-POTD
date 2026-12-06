// Find Ancestors of Each Node in a DAG
/*
 *    1. The problem asks to find all ancestor nodes for every vertex
 *       in a Directed Acyclic Graph (DAG).
 *
 *    2. A node 'u' is an ancestor of node 'v' if there exists
 *       a directed path from 'u' to 'v'.
 *
 *    3. Use Kahn's Topological Sort to process nodes in an order
 *       where all ancestors of a node are handled before the node itself.
 *
 *    4. Maintain a set for every node:
 *       - ancestors[i] stores all ancestors of node i.
 *
 *    5. While processing an edge u -> v:
 *       - u is a direct ancestor of v.
 *       - All ancestors of u are also ancestors of v.
 *
 *    6. Propagate ancestor information during topological traversal:
 *       - Insert u into ancestors[v].
 *       - Insert all elements of ancestors[u] into ancestors[v].
 *
 *    7. After processing all nodes, convert each set into a vector
 *       and return the result.
 *
 *    8. Time Complexity: O(E * V log V) in the worst case,
 *       Space Complexity: O(V²).
 */
class Solution {
  public:
    vector<vector<int>> findAncestors(vector<vector<int>> &adj) {

        int n = adj.size();

        vector<int> indegree(n, 0);

        for (int u = 0; u < n; u++) {
            for (int v : adj[u]) {
                indegree[v]++;
            }
        }

        queue<int> q;

        for (int i = 0; i < n; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<set<int>> ancestors(n);

        while (!q.empty()) {

            int u = q.front();
            q.pop();

            for (int v : adj[u]) {

                ancestors[v].insert(u);

                ancestors[v].insert(
                    ancestors[u].begin(),
                    ancestors[u].end()
                );

                if (--indegree[v] == 0) {
                    q.push(v);
                }
            }
        }

        vector<vector<int>> ans(n);

        for (int i = 0; i < n; i++) {
            ans[i] = vector<int>(
                ancestors[i].begin(),
                ancestors[i].end()
            );
        }

        return ans;
    }
};

// Key Points
// 1. Uses Kahn's Algorithm (Topological Sort).
// 2. Processes nodes only after all their ancestors are processed.
// 3. Each node maintains a set of ancestor nodes.
// 4. Direct parents are added as ancestors.
// 5. Ancestor information is propagated through outgoing edges.
// 6. Sets automatically keep ancestors unique and sorted.
// 7. Works only because the graph is a DAG.
// 8. Time Complexity: O(E * V log V) worst case.
// 9. Space Complexity: O(V²).