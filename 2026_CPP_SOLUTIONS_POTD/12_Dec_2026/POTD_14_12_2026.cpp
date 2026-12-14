// Reachable Rooms

/*
 *    1. The problem asks to find the number of rooms in the unique sink SCC
 *       (Strongly Connected Component) of the directed graph.
 *
 *    2. Use Kosaraju's Algorithm to identify all SCCs:
 *       - First DFS computes the finishing order.
 *       - Second DFS on the transpose graph forms SCCs.
 *
 *    3. Build both:
 *       - Original graph g.
 *       - Transpose graph gT.
 *
 *    4. Perform DFS on the original graph and store vertices
 *       according to their finishing times in the order vector.
 *
 *    5. Traverse vertices in reverse finishing order on the transpose graph.
 *       - Assign a component id to each SCC.
 *       - Count the size of every SCC.
 *
 *    6. Build the SCC condensation graph implicitly:
 *       - For every edge connecting different SCCs,
 *         increase the out-degree of the source SCC.
 *
 *    7. If there is exactly one SCC with out-degree 0,
 *       return its size; otherwise return 0.
 *       Time Complexity: O(V + E), Space Complexity: O(V + E).
 */

class Solution {
  public:

    void dfs1(int node, vector<vector<int>>& g,
              vector<bool>& vis, vector<int>& order) {

        vis[node] = true;

        for (int next : g[node]) {
            if (!vis[next])
                dfs1(next, g, vis, order);
        }

        order.push_back(node);
    }

    void dfs2(int node, vector<vector<int>>& gT,
              vector<int>& comp, int id) {

        comp[node] = id;

        for (int next : gT[node]) {
            if (comp[next] == -1)
                dfs2(next, gT, comp, id);
        }
    }

    int reachableRooms(int n, vector<vector<int>>& gates) {
        // code here

        vector<vector<int>> g(n + 1);
        vector<vector<int>> gT(n + 1);

        for (auto& edge : gates) {
            int u = edge[0];
            int v = edge[1];

            g[u].push_back(v);
            gT[v].push_back(u);
        }

        vector<bool> vis(n + 1, false);
        vector<int> order;

        for (int i = 1; i <= n; i++) {
            if (!vis[i])
                dfs1(i, g, vis, order);
        }

        vector<int> comp(n + 1, -1);
        int compCount = 0;

        reverse(order.begin(), order.end());

        for (int node : order) {
            if (comp[node] == -1)
                dfs2(node, gT, comp, compCount++);
        }

        vector<int> outDeg(compCount, 0);
        vector<int> compSize(compCount, 0);

        for (int i = 1; i <= n; i++)
            compSize[comp[i]]++;

        for (auto& edge : gates) {
            int u = edge[0];
            int v = edge[1];

            if (comp[u] != comp[v])
                outDeg[comp[u]]++;
        }

        int sink = -1;

        for (int i = 0; i < compCount; i++) {
            if (outDeg[i] == 0) {

                if (sink != -1)
                    return 0;

                sink = i;
            }
        }

        return compSize[sink];
    }
};

// Key Points
// 1. Uses Kosaraju's Algorithm to find SCCs.
// 2. First DFS generates vertices in finishing order.
// 3. Second DFS on transpose graph identifies SCCs.
// 4. comp[i] stores the SCC id of node i.
// 5. SCC sizes are counted after component formation.
// 6. Out-degree of SCCs determines sink components.
// 7. Returns the size of the unique sink SCC, otherwise 0.