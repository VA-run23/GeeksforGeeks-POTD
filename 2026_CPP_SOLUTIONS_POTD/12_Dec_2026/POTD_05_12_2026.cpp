// Count Strongly Connected Components (Kosaraju's Algorithm)

/*
 *    1. The problem asks to count the number of Strongly Connected Components (SCCs)
 *       in a directed graph.
 *
 *    2. Perform a DFS on the original graph and store vertices in a stack
 *       according to their finishing times.
 *
 *    3. After the first DFS, build the transpose (reverse) graph by reversing
 *       every directed edge.
 *
 *    4. Reset the visited array to prepare for the second DFS traversal.
 *
 *    5. Pop vertices one by one from the stack.
 *       - If a vertex is unvisited, start a DFS on the transpose graph.
 *
 *    6. All vertices reached in one DFS of the transpose graph belong
 *       to the same Strongly Connected Component.
 *
 *    7. Count each DFS started in the transpose graph as one SCC.
 *       Time Complexity: O(V + E), Space Complexity: O(V + E).
 */

class Solution {
  public:
    void dfs1(int node, vector<vector<int>>& adj,
              vector<bool>& vis, stack<int>& st) {

        vis[node] = true;

        for (int nei : adj[node]) {
            if (!vis[nei]) {
                dfs1(nei, adj, vis, st);
            }
        }

        st.push(node);
    }

    void dfs2(int node, vector<vector<int>>& rev,
              vector<bool>& vis) {

        vis[node] = true;

        for (int nei : rev[node]) {
            if (!vis[nei]) {
                dfs2(nei, rev, vis);
            }
        }
    }

    int countSCC(vector<vector<int>>& adj) {
        int V = adj.size();

        vector<bool> vis(V, false);
        stack<int> st;

        // Step 1: Store vertices by finishing time
        for (int i = 0; i < V; i++) {
            if (!vis[i]) {
                dfs1(i, adj, vis, st);
            }
        }

        // Step 2: Build transpose graph
        vector<vector<int>> rev(V);

        for (int i = 0; i < V; i++) {
            for (int nei : adj[i]) {
                rev[nei].push_back(i);
            }
        }

        // Step 3: Reset visited array
        fill(vis.begin(), vis.end(), false);

        int count = 0;

        // Step 4: Find SCCs in transpose graph
        while (!st.empty()) {
            int node = st.top();
            st.pop();

            if (!vis[node]) {
                dfs2(node, rev, vis);
                count++;
            }
        }

        return count;
    }
};

// Key Points
// 1. Uses Kosaraju's Algorithm.
// 2. First DFS stores nodes according to finishing times.
// 3. Transpose graph reverses all directed edges.
// 4. Second DFS is performed on the transpose graph.
// 5. Each DFS in the transpose graph identifies one SCC.
// 6. Works only for directed graphs.
// 7. Runs in O(V + E) time with O(V + E) extra space.