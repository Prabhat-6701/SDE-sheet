class Solution {
public:
    long long maximumCoins(vector<vector<int>>& coins, int k) {
        int n = coins.size();

        sort(coins.begin(), coins.end());

        long long ans = 0;
        long long sum = 0;
        int j = 0;

        // Case 1: Window starts at a segment's left endpoint
        for (int i = 0; i < n; i++) {
            long long R = 1LL * coins[i][0] + k - 1;

            while (j < n && coins[j][1] <= R) {
                sum += 1LL * (coins[j][1] - coins[j][0] + 1)
                       * coins[j][2];
                j++;
            }

            long long total = sum;

            // Partial contribution of the next segment
            if (j < n && coins[j][0] <= R) {
                total += (R - coins[j][0] + 1) * coins[j][2];
            }

            ans = max(ans, total);

            if (j > i) {
                sum -= 1LL * (coins[i][1] - coins[i][0] + 1)
                       * coins[i][2];
            } else {
                j = i + 1;
            }
        }

        // Case 2: Window ends at a segment's right endpoint
        sum = 0;
        int i = 0;

        for (int j = 0; j < n; j++) {
            long long L = 1LL * coins[j][1] - k + 1;

            sum += 1LL * (coins[j][1] - coins[j][0] + 1)
                   * coins[j][2];

            while (i <= j && coins[i][1] < L) {
                sum -= 1LL * (coins[i][1] - coins[i][0] + 1)
                       * coins[i][2];
                i++;
            }

            long long total = sum;

            // Remove extra bags outside the window
            if (i <= j && coins[i][0] < L) {
                total -= (L - coins[i][0]) * coins[i][2];
            }

            ans = max(ans, total);
        }

        return ans;
    }
};