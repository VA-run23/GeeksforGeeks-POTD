// Nth Term in Product of Previous K Terms Series

/*
 *    1. The problem asks to find the nth term of a sequence where each term
 *       is the product of the previous k terms.
 *
 *    2. The first k terms are given in arr.
 *       - If n < k, return arr[n] directly.
 *
 *    3. Use Dynamic Programming (DP) to store the generated sequence.
 *       - dp[i] represents the value of the ith term modulo 1e9+7.
 *
 *    4. Maintain a sliding window product of the previous k terms.
 *       - prod stores the product of non-zero elements.
 *       - zeros stores the number of zero elements in the window.
 *
 *    5. For each new term:
 *       - If zeros > 0, the product is 0.
 *       - Otherwise, the product equals prod.
 *
 *    6. Update the sliding window:
 *       - Remove the oldest element using its modular inverse.
 *       - Add the newly generated term to the product.
 *       - Update the zero count whenever necessary.
 *
 *    7. Return dp[n] as the required nth term.
 *       Time Complexity: O(n log MOD), Space Complexity: O(n).
 */

class Solution {
public:
    const long long MOD = 1e9 + 7;

    long long modPow(long long base, long long exp) {
        long long res = 1;
        base %= MOD;

        while (exp > 0) {
            if (exp & 1)
                res = (res * base) % MOD;

            base = (base * base) % MOD;
            exp >>= 1;
        }

        return res;
    }

    int findNthTerm(int n, vector<int>& arr) {
        // code here

        int k = arr.size();

        if (n < k)
            return arr[n] % MOD;

        vector<long long> dp(n + 1);

        long long prod = 1;
        int zeros = 0;

        for (int i = 0; i < k; i++) {
            dp[i] = arr[i] % MOD;

            if (dp[i] == 0)
                zeros++;
            else
                prod = (prod * dp[i]) % MOD;
        }


        for (int i = k; i <= n; i++) {

            dp[i] = (zeros > 0) ? 0 : prod;

            long long oldest = dp[i - k];

            if (oldest == 0)
                zeros--;
            else
                prod = (prod * modPow(oldest, MOD - 2)) % MOD;

            if (dp[i] == 0)
                zeros++;
            else
                prod = (prod * dp[i]) % MOD;
        }

        return (int)dp[n];
    }
};

// Key Points
// 1. Uses DP to generate terms based on the previous k elements.
// 2. Maintains a sliding window product for efficient computation.
// 3. prod stores the product of all non-zero elements in the window.
// 4. zeros tracks zero elements to handle zero products correctly.
// 5. Modular inverse removes the oldest non-zero element efficiently.
// 6. Uses binary exponentiation to calculate modular inverses.
// 7. Runs in O(n log MOD) time with O(n) extra space.