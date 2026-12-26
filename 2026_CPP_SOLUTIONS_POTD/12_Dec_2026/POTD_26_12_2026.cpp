// Minimum Deques to Sort an Array

/*
 *    1. The problem asks to find the minimum number of deques required
 *       to arrange the given array in sorted order.
 *
 *    2. Create a sorted copy of the array.
 *       - Use coordinate compression to map each element to its sorted position.
 *
 *    3. Maintain a set named seen to store the sorted positions
 *       of elements processed so far.
 *
 *    4. For each element, find its position x in the sorted array.
 *       - Use lower_bound() to locate x.
 *       - Use seen.lower_bound(x) to find the nearest processed positions.
 *
 *    5. If both a smaller and a larger processed position exist,
 *       create an interval between them.
 *       - interval = {lower, higher - 1}.
 *
 *    6. Sort all intervals by their ending positions.
 *       - Use a greedy approach to select the minimum number of cut positions.
 *       - If the previous cut does not cover the current interval,
 *         create a new cut at its right endpoint.
 *
 *    7. Return cuts + 1 as the minimum number of deques required.
 *       Time Complexity: O(n log n), Space Complexity: O(n).
 */

class Solution {
public:
    int minDeques(vector<int>& arr) {
        // code here

        int n = arr.size();

        vector<int> sorted = arr;
        sort(sorted.begin(), sorted.end());

        set<int> seen;
        vector<pair<int, int>> intervals;

        for (int num : arr) {

            int x = lower_bound(sorted.begin(), sorted.end(), num)
                    - sorted.begin();

            auto it = seen.lower_bound(x);

            if (it != seen.begin() && it != seen.end()) {

                int higher = *it;
                int lower = *prev(it);

                intervals.push_back({lower, higher - 1});
            }

            seen.insert(x);
        }

        // Sort intervals by ending position
        sort(intervals.begin(), intervals.end(),
             const auto& a, const auto& b {
                 return a.second < b.second;
             });

        int cuts = 0;
        int lastCut = -1;

        // Greedily select minimum cuts
        for (auto& interval : intervals) {

            int left = interval.first;
            int right = interval.second;

            if (lastCut < left) {
                lastCut = right;
                cuts++;
            }
        }

        return cuts + 1;
    }
};

// Key Points
// 1. Uses sorting and coordinate compression to identify element positions.
// 2. Maintains a set of previously processed sorted positions.
// 3. lower_bound() efficiently locates neighboring processed positions.
// 4. Intervals represent constraints on possible deque boundaries.
// 5. Sorts intervals by their right endpoints for greedy processing.
// 6. Minimum deque count is calculated as cuts + 1.
// 7. Runs in O(n log n) time with O(n) extra space.