/*
 * JOI Open Contest, JOI Open Contest 2017
 * B. Bulldozer
 * QOJ 112
 *
 * bulldozer trick, segment tree (maximum subarray sum)
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;

struct point {
    int x, y, val;
    bool operator<(const point& oth) const {
        return tie(x, y) < tie(oth.x, oth.y);
    }
};

struct orient {
    int i, j;
    vec2<int> v;

    orient(int i, int j, const point& a, const point& b)
    : i{i}, j{j}, v(b.x - a.x, b.y - a.y) {}

    bool operator<(const orient& o) const {
        int c = ccw(v, o.v);
        return c ? c > 0 : tie(i, j) < tie(o.i, o.j);
    }
    bool operator==(const orient& o) const {
        return ccw(v, o.v) == 0;
    }
};

class seg_tree {
    struct node {
        ll t, p, s, a;
        node(ll x): t{x}, p{x}, s{x}, a{x} {}
    };
    vector<node> ar;
    int n;
    void pull(int i) {
        auto& c = ar[i];
        const auto& l = ar[i<<1];
        const auto& r = ar[i<<1|1];
        c.t = l.t + r.t;
        c.p = max(l.p, l.t + r.p);
        c.s = max(l.s + r.t, r.s);
        c.a = max({ l.a, r.a, l.s + r.p });
    }
public:
    seg_tree(int sz) {
        n = 1; while (n < sz) n <<= 1;
        ar.resize(n<<1, 0);
    }
    void set(int i, ll x) { ar[n|i] = node(x); }
    void build() {
        for (int i = n-1; i; --i) pull(i);
    }
    void update(int i, ll x) {
        set(i, x);
        for (i = (n|i)>>1; i; i >>= 1) pull(i);
    }
    ll query() { return ar[1].a; }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> pt(n);
    for (auto& [x, y, val] : pt) cin >> x >> y >> val;
    sort(pt.begin(), pt.end());
    if (n == 1) {
        cout << max(0, pt[0].val);
        return 0;
    }

    vector<orient> v;
    for (int i =   0; i < n; ++i)
    for (int j = i+1; j < n; ++j) {
        v.emplace_back(i, j, pt[i], pt[j]);
    }
    sort(v.begin(), v.end());

    vector<int> pos(n); iota(pos.begin(), pos.end(), 0);

    seg_tree segt(n);
    for (int i = 0; i < n; ++i) segt.set(i, pt[i].val);
    segt.build();

    const int nC2 = v.size();
    ll ans = 0;

    for (int st = 0, en = 0; st < nC2; st = en) {
        while (en < nC2 && v[st] == v[en]) ++en;
        for (int id = st; id < en; ++id) {
            int i = v[id].i, j = v[id].j;
            segt.update(pos[i], pt[pos[j]].val);
            segt.update(pos[j], pt[pos[i]].val);
            swap(pos[i], pos[j]);
            swap(pt[pos[i]], pt[pos[j]]);
        }
        ans = max(ans, segt.query());
    }
    cout << ans;
    return 0;
}
