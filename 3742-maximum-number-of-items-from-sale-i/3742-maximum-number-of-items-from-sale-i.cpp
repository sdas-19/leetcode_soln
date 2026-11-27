class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int max_factor = 0;
        for (const auto& item : items) {
            max_factor = max(max_factor, item[0]);
        }

        vector<int> freq(max_factor + 1, 0);
        for (const auto& item : items) {
            freq[item[0]]++;
        }

        vector<int> multiples_count(max_factor + 1, 0);
        for (int f = 1; f <= max_factor; ++f) {
            if (freq[f] > 0) {
                int total = 0;
                for (int m = f; m <= max_factor; m += f) {
                    total += freq[m];
                }
                multiples_count[f] = total - 1;
            }
        }

        vector<pair<int, int>> enriched;
        enriched.reserve(items.size());
        for (const auto& item : items) {
            enriched.push_back({item[1], 1 + multiples_count[item[0]]});
        }
        sort(enriched.begin(), enriched.end());

        vector<int> dp(budget + 1, -1);
        dp[0] = 0;
        int ans = 0;

        for (int i = (int)enriched.size() - 1; i >= 0; --i) {
            int price = enriched[i].first;
            int val = enriched[i].second;

            if (price > budget) {
                continue;
            }

            for (int w = 0; w <= budget - price; ++w) {
                if (dp[w] != -1) {
                    int cost = w + price;
                    int total_copies = dp[w] + val + (budget - cost) / price;
                    ans = max(ans, total_copies);
                }
            }

            for (int w = budget; w >= price; --w) {
                if (dp[w - price] != -1) {
                    dp[w] = max(dp[w], dp[w - price] + val);
                }
            }
        }

        return ans;
        
    }
};