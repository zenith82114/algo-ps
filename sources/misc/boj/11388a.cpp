/*
 * 제3회 kriiicon
 * ㄷ. 달리는 게임
 * BOJ 11388
 *
 * convex hull trick
 * Date: 2026.12.9
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct line {
    ll y0, m;
    ll eval(ll x) const { return y0 + m*x; }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ll> a(n+1);
    for (int i = 1; i <= n; ++i) cin >> a[i];

    ll S = 0, T = 0;
    vector<line> h {{0, 0}}; int sz = 1;
    for (int i = 1; i <= n+1; ++i) {
        S += a[i-1];
        T += (i-1) * a[i-1];

        while (sz > 1 && h[sz-1].eval(S) <= h[sz-2].eval(S)) {
            h.pop_back(); --sz;
        }
        ll L = h[sz-1].eval(S);
        h.emplace_back(L + i*S, -i); ++sz;
        if (i == n+1) cout << (T + L);
    }
    return 0;
}
