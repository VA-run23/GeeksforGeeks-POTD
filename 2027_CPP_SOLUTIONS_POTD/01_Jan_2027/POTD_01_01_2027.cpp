// Longest Non-Decreasing Subsequence

/*
 *    1. The problem asks to find the length of the longest non-decreasing
 *       subsequence in the given array.
 *
 *    2. A non-decreasing subsequence allows equal consecutive elements.
 *       - Each next element must be greater than or equal to the previous one.
 *
 *    3. Use the Patience Sorting technique with Binary Search.
 *       - Maintain a vector v to track the smallest possible tail values.
 *
 *    4. For each element i, use upper_bound() to find the first element
 *       in v that is strictly greater than i.
 *
 *    5. If upper_bound() returns v.end():
 *       - Append i to v because it can extend the subsequence.
 *
 *    6. Otherwise, replace the element at the found position with i.
 *       - This maintains smaller tail values for future extensions.
 *       - The vector v does not necessarily represent an actual subsequence.
 *
 *    7. Return v.size() as the length of the longest non-decreasing subsequence.
 *       Time Complexity: O(n log n), Space Complexity: O(n).
 */

class Solution {
public:
    int longestSubsequence(vector<int>& a) {
        // code here

        vector<int> v;

        for (int i : a) {

            int idx = upper_bound(v.begin(), v.end(), i) - v.begin();

            if (idx == v.size())
                v.push_back(i);
            else
                v[idx] = i;
        }

        return v.size();
    }
};

// Key Points
// 1. Uses Patience Sorting with Binary Search.
// 2. Finds the longest non-decreasing subsequence length.
// 3. upper_bound() allows duplicate elements to extend the subsequence.
// 4. Replaces larger tail values to improve future possibilities.
// 5. Vector v stores optimal tails, not necessarily the actual subsequence.
// 6. Preserves the original element order during processing.
// 7. Runs in O(n log n) time with O(n) extra space.