/*
 * International Olympiad in Informatics, IOI 2024, Day 1
 * A. Nile
 * BOJ 32266
 *
 * sweep, DSU
 * Date: 2026.12.13
 */

#include"nile.h"

#include<bits/stdc++.h>
#include"library/unionfind.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int INF = INT32_MAX/2;

std::vector<long long> calculate_costs(
    std::vector<int> W, std::vector<int> A,
    std::vector<int> B, std::vector<int> E
) {
    const int n = W.size();
    const int q = E.size();
    for (int i = 0; i < n; ++i) A[i] -= B[i];
    {
        vector<int> ord(n); iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int i, int j) {
            return W[i] < W[j];
        });
        auto reorder = [&](vector<int>& v) {
            vector<int> nv(v.size());
            for (int i = 0; i < n; ++i) nv[i] = v[ord[i]];
            v.swap(nv);
        };
        reorder(W); reorder(A); reorder(B);
    }

    union_find dsu(n);
    vector<int> left(n);
    vector<int> odd_min(n, INF), evn_min(n, INF), jmp_min(n, INF);
    for (int i = 0; i < n; ++i) {
        left[i] = i;
        (i&1 ? odd_min : evn_min)[i] = A[i];
    }

    auto get_cost = [&](int r) {
        assert(dsu.root(r) == r);
        if (dsu.get_size(r)%2 == 0) return 0;
        return min((left[r]&1 ? odd_min : evn_min)[r], jmp_min[r]);
    };

    vector<tuple<int,int,int>> ev;
    for (int i = 0; i < n; ++i) {
        if (i+1 < n) ev.emplace_back(W[i+1] - W[i], 1, i);
        if (i+2 < n) ev.emplace_back(W[i+2] - W[i], 2, i+1);
    }
    sort(ev.begin(), ev.end());
    vector<ii> que;
    for (int j = 0; j < q; ++j) que.emplace_back(E[j], j);
    sort(que.begin(), que.end());

    ll cost = accumulate(A.begin(), A.end(), 0ll);
    ll base_cost = accumulate(B.begin(), B.end(), 0ll);
    vector<ll> ans(q, base_cost);
    size_t ptr = 0;

    for (auto [d, j] : que) {
        for (; ptr < ev.size(); ++ptr) {
            auto [w, t, i] = ev[ptr];
            if (w > d) break;
            if (t == 1) {
                int x = dsu.root(i), y = dsu.root(i+1);
                if (x == y) continue;
                cost -= get_cost(x) + get_cost(y);
                int r = dsu.merge(x, y);
                left[r] = min(left[x], left[y]);
                odd_min[r] = min(odd_min[x], odd_min[y]);
                evn_min[r] = min(evn_min[x], evn_min[y]);
                jmp_min[r] = min(jmp_min[x], jmp_min[y]);
                cost += get_cost(r);
            } else {
                assert(dsu.same(i-1, i) && dsu.same(i, i+1));
                int r = dsu.root(i);
                cost -= get_cost(r);
                jmp_min[r] = min(jmp_min[r], A[i]);
                cost += get_cost(r);
            }
        }
        ans[j] += cost;
    }

    return ans;
}
