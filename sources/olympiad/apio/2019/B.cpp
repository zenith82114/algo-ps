/*
 * Asia-Pacific Informatics Olympiad, APIO 2019
 * B. Bridges
 * QOJ 185
 *
 * sqrt decomposition, rollback dsu
 * Date: 2026.11.1
 */

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
constexpr int MAXN = 5e4, MAXM = 1e5, MAXQ = 1e5;
constexpr double HPARAM = 3.;

struct edge { int x, y, w; } edg[MAXM];
struct query { int type, target, weight; } que[MAXQ];
int ans[MAXQ];

bitset<MAXM> upd;
vector<int> unions[MAXQ];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    for (int i = 0; i < m; ++i) {
        auto& ei = edg[i];
        cin >> ei.x >> ei.y >> ei.w; --ei.x; --ei.y;
    }
    int q; cin >> q;
    for (int i = 0; i < q; ++i) {
        auto& qi = que[i];
        cin >> qi.type >> qi.target >> qi.weight; --qi.target;
    }
    const int k = max(1, (int)round(HPARAM * sqrt((m*log2(m + 1) + n) / log2(n + 1)) + .5));

    for (int bs = 0, be = 0; bs < q; bs = be) {
        be = min(bs + k, q);

        vector<int> qids_1, qids_2, eids_const;

        for (int i = bs; i < be; ++i) {
            auto& qi = que[i];
            if (qi.type & 1) {
                qids_1.emplace_back(i);
                upd.set(qi.target);
            } else {
                qids_2.emplace_back(i);
            }
        }
        for (int i = 0; i < m; ++i) if (!upd[i]) eids_const.emplace_back(i);

        for (int i = bs; i < be; ++i) {
            auto& qi = que[i];
            if (qi.type & 1) edg[qi.target].w = qi.weight;
            else for (int j : qids_1) {
                if (edg[que[j].target].w >= qi.weight) {
                    unions[i].emplace_back(que[j].target);
                }
            }
        }

        sort(begin(qids_2), end(qids_2),
            [](int i, int j) { return que[i].weight > que[j].weight; });
        sort(begin(eids_const), end(eids_const),
            [](int i, int j) { return edg[i].w > edg[j].w; });

        rollback_union_find dsu(n);

        auto iter = begin(eids_const);
        for (int i : qids_2) {
            auto& qi = que[i];
            while (iter < end(eids_const) && edg[*iter].w >= qi.weight) {
                dsu.merge(edg[*iter].x, edg[*iter].y);
                ++iter;
            }
            int cnt = 0;
            for (int j : unions[i]) if (!dsu.same(edg[j].x, edg[j].y)) {
                ++cnt;
                dsu.merge(edg[j].x, edg[j].y);
            }
            ans[i] = dsu.get_size(qi.target);
            while (cnt--) dsu.rollback();
        }

        for (int i = bs; i < be; ++i) {
            if (que[i].type & 1) upd.reset(que[i].target);
            else unions[i].clear();
        }
    }

    for (int i = 0; i < q; ++i) if (ans[i]) cout << ans[i] << '\n';
    return 0;
}
