// Initial Arrangement of Cards

/*
 *    1. The problem asks to find the initial arrangement of n cards such that
 *       performing the given rotation and removal operations produces cards
 *       in the order 1, 2, 3, ..., n.
 *
 *    2. Use a vector ans of size n to store the final arrangement.
 *       - Initially, all positions are set to 0.
 *
 *    3. Maintain a vector pos containing all available indices.
 *       - Initially, pos = {0, 1, 2, ..., n-1}.
 *
 *    4. Use idx to track the current position among the remaining indices.
 *       - For each card i, move forward by i positions cyclically.
 *
 *    5. Calculate the next position using:
 *       - idx = (idx + i) % pos.size().
 *       - Place card i at ans[pos[idx]].
 *
 *    6. Remove the occupied position from pos.
 *       - Adjust idx using modulo to keep it within the remaining positions.
 *       - Repeat until all cards are placed.
 *
 *    7. Return ans as the required initial arrangement of cards.
 *       Time Complexity: O(n²), Space Complexity: O(n).
 */

class Solution {
public:
    vector<int> rotation(int n) {
        // code here
        vector<int> ans(n, 0);
        vector<int> pos;

        for (int i = 0; i < n; i++) {
            pos.push_back(i);
        }

        int idx = 0;

        for (int i = 1; i <= n; i++) {

            idx = (idx + i) % pos.size();

            ans[pos[idx]] = i;

            pos.erase(pos.begin() + idx);

            if (!pos.empty()) {
                idx %= pos.size();
            }
        }

        return ans;
    }
};

// Key Points
// 1. Simulates the card rotation process using available positions.
// 2. ans stores the initial arrangement of cards.
// 3. pos maintains indices that have not been assigned a card.
// 4. idx tracks the current position among remaining indices.
// 5. Modulo handles circular movement through available positions.
// 6. Erasing a position prevents assigning multiple cards to the same index.
// 7. Runs in O(n²) time with O(n) extra space.