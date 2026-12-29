// Minimum Subsets with Distinct Elements

/*
 *    1. The problem asks to divide the array into the minimum number of subsets
 *       such that each subset contains only distinct elements.
 *
 *    2. Observe that duplicate elements cannot belong to the same subset.
 *       - Every occurrence of a repeated element must be placed in a different subset.
 *
 *    3. Use a hash map to count the frequency of every element in the array.
 *
 *    4. Traverse the array and update the frequency of each element.
 *       - mp[num] stores the number of occurrences of num.
 *
 *    5. Maintain a variable ans to track the maximum frequency
 *       encountered among all elements.
 *
 *    6. The minimum number of subsets required equals the maximum frequency.
 *       - This ensures that no subset contains duplicate elements.
 *
 *    7. Return ans as the minimum number of subsets.
 *       Time Complexity: O(n), Space Complexity: O(n).
 */

class Solution {
  public:
    int minSubsets(vector<int> &arr) {
        // code here

        unordered_map<int, int> mp;
        int ans = 0;

        for (int num : arr) {
            mp[num]++;
            ans = max(ans, mp[num]);
        }

        return ans;
    }
};

// Key Points
// 1. Each subset must contain distinct elements.
// 2. Duplicate elements must be placed in different subsets.
// 3. Uses a hash map to count element frequencies.
// 4. mp[num] stores the frequency of each element.
// 5. Maximum frequency determines the minimum number of subsets.
// 6. Avoids explicitly constructing the subsets.
// 7. Runs in O(n) average time with O(n) extra space.