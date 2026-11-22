class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        vector<int> dp(n + 1);
       
        dp[0] = 0;
        if (n >= 1) dp[1] = costs[0] + dp[0] + 1;
        if (n >= 2) dp[2] = costs[1] + min(dp[1] + 1, dp[0] + 4);

        for (int i = 3; i <= n; i++) {
            int jump1 = dp[i - 1] + 1;
            int jump2 = dp[i - 2] + 4;
            int jump3 = dp[i - 3] + 9;

            dp[i] = costs[i - 1] + min({jump1, jump2, jump3});
        }

        return dp[n];
    }
};