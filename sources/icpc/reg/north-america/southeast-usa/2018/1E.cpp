/*
 * ICPC, Regionals, North America, 2018 Southeast USA Regional Programming Contest, Division 1
 * E. Inversions
 * ICPC, Regionals, North America, 2018 Pacific Northwest Region Programming Contest, Division 1
 * I. Inversions
 * BOJ 16418
 *
 * DP, convex hull trick
 * Date: 2026.12.14
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr ll INF = 1e15;

struct line {
    ll y0, m;
    ll operator()(ll x) const { return y0 + m*x; }
};

ll cx(const line& f, const line& g) {
    return (g.y0 - f.y0)/(f.m - g.m);
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<int> a(n), z;
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        if (!a[i]) z.push_back(i);
    }
    int m = z.size();

    ll base = 0;
    {
        vector<int> cnt(k+1);
        for (int x : a) if (x) {
            base += cnt[x];
            for (int y = 1; y < x; ++y) ++cnt[y];
        }
    }

    vector<ll> S(m+1);
    vector<ll> dp(m+1, -INF), ndp(m+1);
    dp[0] = 0;

    for (int x = k; x > 0; --x) {
        int cnt = 0;
        for (int i = 0; i < n; ++i) cnt += (a[i] && a[i] < x);
        for (int i = 0, j = 0; i < n; ++i) {
            if (a[i]) cnt += (a[i] > x) - (a[i] < x);
            else S[j+1] = S[j] + cnt, ++j;
        }

        deque<line> h; int sz = 0;
        for (int i = 0; i <= m; ++i) {
            line f(dp[i] - S[i] - (ll)i*i, i);
            while (sz > 1 && cx(h[sz-1], h[sz-2]) >= cx(f, h[sz-1])) {
                h.pop_back(); --sz;
            }
            h.push_back(f); ++sz;

            while (sz > 1 && h[0](i) <= h[1](i)) {
                h.pop_front(); --sz;
            }
            ndp[i] = S[i] + h[0](i);
        }
        dp.swap(ndp);
    }

    cout << base + dp[m];
    return 0;
}
