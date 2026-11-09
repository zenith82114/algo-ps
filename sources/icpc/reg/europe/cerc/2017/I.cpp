/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2017
 * I. Intrinsic Interval
 * QOJ 3066
 *
 * lazy segment tree, sweep line
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

array<int, MAXN> p, ip;
array<vector<ii>, MAXN> q;
array<ii, MAXN> ans;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 1; i <= n; ++i) {
        cin >> p[i];
        ip[p[i]] = i;
    }
    int m; cin >> m;
    for (int j = 1; j <= m; ++j) {
        int l, r; cin >> l >> r;
        q[r].emplace_back(l, j);
    }

    auto e = []() { return ii{}; };
    auto Map = [](int f, ii x) { x.first += f; return x; };

    lazy_segment_tree<ii, ranges::max, e,
                      int, Map, plus{}, integral_constant<int, 0>{}> segt(n+1);

    for (int i = 1; i <= n; ++i) segt.set(i, ii(i, i));

    priority_queue<ii> pq;
    for (int i = 1; i <= n; ++i) {
        if (p[i] > 1 && ip[p[i]-1] < i) segt.apply(1, ip[p[i]-1] +1, 1);
        if (p[i] < n && ip[p[i]+1] < i) segt.apply(1, ip[p[i]+1] +1, 1);

        for (const ii& lj : q[i]) pq.emplace(lj);
        while (!pq.empty()) {
            auto [l, j] = pq.top();
            auto [mx, amx] = segt.prod(1, l+1);
            if (mx != i) break;
            ans[j] = make_pair(amx, i);
            pq.pop();
        }
    }

    for (int j = 1; j <= m; ++j) {
        const auto& [l, r] = ans[j];
        cout << l << ' ' << r << '\n';
    }
    return 0;
}
