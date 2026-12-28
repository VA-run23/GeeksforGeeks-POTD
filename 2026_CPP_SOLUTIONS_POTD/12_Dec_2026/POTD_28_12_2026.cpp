// Sum of Subarray Ranges

/*
 *    1. The problem asks to find the sum of ranges of all possible subarrays.
 *       - Range of a subarray = maximum element - minimum element.
 *
 *    2. Instead of generating every subarray, calculate the total contribution
 *       of each element as a maximum and as a minimum.
 *
 *    3. Use a Monotonic Stack to efficiently find the boundaries
 *       where each element acts as the maximum or minimum.
 *
 *    4. For maximum contribution:
 *       - Maintain a decreasing monotonic stack.
 *       - Pop elements when a greater or equal element is encountered.
 *       - Calculate the contribution of each popped element.
 *
 *    5. For minimum contribution:
 *       - Maintain an increasing monotonic stack.
 *       - Pop elements when a smaller or equal element is encountered.
 *       - Calculate the contribution of each popped element.
 *
 *    6. For each element arr[j], calculate its contribution:
 *       - Left choices = j - left.
 *       - Right choices = right - j.
 *       - Contribution = arr[j] * (j - left) * (right - j).
 *       - Final answer = sum of maximums - sum of minimums.
 *
 *    7. Time Complexity: O(n), Space Complexity: O(n).
 */

class Solution {
  public:
    int subarrayRanges(vector<int> &arr) {
        // code here
        int n = arr.size();
        stack<int> st;
        long long maxi = 0, mini = 0;

        // Calculate sum of subarray maximums
        for (int i = 0; i <= n; i++) {

            while (!st.empty() && (i == n || arr[st.top()] <= arr[i])) {

                int j = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                maxi += 1LL * arr[j] * (j - left) * (right - j);
            }

            if (i < n)
                st.push(i);
        }

        // Calculate sum of subarray minimums
        for (int i = 0; i <= n; i++) {

            while (!st.empty() && (i == n || arr[st.top()] >= arr[i])) {

                int j = st.top();
                st.pop();

                int left = st.empty() ? -1 : st.top();
                int right = i;

                mini += 1LL * arr[j] * (j - left) * (right - j);
            }

            if (i < n)
                st.push(i);
        }

        return maxi - mini;
    }
};

// Key Points
// 1. Uses monotonic stacks to calculate element contributions.
// 2. Subarray range = maximum element - minimum element.
// 3. Decreasing stack helps calculate maximum contributions.
// 4. Increasing stack helps calculate minimum contributions.
// 5. Number of subarrays contributed = (j - left) * (right - j).
// 6. Uses long long to handle large intermediate sums.
// 7. Runs in O(n) time with O(n) extra space.