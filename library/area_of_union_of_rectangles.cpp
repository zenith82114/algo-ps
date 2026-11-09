#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

// `mn`: minimum count in range
// `len`: the total length of leaves whose counts are `mn`
struct S { int mn, len; };
S op(S a, S b) {
    if (a.mn != b.mn) return a.mn < b.mn ? a : b;
    return {a.mn, a.len + b.len};
}
S e() { return {INT_MAX, 0}; }
using F = int;
S Map(F f, S x) { return x.len ? S{x.mn + f, x.len} : x; }
F Compose(F f, F g) { return f + g; }
F Id() { return 0; }

struct rectangle_union_area {
    struct edge {
        int x, yl, yh;
        bool is_left;
        bool operator<(const edge &rhs) const {
            return x < rhs.x;
        }
    };
    vector<edge> edges;

    void add_rectangle(int xl, int yl, int xh, int yh) {
        edges.push_back({ xl, yl, yh, true });
        edges.push_back({ xh, yl, yh, false });
    }

    ll run() {
        vector<int> ys;
        for (auto& e : edges) {
            ys.push_back(e.yl);
            ys.push_back(e.yh);
        }
        sort(edges.begin(), edges.end());
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());

        vector<S> a;
        for (size_t i = 0; i+1 < ys.size(); ++i) a.push_back({0, ys[i+1] - ys[i]});
        lazy_segment_tree<S, op, e, F, Map, Compose, Id> segt(a);
        const int total = ys.empty() ? 0 : ys.back() - ys.front();

        auto covered = [&] {
            S s = segt.all_prod();
            return total - (s.mn == 0 ? s.len : 0);
        };

        auto enc = [&](int y) {
            return distance(ys.begin(), lower_bound(ys.begin(), ys.end(), y));
        };

        int x_pre = -1e9;
        ll ans = 0;
        for (auto& e : edges) {
            ans += (ll)covered() * (e.x - x_pre);
            x_pre = e.x;
            segt.apply(enc(e.yl), enc(e.yh), e.is_left ? +1 : -1);
        }
        return ans;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    rectangle_union_area soln;
    int n; cin >> n;
    while (n--) {
        int xl, yl, xh, yh; cin >> xl >> yl >> xh >> yh;
        soln.add_rectangle(xl, yl, xh, yh);
    }
    cout << soln.run();
    return 0;
}
