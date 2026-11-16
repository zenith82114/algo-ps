#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<998244353>;

struct point {
    int a, b;
    mint c;
    bool operator<(const point& o) const { return a < o.a; }
};
struct query {
    int x, y, sign, id;
    bool operator<(const query& o) const { return x < o.x; }
};

struct vec4 {
    mint c, ac, bc, abc;

    constexpr vec4& operator+=(vec4 o) {
        c += o.c;
        ac += o.ac;
        bc += o.bc;
        abc += o.abc;
        return *this;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<point> pnt; pnt.reserve(4*n);
    for (int i = 0; i < n; ++i) {
        int x1, y1, x2, y2; mint w;
        cin >> x1 >> y1 >> x2 >> y2 >> w;
        pnt.push_back({x1, y1,  w});
        pnt.push_back({x1, y2, -w});
        pnt.push_back({x2, y1, -w});
        pnt.push_back({x2, y2,  w});
    }
    vector<query> que; que.reserve(4*q);
    for (int j = 0; j < q; ++j) {
        int x1, y1, x2, y2; cin >> x1 >> y1 >> x2 >> y2;
        que.push_back({x1, y1, +1, j});
        que.push_back({x1, y2, -1, j});
        que.push_back({x2, y1, -1, j});
        que.push_back({x2, y2, +1, j});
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

    fenwick_tree<vec4> fw(sy.size());

    vector<mint> ans(q, 0);

    int i = 0;
    for (int l = 0, r = 0; l < 4*q; l = r) {
        int x = que[l].x;

        for (; i < 4*n && pnt[i].a < x; ++i) {
            auto [a, b, c] = pnt[i];
            fw.add(enc(b), {c, a*c, b*c, a*(b*c)});
        }
        for (; r < 4*q && que[r].x == x; ++r) {
            auto [x, y, sign, id] = que[r];
            auto [c, ac, bc, abc] = fw.sum(enc(y)-1);
            auto d = abc - bc*x - ac*y + c*x*y;
            ans[id] += sign * d;
        }
    }

    for (mint a : ans) cout << a << '\n';
    return 0;
}
