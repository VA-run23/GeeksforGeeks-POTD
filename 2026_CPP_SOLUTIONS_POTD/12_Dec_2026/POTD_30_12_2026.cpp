// Bridge and Torch Problem

/*
 *    1. The problem asks to find the minimum time required for n people
 *       to cross a bridge using a single torch.
 *
 *    2. At most two people can cross the bridge at a time.
 *       - The crossing time equals the slower person's time.
 *       - The torch must be brought back for the next crossing.
 *
 *    3. Sort the crossing times in ascending order.
 *       - times[0] and times[1] are the two fastest people.
 *       - times[n-1] and times[n-2] are the two slowest people.
 *
 *    4. Handle the base cases:
 *       - n == 1: Return times[0].
 *       - n == 2: Return max(times[0], times[1]).
 *       - n == 3: Return times[0] + times[1] + times[2].
 *
 *    5. For n >= 4, consider two strategies:
 *       - Choice 1: Fastest person escorts both slowest people separately.
 *         Cost = 2 * times[0] + times[n-1] + times[n-2].
 *       - Choice 2: Two fastest people help the two slowest cross together.
 *         Cost = times[0] + 2 * times[1] + times[n-1].
 *
 *    6. Choose the minimum cost between the two strategies.
 *       - The two slowest people are now across the bridge.
 *       - Recursively solve the problem for the remaining n-2 people.
 *
 *    7. Return the minimum total crossing time.
 *       Time Complexity: O(n log n), Space Complexity: O(n) recursion stack.
 */

class Solution {
  public:
    int findMin(int n, vector<int> &times) {

        if (n == 1)
            return times[0];

        if (n == 2)
            return max(times[0], times[1]);

        if (n == 3)
            return times[0] + times[1] + times[2];

        int choice1 = 2 * times[0] + times[n - 1] + times[n - 2];

        int choice2 = times[0] + 2 * times[1] + times[n - 1];

        return min(choice1, choice2) + findMin(n - 2, times);
    }

    int minTime(vector<int> &times) {
        // code here
        sort(times.begin(), times.end());

        return findMin(times.size(), times);
    }
};

// Key Points
// 1. Uses sorting and a greedy recursive approach.
// 2. At most two people can cross the bridge together.
// 3. Crossing time is determined by the slower person.
// 4. Two strategies are considered for moving the slowest people.
// 5. Choose the minimum cost and recursively process the remaining people.
// 6. Base cases handle one, two, or three people directly.
// 7. Runs in O(n log n) time with O(n) recursion space.