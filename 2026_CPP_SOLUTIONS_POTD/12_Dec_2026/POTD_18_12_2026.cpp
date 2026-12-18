// Shortest Path in Weighted Undirected Graph (Lexicographically Smallest)

/*
 *    1. The problem asks to find the shortest path from src to dest.
 *       If multiple shortest paths exist, return the lexicographically smallest one.
 *
 *    2. Use Dijkstra's Algorithm twice:
 *       - First from src to calculate shortest distances from source.
 *       - Second from dest to calculate shortest distances from destination.
 *
 *    3. Maintain two distance arrays:
 *       - distSrc[i] = shortest distance from src to i.
 *       - distDest[i] = shortest distance from dest to i.
 *
 *    4. If distSrc[dest] is infinity, no path exists.
 *       - Return {-1}.
 *
 *    5. Start reconstructing the path from src.
 *       For every neighbor v of current node curr, check:
 *       - distSrc[curr] + w == distSrc[v].
 *       - distSrc[v] + distDest[v] == distSrc[dest].
 *
 *    6. Among all valid neighbors, choose the smallest numbered vertex.
 *       Continue until the destination is reached.
 *
 *    7. Return the constructed path.
 *       Time Complexity: O((V + E) log V), Space Complexity: O(V + E).
 */

class Solution {
public:
    vector<long long> dij(vector<vector<vector<int>>>& adj, int src) {

        int n = adj.size();
        const long long INF = LLONG_MAX;

        vector<long long> dist(n + 1, INF);

        priority_queue<
            pair<long long, int>,
            vector<pair<long long, int>>,
            greater<pair<long long, int>>
        > pq;

        dist[src] = 0;
        pq.push({0, src});

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();

            if (d > dist[u])
                continue;

            for (auto &e : adj[u - 1]) {
                int v = e[0];
                int w = e[1];

                if (d + w < dist[v]) {
                    dist[v] = d + w;
                    pq.push({dist[v], v});
                }
            }
        }

        return dist;
    }

    vector<int> shortestPath(vector<vector<vector<int>>> &adj, int src, int dest) {
        // Code here

        int n = adj.size();

        vector<long long> distSrc = dij(adj, src);
        vector<long long> distDest = dij(adj, dest);

        if (distSrc[dest] == LLONG_MAX)
            return {-1};

        vector<int> ans;

        int curr = src;
        ans.push_back(curr);

        while (curr != dest) {

            int smallest = INT_MAX;

            for (auto &e : adj[curr - 1]) {
                int v = e[0];
                int w = e[1];

                if (distSrc[v] == LLONG_MAX ||
                    distDest[v] == LLONG_MAX)
                    continue;

                if (distSrc[curr] + w == distSrc[v] &&
                    distSrc[v] + distDest[v] == distSrc[dest]) {

                    smallest = min(smallest, v);
                }
            }

            if (smallest == INT_MAX)
                return {-1};

            curr = smallest;
            ans.push_back(curr);
        }

        return ans;
    }
};

// Key Points
// 1. Uses Dijkstra's Algorithm twice to calculate shortest distances.
// 2. dij() computes shortest distances from a given source.
// 3. distSrc stores distances from src, while distDest stores distances from dest.
// 4. Both distance arrays identify edges belonging to shortest paths.
// 5. Greedily chooses the smallest valid neighboring vertex.
// 6. Returns {-1} if no path exists between src and dest.
// 7. Runs in O((V + E) log V) time with O(V + E) extra space.