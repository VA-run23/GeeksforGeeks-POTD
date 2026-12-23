// Largest Permutation with Corner Insertions

/*
 *    1. The problem asks to construct the lexicographically largest permutation
 *       by inserting each array element at either the front or back.
 *
 *    2. Use a deque to efficiently insert elements at both ends.
 *       - push_front() inserts at the beginning.
 *       - push_back() inserts at the end.
 *
 *    3. Traverse the array from left to right and process each element
 *       in its original order.
 *
 *    4. If the deque is empty or its front element is greater than arr[i],
 *       insert arr[i] at the back.
 *
 *    5. Otherwise, if arr[i] is greater than or equal to the front element,
 *       insert arr[i] at the front.
 *
 *    6. After processing all elements, extract them from the deque
 *       and store them in the answer vector.
 *
 *    7. Return the lexicographically largest permutation obtained.
 *       Time Complexity: O(n), Space Complexity: O(n).
 */

class Solution {
  public:
    vector<int> largestPermutation(vector<int> &arr) {
        // code here
        deque<int> d;
        int n = arr.size();
        vector<int> ans;

        for (int i = 0; i < n; ++i) {

            if (d.empty() || d.front() > arr[i]) {
                d.push_back(arr[i]);
            }
            else if (d.front() <= arr[i]) {
                d.push_front(arr[i]);
            }
        }

        while (!d.empty()) {
            ans.push_back(d.front());
            d.pop_front();
        }

        return ans;
    }
};

// Key Points
// 1. Uses a deque to support insertion at both ends.
// 2. Processes elements in their original order.
// 3. Larger elements are placed at the front whenever possible.
// 4. Smaller elements are inserted at the back.
// 5. Greedy placement maximizes the lexicographical order.
// 6. Extracts the final permutation from the deque.
// 7. Runs in O(n) time with O(n) extra space.