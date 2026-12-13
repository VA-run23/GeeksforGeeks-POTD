// Longest Cycle in a Special Graph

/*
 *    1. The problem asks to find the length of the longest cycle in a graph
 *       where each node has at most one outgoing edge.
 *
 *    2. Maintain a global visited array to avoid processing the same node
 *       multiple times.
 *
 *    3. For every unvisited node, start traversing along outgoing edges.
 *       - Store the step number at which each node is visited in the current traversal.
 *
 *    4. Use a hash map pos:
 *       - pos[node] = step when the node was first visited in the current path.
 *
 *    5. Continue moving to the next node until:
 *       - Reaching a dead end (-1), or
 *       - Reaching an already visited node.
 *
 *    6. If the current node exists in pos, a cycle is found.
 *       - Cycle length = currentStep - pos[node].
 *       - Update the maximum cycle length.
 *
 *    7. After processing all nodes:
 *       - Return the length of the longest cycle.
 *       - If no cycle exists, return -1.
 *       Time Complexity: O(V), Space Complexity: O(V).
 */

class Solution {
public:
    int longestCycle(vector<vector<int>>& adj) {
        int n = adj.size();

        vector<int> vis(n, 0);
        int ans = -1;

        for (int i = 0; i < n; i++) {

            if (vis[i])
                continue;

            unordered_map<int, int> pos;

            int node = i;
            int step = 0;

            while (node != -1 && !vis[node]) {

                vis[node] = 1;
                pos[node] = step++;

                node = adj[node].empty() ? -1 : adj[node][0];
            }

            if (node != -1 && pos.count(node)) {
                ans = max(ans, step - pos[node]);
            }
        }

        return ans;
    }
};

// Key Points
// 1. Each node has at most one outgoing edge.
// 2. Uses a global visited array to avoid reprocessing.
// 3. Tracks visit order within the current traversal.
// 4. Hash map stores the first step of each node.
// 5. Revisiting a node in the current path indicates a cycle.
// 6. Cycle length = current step - first occurrence step.
// 7. Runs in O(V) time with O(V) extra space.