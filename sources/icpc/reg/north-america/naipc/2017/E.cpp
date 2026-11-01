/*
 * North American Invitational Programming Contest, NAIPC 2017
 * E. Blazing New Trails
 * QOJ 6448
 *
 * Aliens trick, minimum spanning tree
 * Date: 2026.11.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
const int MAXN = 2e5+4;
const ll INF = 1e18;

struct edge {
    int x, y, c;

    bool operator<(const edge& o) const { return c < o.c; }
};

int n;
bitset<MAXN> is_sp;
vector<edge> mixed, same;

pair<ll, int> mst(ll lmd) {
    int cnt = 0, mixed_cnt = 0;
    ll cost = 0;
    union_find dsu(n+1);

    size_t i = 0, j = 0;
    while (i < mixed.size() || j != same.size()) {
        ll c1 = (i < mixed.size() ? mixed[i].c + lmd : INF);
        ll c2 = (j < same.size()  ? same[j].c        : INF);
        auto& e = (c1 <= c2 ? mixed[i++] : same[j++]);

        if (!dsu.same(e.x, e.y)) {
            dsu.merge(e.x, e.y);
            ++cnt;
            if (c1 <= c2) { ++mixed_cnt; cost += e.c + lmd; }
            else cost += e.c;
        }
    }

    if (cnt < n-1) return { -1, -1 };
    return { cost, mixed_cnt };
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int m, k, w; cin >> n >> m >> k >> w;
    while (k--) { int x; cin >> x; is_sp.set(x); }
    while (m--) {
        int x, y, c; cin >> x >> y >> c;
        (is_sp[x] != is_sp[y] ? mixed : same).push_back({ x, y, c });
    }
    sort(begin(mixed), end(mixed));
    sort(begin(same), end(same));

    ll B = (ll)1e5*(n-1) + 1;
    int rmax = mst(-B).second;
    if (rmax == -1) { cout << -1; return 0; }
    int rmin = mst(+B).second;

    if (w < rmin || rmax < w) { cout << -1; return 0; }

    ll lo = -B, hi = +B;
    while (lo + 1 < hi) {
        ll mid = (lo + hi)/2;
        (mst(mid).second >= w ? lo : hi) = mid;
    }

    cout << (mst(lo).first - w*lo);
    return 0;
}
