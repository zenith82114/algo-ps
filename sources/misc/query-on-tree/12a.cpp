/*
 * 트리와 쿼리 12
 * QOJ 18815
 *
 * offline dynamic connectivity (DnC)
 * Date: 2026.11.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct interval { int x, y, s, e; };
vector<ii> que, unions[1<<18];

void add_util(int i, int s, int e, const interval& t) {
    if (t.e <= s || e <= t.s) return;
    if (t.s <= s && e <= t.e) unions[i].emplace_back(t.x, t.y);
    else {
        int mid = (s + e)/2;
        add_util(2*i,   s, mid, t);
        add_util(2*i+1, mid, e, t);
    }
}

void solve_util(int i, int s, int e, rollback_union_find& dsu) {
    int cnt = 0;
    for (auto [x, y] : unions[i]) if (!dsu.same(x, y)) {
        dsu.merge(x, y); ++cnt;
    }
    if (s + 1 == e) {
        auto [x, y] = que[s];
        cout << (dsu.same(x, y)) << '\n';
    } else {
        int mid = (s + e)/2;
        solve_util(2*i,   s, mid, dsu);
        solve_util(2*i+1, mid, e, dsu);
    }
    while (cnt--) dsu.rollback();
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    int q = 0;
    vector<interval> intv;
    {
        map<ii, int> mp;
        while (m--) {
            int t, x, y; cin >> t >> x >> y;
            if (x > y) swap(x, y);
            ii key(x, y);
            if (t == 1) mp.emplace(key, q);
            else if (t == 2) {
                if (mp[key] < q) intv.push_back({x, y, mp[key], q});
                mp.erase(key);
            } else {
                que.emplace_back(x, y);
                ++q;
            }
        }
        for (const auto& [key, v] : mp) {
            auto [x, y] = key;
            intv.push_back({x, y, v, q});
        }
    }

    for (const auto& t : intv) add_util(1, 0, q, t);
    rollback_union_find dsu(n+1);
    solve_util(1, 0, q, dsu);
    return 0;
}
