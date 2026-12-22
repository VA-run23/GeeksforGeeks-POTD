// Total Point Counts from Intervals

/*
 *    1. The problem asks to calculate the total points at every position
 *       after applying multiple range addition operations.
 *
 *    2. Each interval contains three values:
 *       - l = starting index.
 *       - r = ending index.
 *       - cnt = points to add to every index in [l, r].
 *
 *    3. Instead of updating every element in the interval,
 *       use the Difference Array technique for efficient range updates.
 *
 *    4. For each interval [l, r]:
 *       - Add cnt at index l to mark the start of the increment.
 *       - Subtract cnt at index r+1 to mark the end of the increment.
 *
 *    5. Check whether r+1 is within array bounds before subtracting.
 *       This prevents out-of-bounds access.
 *
 *    6. After processing all intervals, compute the prefix sum of ans.
 *       - Each prefix sum represents the total points at that index.
 *
 *    7. Return the final array containing total points at every position.
 *       Time Complexity: O(n + m), Space Complexity: O(n).
 */

class Solution {
  public:
    vector<int> pointCounts(int n, vector<vector<int>> &itrs) {
        // code here

        vector<int> ans(n, 0);

        for (vector<int> &itr : itrs) {
            int l = itr[0];
            int r = itr[1];
            int cnt = itr[2];

            ans[l] += cnt;

            if (r + 1 < n)
                ans[r + 1] -= cnt;
        }

        for (int i = 1; i < n; ++i) {
            ans[i] += ans[i - 1];
        }

        return ans;
    }
};

// Key Points
// 1. Uses the Difference Array technique for range updates.
// 2. Each interval adds cnt to all positions from l to r.
// 3. ans[l] += cnt marks the beginning of an update.
// 4. ans[r+1] -= cnt marks the end of an update.
// 5. Prefix sums reconstruct the final values at every index.
// 6. Avoids updating each element individually for every interval.
// 7. Runs in O(n + m) time with O(n) extra space.