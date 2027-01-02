// Count Subarrays with Maximum Element in Range [L, R]

/*
 *    1. The problem asks to count the number of subarrays whose maximum
 *       element lies within the given range [l, r].
 *
 *    2. Use two arrays to find the boundaries of each element:
 *       - left[i] stores the index of the nearest greater element
 *         on the left of index i.
 *       - right[i] stores the index of the nearest greater or equal
 *         element on the right of index i.
 *
 *    3. Find the left boundary using a monotonic decreasing stack.
 *       - Traverse the array from left to right.
 *       - Pop elements while arr[st.top()] <= arr[i].
 *       - If the stack is not empty, store st.top() in left[i].
 *       - Push the current index into the stack.
 *
 *    4. Find the right boundary using another monotonic stack.
 *       - Traverse the array from right to left.
 *       - Pop elements while arr[st1.top()] < arr[i].
 *       - If the stack is not empty, store st1.top() in right[i].
 *       - Push the current index into the stack.
 *
 *    5. For every element arr[i] within the range [l, r]:
 *       - Calculate the number of subarrays in which arr[i] is the
 *         selected maximum element.
 *       - Number of choices on the left = i - left[i].
 *       - Number of choices on the right = right[i] - i.
 *
 *    6. Calculate the contribution of each valid element:
 *       - val = (i - left[i]) * (right[i] - i).
 *       - Add val to ans.
 *
 *    7. Return ans as the total number of valid subarrays.
 *
 *    Time Complexity: O(n)
 *    Space Complexity: O(n)
 */

class Solution {
public:
    int countSubarrays(vector<int> &arr, int l, int r) {
        // code here
        int n = arr.size();

        vector<int> left(n, -1);
        stack<int> st;

        for (int i = 0; i < arr.size(); i++) {
            int ele = arr[i];

            while (!st.empty() && arr[st.top()] <= ele) {
                st.pop();
            }

            if (!st.empty())
                left[i] = st.top();

            st.push(i);
        }

        vector<int> right(n, n);
        stack<int> st1;

        for (int i = n - 1; i >= 0; i--) {
            int ele = arr[i];

            while (!st1.empty() && arr[st1.top()] < ele) {
                st1.pop();
            }

            if (!st1.empty())
                right[i] = st1.top();

            st1.push(i);
        }

        int ans = 0;

        for (int i = 0; i < arr.size(); i++) {
            if (arr[i] >= l && arr[i] <= r) {
                int val = ((i - left[i]) * (right[i] - i));

                ans += val;
            }
        }

        return ans;
    }
};

// Key Points
// 1. Uses monotonic stacks to find nearest greater elements.
// 2. left[i] stores the nearest strictly greater element's index on the left.
// 3. right[i] stores the nearest greater or equal element's index on the right.
// 4. Each valid element contributes subarrays where it is the selected maximum.
// 5. The contribution is calculated as (i - left[i]) * (right[i] - i).
// 6. Strict and non-strict comparisons handle duplicate maximum elements
//    without counting the same subarray multiple times.
// 7. Runs in O(n) time with O(n) extra space.