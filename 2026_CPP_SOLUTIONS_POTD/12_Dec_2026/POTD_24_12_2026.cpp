// Longest Subarray with Maximum Element Equalization

/*
 *    1. The problem asks to find the length of the longest subarray
 *       that can be made equal by increasing elements using at most k operations.
 *
 *    2. Use a sliding window technique with two pointers:
 *       - left represents the starting index.
 *       - right represents the ending index.
 *
 *    3. Maintain a running sum of elements inside the current window.
 *
 *    4. Use a deque to efficiently maintain the index of the maximum
 *       element in the current window.
 *       - The deque stores indices in decreasing order of their values.
 *       - Remove smaller or equal elements from the back.
 *       - The front always contains the index of the maximum element.
 *
 *    5. For every new element:
 *       - Add arr[right] to the running sum.
 *       - Remove indices from the back whose values are less than
 *         or equal to arr[right].
 *       - Insert the current index into the deque.
 *
 *    6. Calculate the number of operations required to make every
 *       element in the current window equal to its maximum:
 *
 *       Operations = maxElement * windowSize - sum
 *
 *    7. If the required operations exceed k:
 *       - Shrink the window by moving left forward.
 *       - Remove the left index from the deque if it is the maximum.
 *       - Subtract the outgoing element from the running sum.
 *
 *    8. Update the answer with the maximum valid window length.
 *
 *    9. Return the maximum length obtained.
 *
 *       Time Complexity: O(n)
 *       Space Complexity: O(n)
 */

class Solution {
  public:
    int longestEqualK(vector<int> &arr, int k) {
        // code here
        int n = arr.size();
        int left = 0, ans = 0;
        long long sum = 0;
        deque<int> dq;

        for (int right = 0; right < n; right++) {
            sum += arr[right];

            while (!dq.empty() && arr[dq.back()] <= arr[right]) {
                dq.pop_back();
            }

            dq.push_back(right);

            while (1LL * arr[dq.front()] * (right - left + 1) - sum > k) {

                if (dq.front() == left) {
                    dq.pop_front();
                }

                sum -= arr[left];
                left++;
            }

            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};

// Key Points
// 1. Uses the sliding window technique with two pointers.
// 2. Maintains the window sum for efficient calculations.
// 3. Uses a monotonic decreasing deque to track the maximum element.
// 4. The maximum element is always available at the front of the deque.
// 5. Calculates the operations required using maxElement * windowSize - sum.
// 6. Shrinks the window whenever the required operations exceed k.
// 7. Updates the maximum valid subarray length.
// 8. Runs in O(n) time because each index enters and leaves the deque at most once.
// 9. Uses O(n) extra space in the worst case.