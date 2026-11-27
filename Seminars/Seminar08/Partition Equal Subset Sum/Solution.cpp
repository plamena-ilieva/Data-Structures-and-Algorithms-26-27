#include <algorithm>
#include <numeric>
#include <vector>

class Solution {
public:
    bool canPartition(std::vector<int>& nums) {
        std::vector<int> subset;
        return findPartition(nums, subset);
    }

    bool findPartition(const std::vector<int>& nums,
                       std::vector<int>& subset) {
        subset.clear();

        int total = std::accumulate(nums.begin(), nums.end(), 0);
        if (total % 2 != 0) {
            return false;
        }

        int target = total / 2;
        int n = static_cast<int>(nums.size());

        // dp[i][sum] tells us whether the first i elements can make sum.
        std::vector<std::vector<bool>> dp(
            n + 1, std::vector<bool>(target + 1, false));
        dp[0][0] = true;

        for (int i = 1; i <= n; ++i) {
            int value = nums[i - 1];

            for (int sum = 0; sum <= target; ++sum) {
                dp[i][sum] = dp[i - 1][sum];

                if (value <= sum) {
                    dp[i][sum] = dp[i][sum] || dp[i - 1][sum - value];
                }
            }
        }

        if (!dp[n][target]) {
            return false;
        }

        int remaining = target;
        for (int i = n; i > 0 && remaining > 0; --i) {
            int value = nums[i - 1];

            if (value <= remaining && dp[i - 1][remaining - value]) {
                subset.push_back(value);
                remaining -= value;
            }
        }

        std::reverse(subset.begin(), subset.end());
        return true;
    }
};
