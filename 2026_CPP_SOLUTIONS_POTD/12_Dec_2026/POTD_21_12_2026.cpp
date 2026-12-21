// Original Array from Prefix Sums
/*
 *    1. The problem asks to reconstruct the original array
 *       from a given prefix sum array presum.
 *
 *    2. A prefix sum array stores the cumulative sum of elements
 *       from the beginning of the original array.
 *
 *    3. The first element of the original array is the same
 *       as the first element of the prefix sum array.
 *       - res[0] = presum[0].
 *
 *    4. For every remaining element, subtract the previous
 *       prefix sum from the current prefix sum.
 *       - res[i] = presum[i] - presum[i-1].
 *
 *    5. Initialize a result vector res to store the
 *       reconstructed original array.
 *
 *    6. Traverse the prefix sum array starting from index 1.
 *       - Calculate the difference between consecutive
 *         prefix sums.
 *       - Store each calculated element in res.
 *
 *    7. Return res as the reconstructed original array.
 *       Time Complexity: O(n), Space Complexity: O(n).
 */
class Solution {
public:
    vector<int> decodeArray(vector<int> &presum) {
        vector<int> res;

        if (presum.empty())
            return res;

        res.push_back(presum[0]);

        for (int i = 1; i < presum.size(); i++) {
            res.push_back(presum[i] - presum[i - 1]);
        }

        return res;
    }
};

// Key Points
// 1. Reconstructs the original array from prefix sums.
// 2. The first element remains unchanged.
// 3. Each remaining element is the difference of consecutive prefix sums.
// 4. Uses a single traversal of the prefix sum array.
// 5. Stores reconstructed elements in a result vector.
// 6. Handles empty input safely.
// 7. Runs in O(n) time with O(n) extra space.