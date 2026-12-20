// Longest Common Substring

/*
 *    1. The problem asks to find the length of the longest common substring
 *       present in two given strings s1 and s2.
 *
 *    2. Unlike subsequences, substrings must contain consecutive characters
 *       in both strings.
 *
 *    3. Use Dynamic Programming (DP) to store the lengths of matching substrings.
 *       - dp[i][j] = length of the longest common substring ending at
 *         s1[i-1] and s2[j-1].
 *
 *    4. Initialize a DP table of size (n+1) × (m+1) with zeros.
 *       - The extra row and column handle empty string comparisons.
 *
 *    5. If characters match:
 *       - dp[i][j] = 1 + dp[i-1][j-1].
 *       - Extend the previous matching substring.
 *
 *    6. If characters do not match:
 *       - dp[i][j] = 0.
 *       - Update maxLen whenever a longer matching substring is found.
 *
 *    7. Return maxLen as the length of the longest common substring.
 *       Time Complexity: O(n * m), Space Complexity: O(n * m).
 */

class Solution {
public:
    int longCommSubstr(string& s1, string& s2) {
        int n = s1.length();
        int m = s2.length();

        vector<vector<int>> dp(n + 1, vector<int>(m + 1, 0));

        int maxLen = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {

                if (s1[i - 1] == s2[j - 1]) {
                    dp[i][j] = dp[i - 1][j - 1] + 1;
                    maxLen = max(maxLen, dp[i][j]);
                }
                else {
                    dp[i][j] = 0;
                }
            }
        }

        return maxLen;
    }
};

// Key Points
// 1. Uses Dynamic Programming to find the longest common substring.
// 2. Substrings must contain consecutive characters.
// 3. dp[i][j] stores the matching substring length ending at i-1 and j-1.
// 4. Matching characters extend the diagonal DP value by 1.
// 5. Mismatching characters reset the current DP value to 0.
// 6. maxLen tracks the longest matching substring found.
// 7. Runs in O(n * m) time with O(n * m) extra space.