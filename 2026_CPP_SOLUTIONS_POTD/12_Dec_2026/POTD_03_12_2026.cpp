// M-Coloring Problem

/*
 *    1. The problem asks whether it is possible to color all vertices of a graph
 *       using at most m colors such that no two adjacent vertices have the same color.
 *
 *    2. Use Backtracking to try assigning colors to vertices one by one.
 *
 *    3. Before assigning a color, check whether it is safe:
 *       - None of the adjacent vertices should already have the same color.
 *
 *    4. For each vertex, try all colors from 1 to m.
 *
 *    5. If a valid color is found:
 *       - Assign the color.
 *       - Recursively color the next vertex.
 *
 *    6. If coloring the remaining graph fails:
 *       - Remove the assigned color (backtrack).
 *       - Try the next available color.
 *
 *    7. If all vertices are successfully colored, return true.
 *       Time Complexity: O(m^n), Space Complexity: O(n).
 */

class Solution {
public:
    bool isSafe(int node, int color,
                vector<vector<int>>& adj,
                vector<int>& colors) {

        for (int nei : adj[node]) {
            if (colors[nei] == color) {
                return false;
            }
        }

        return true;
    }

    bool solve(int node, int n, int m,
               vector<int>& colors,
               vector<vector<int>>& adj) {

        if (node == n) {
            return true;
        }

        for (int c = 1; c <= m; c++) {

            if (isSafe(node, c, adj, colors)) {

                colors[node] = c;

                if (solve(node + 1, n, m, colors, adj)) {
                    return true;
                }

                colors[node] = 0; // Backtrack
            }
        }

        return false;
    }

    bool graphColoring(vector<vector<int>>& adj, int m) {
        int n = adj.size();

        vector<int> colors(n, 0);

        return solve(0, n, m, colors, adj);
    }
};

// Key Points
// 1. Uses Backtracking to explore all valid color assignments.
// 2. colors[i] stores the assigned color of vertex i.
// 3. isSafe() checks adjacency constraints.
// 4. Tries colors from 1 to m for every vertex.
// 5. Backtracks whenever a coloring choice leads to failure.
// 6. Returns true if all vertices are colored successfully.
// 7. Runs in O(m^n) time with O(n) recursion space.