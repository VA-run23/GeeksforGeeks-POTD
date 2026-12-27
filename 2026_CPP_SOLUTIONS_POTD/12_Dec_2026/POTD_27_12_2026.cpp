// Lexicographically Largest Bitonic Sequence

/*
 *    1. The problem asks to construct the lexicographically largest bitonic
 *       sequence of length n using integers in the range [l, r].
 *
 *    2. A bitonic sequence first increases strictly and then decreases strictly.
 *       - The maximum element r acts as the peak of the sequence.
 *
 *    3. Calculate the maximum possible sequence length:
 *       - maxVal = 2 * (r - l) + 1.
 *       - If n > maxVal, return {-1} because construction is impossible.
 *
 *    4. Calculate the number of distinct values available:
 *       - cnt = r - l + 1.
 *       - Initialize rVal = cnt - 1 and lVal = 2.
 *
 *    5. Determine the length of the increasing portion.
 *       - Increase lVal until lVal + rVal >= n.
 *       - This helps maximize the initial elements lexicographically.
 *
 *    6. Construct the sequence in two parts:
 *       - Increasing part: from (r - lVal + 1) to r.
 *       - Decreasing part: from (r - 1) downwards until n elements are formed.
 *
 *    7. Return the constructed bitonic sequence.
 *       Time Complexity: O(n + (r - l)), Space Complexity: O(n).
 */

class Solution {
  public:
    vector<int> bitonicArray(int n, int l, int r) {
        // code here

        vector<int> ans;

        int maxVal = (2 * (r - l)) + 1;

        if (n > maxVal)
            return {-1};

        int cnt = r - l + 1;

        int rVal = cnt - 1;
        int lVal = 2;

        for (int i = 2; i <= cnt; i++) {
            lVal = i;

            if (lVal + rVal >= n)
                break;
        }

        // Construct increasing portion
        for (int i = r - lVal + 1; i <= r; i++) {
            ans.push_back(i);
            n--;
        }

        // Construct decreasing portion
        int i = r - 1;

        while (n) {
            ans.push_back(i);
            i--;
            n--;
        }

        return ans;
    }
};

// Key Points
// 1. Constructs a strictly increasing then strictly decreasing sequence.
// 2. Uses r as the peak to maximize lexicographical order.
// 3. Maximum possible length = 2 * (r - l) + 1.
// 4. Returns {-1} if the required length exceeds the maximum possible length.
// 5. lVal determines the number of elements in the increasing portion.
// 6. Remaining elements are appended in decreasing order.
// 7. Runs in O(n + (r - l)) time with O(n) extra space.