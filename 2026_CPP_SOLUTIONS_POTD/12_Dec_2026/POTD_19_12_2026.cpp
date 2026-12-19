// Minimize the Heights II

/*
 *    1. The problem asks to minimize the difference between the maximum and
 *       minimum heights after increasing or decreasing each height by k.
 *
 *    2. Sort the array in ascending order to simplify the selection of
 *       heights that should be increased or decreased.
 *
 *    3. Initially, calculate the difference without any modifications:
 *       - result = arr[n-1] - arr[0].
 *
 *    4. Consider increasing smaller heights and decreasing larger heights:
 *       - smallest = arr[0] + k.
 *       - largest = arr[n-1] - k.
 *
 *    5. Traverse every possible partition index i:
 *       - Elements from index 0 to i are increased by k.
 *       - Elements from index i+1 to n-1 are decreased by k.
 *
 *    6. For each partition, calculate:
 *       - minHeight = min(smallest, arr[i+1] - k).
 *       - maxHeight = max(largest, arr[i] + k).
 *       - Skip partitions producing negative heights.
 *       - Update result with the minimum difference found.
 *
 *    7. Return the minimum possible difference.
 *       Time Complexity: O(n log n), Space Complexity: O(1) excluding sorting space.
 */

class Solution {
  public:
    int getMinDiff(vector<int> &arr, int k) {
        // code here

        int n = arr.size();

        if (n == 1)
            return 0;

        sort(arr.begin(), arr.end());

        int result = arr[n - 1] - arr[0];

        int smallest = arr[0] + k;
        int largest = arr[n - 1] - k;

        for (int i = 0; i < n - 1; i++) {

            int minHeight = min(smallest, arr[i + 1] - k);
            int maxHeight = max(largest, arr[i] + k);

            if (minHeight < 0)
                continue;

            result = min(result, maxHeight - minHeight);
        }

        return result;
    }
};

// Key Points
// 1. Sorts the array to simplify height adjustments.
// 2. Initially stores the difference between maximum and minimum heights.
// 3. Smaller heights are increased while larger heights are decreased.
// 4. Every partition represents a possible combination of adjustments.
// 5. minHeight and maxHeight determine the range after modification.
// 6. Negative heights are not allowed and must be skipped.
// 7. Runs in O(n log n) time with O(1) auxiliary space excluding sorting.