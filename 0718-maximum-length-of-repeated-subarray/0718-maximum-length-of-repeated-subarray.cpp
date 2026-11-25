#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int findLength(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();
        int m = nums2.size();
        
        // Space-optimized 1D DP table
        vector<int> dp(m + 1, 0);
        int maxLen = 0;
        
        for (int i = 1; i <= n; ++i) {
            // Iterate backwards to prevent overwriting dp[j - 1] from the previous row
            for (int j = m; j >= 1; --j) {
                if (nums1[i - 1] == nums2[j - 1]) {
                    dp[j] = dp[j - 1] + 1;
                    maxLen = max(maxLen, dp[j]);
                } else {
                    dp[j] = 0; // Reset because subarrays must be contiguous
                }
            }
        }
        
        return maxLen;
    }
};