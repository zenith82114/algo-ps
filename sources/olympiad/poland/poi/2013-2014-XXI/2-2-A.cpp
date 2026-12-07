/*
 * Polish Olympiad in Informatics, POI 2013/2014, Stage 2 Day 2
 * A. Little Bird
 * BOJ 10129
 *
 * DP, deque range max
 * Date: 2026.12.7
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> h(n); for (int& x : h) cin >> x;
    vector<int> dp(n);

    int m; cin >> m;
    while (m--) {
        int k; cin >> k;
        dp[0] = 0;
        deque<int> q; q.push_back(0);
        for (int i = 1; i < n; ++i) {
            if (!q.empty() && q.front() < i - k) q.pop_front();
            dp[i] = dp[q.front()] + (h[q.front()] <= h[i]);
            while (!q.empty() &&
                (dp[q.back()] > dp[i] ||
                (dp[q.back()] == dp[i] && h[q.back()] <= h[i]))) q.pop_back();
            q.push_back(i);
        }
        cout << dp[n-1] << '\n';
    }

    return 0;
}
