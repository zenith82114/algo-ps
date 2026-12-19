/*
 * 수열과 쿼리 10
 * BOJ 13557
 *
 * prefix sum, static RMQ
 * Date: 2026.12.19
 */

#include<bits/stdc++.h>
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ll> psum(n+1);
    for (int i = 1; i <= n; ++i) {
        cin >> psum[i]; psum[i] += psum[i-1];
    }

    static_rmq<pair<ll, int>> psmn([&]() {
        vector<pair<ll, int>> v;
        for (int i = 0; i <= n; ++i) v.emplace_back(psum[i], i);
        return v;
    }());

    static_rmq<ll, greater<ll>> psmx(psum);

    vector<int> nxt(n+1);
    {
        vector<int> stk;
        for (int i = 0; i <= n; ++i) {
            while (!stk.empty() && psum[stk.back()] >= psum[i]) {
                nxt[stk.back()] = i;
                stk.pop_back();
            }
            stk.push_back(i);
        }
        for (int i : stk) nxt[i] = n;
    }

    static_rmq<ll, greater<ll>> bmx([&]() {
        vector<ll> b(n);
        for (int i = 0; i < n; ++i) b[i] = psmx.get(i+1, nxt[i]) - psum[i];
        return b;
    }());

    auto max_subarray_sum = [&](int l, int r) {
        ll ret = LLONG_MIN;
        int m = psmn.get(l-1, r).second;
        if (l <= m) ret = max(ret, bmx.get(l-1, m-1));
        if (m <  r) ret = max(ret, psmx.get(m+1, r) - psum[m]);
        return ret;
    };

    int q; cin >> q;
    while (q--) {
        int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        if (y1 < x2) {
            ll ans = psmx.get(x2, y2) - psmn.get(x1-1, y1-1).first;
            cout << ans << '\n';
        } else {
            ll c1 = psmx.get(x2, y2) - psmn.get(x1-1, x2-1).first;
            ll c2 = psmx.get(y1, y2) - psmn.get(x1-1, y1-1).first;
            ll c3 = max_subarray_sum(x2, y1);
            cout << max(max(c1, c2), c3) << '\n';
        }
    }

    return 0;
}
