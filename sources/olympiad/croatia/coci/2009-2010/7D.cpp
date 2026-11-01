/*
 * Croatian Open Competition in Informatics, COCI 2009/2010, Contest #7
 * D. SVEMIR
 * QOJ 17057
 *
 * minimum spanning tree
 * Date: 2026.11.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;

struct point { int id, pos[3]; };

struct edge {
    int i, j, d;

    bool operator<(const edge& other) const {
        return d > other.d;
    };
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<point> points(N);
    for (int i = 0; i < N; ++i) {
        auto& p = points[i];
        p.id = i;
        cin >> p.pos[0] >> p.pos[1] >> p.pos[2];
    }

    priority_queue<edge> pq;
    for (int d = 0; d < 3; ++d) {
        sort(points.begin(), points.end(), [d](const point& p, const point& q) {
            return p.pos[d] < q.pos[d];
        });
        for (int i = 1; i < N; ++i) {
            auto& p1 = points[i], & p2 = points[i - 1];
            pq.push({p1.id, p2.id, p1.pos[d] - p2.pos[d]});
        }
    }

    union_find dsu(N);
    int cnt = N - 1;
    ll ans = 0;
    while (cnt) {
        auto& e = pq.top();
        if (!dsu.same(e.i, e.j)) {
            dsu.merge(e.i, e.j);
            ans += e.d;
            cnt--;
        }
        pq.pop();
    }
    cout << ans << '\n';

    return 0;
}
