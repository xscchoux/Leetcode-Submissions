class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int N = items.size();

        sort(begin(items), end(items), [&](auto &a, auto &b) {
            return a[1] < b[1];
        });

        auto maxIt = max_element(begin(items), end(items), [](const auto &a, const auto &b) {
            return a[0] < b[0];
        });

        int mx = (*maxIt)[0];

        vector<int> freq(mx+1, 0);

        for (int i=0; i<N; i++) {
            freq[items[i][0]]++;
        }

        for (int num=1; num<=mx; num++) {
            for (int j=2*num; j<=mx; j+=num) {
                freq[num] += freq[j];
            }
        }

        int res = 0, minPrice = items[0][1];
        for (int i=0; i<N; i++) {
            if (items[i][1] >= 2*minPrice) {
                break;
            }
            // only consider the case we can get an extra copy
            int extraCnt = freq[items[i][0]] - 1;
            if (extraCnt == 0) continue;
            int take = min(extraCnt, budget/items[i][1]);
            res += 2*take;
            budget -= take*items[i][1];
        }

        res += budget/minPrice;

        return res;
    }
};