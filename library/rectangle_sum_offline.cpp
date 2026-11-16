#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct point {
    int x, y, w;
    bool operator<(const point& o) const { return x < o.x; }
};
struct query {
    int x, y1, y2, sign, id;
    bool operator<(const query& o) const { return x < o.x; }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<point> pnt(n);
    for (auto& [x, y, w] : pnt) cin >> x >> y >> w;
    vector<query> que; que.reserve(2*q);
    for (int j = 0; j < q; ++j) {
        int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        que.push_back({x1, y1, y2, -1, j});
        que.push_back({x2, y1, y2, +1, j});
    }
    sort(pnt.begin(), pnt.end());
    sort(que.begin(), que.end());

    vector<int> sy {INT_MIN, INT_MAX};
    for (auto& [x, y, w] : pnt) sy.push_back(y);
    sort(sy.begin(), sy.end());
    sy.erase(unique(sy.begin(), sy.end()), sy.end());

    auto enc = [&](int y) {
        return lower_bound(sy.begin(), sy.end(), y) - sy.begin();
    };

    fenwick_tree<ll> fw(sy.size());

    vector<ll> ans(q, 0);

    int i = 0;
    for (int l = 0, r = 0; l < 2*q; l = r) {
        int x = que[l].x;

        for (; i < n && pnt[i].x < x; ++i) {
            auto [_, y, w] = pnt[i];
            fw.add(enc(y), w);
        }
        for (; r < 2*q && que[r].x == x; ++r) {
            auto [_, y1, y2, sign, id] = que[r];
            ans[id] += sign * fw.sum(enc(y1), enc(y2)-1);
        }
    }

    for (ll a : ans) cout << a << '\n';
    return 0;
}
