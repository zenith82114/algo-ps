/*
 * University of Ulm Local Contest 2000
 * D. Mondriaan's Dream
 * BOJ 6569
 *
 * bitmask DP
 * Date: 2026.12.6
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

ll cache[12][12];

ll solve(int h, int w) {
    if (h & w & 1) return 0;
    if (h < w) swap(h, w);
    if (cache[h][w] != -1) return cache[h][w];

    vector<ll> dp(1<<w, 0), ndp(1<<w, 0);
    dp[0] = 1;

    for (int i = 0; i < h; ++i)
    for (int j = 0; j < w; ++j) {
        fill(ndp.begin(), ndp.end(), 0);

        for (int m = 0; m < 1<<w; ++m) {
            if (m & 1) ndp[m>>1] += dp[m];
            else {
                if (i+1 < h) ndp[(m>>1)|(1<<(w-1))] += dp[m];
                if (j+1 < w && (~m & 2)) ndp[(m>>1)|1] += dp[m];
            }
        }
        dp.swap(ndp);
    }

    return cache[h][w] = dp[0];
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    memset(cache, -1, sizeof cache);

    for (int h, w; cin >> h >> w && (h || w);) {
        cout << solve(h, w) << '\n';
    }
    return 0;
}
