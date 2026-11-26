/*
 * 히스토그램에서 가장 큰 직사각형과 쿼리
 * BOJ 16977
 *
 * parallel binary search, segment tree (maximum subarray sum monoid)
 * Date: 2024.3.7
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct S {
    ll sum, lmx, rmx, mx;
    S(ll v = 0) : sum(v), lmx(v), rmx(v), mx(v) {}
};
S op(S l, S r) {
    S s;
    s.sum = l.sum + r.sum;
    s.lmx = max(l.lmx, l.sum + r.lmx);
    s.rmx = max(r.rmx, r.sum + l.rmx);
    s.mx = max(max(l.mx, r.mx), l.rmx + r.lmx);
    return s;
}
S e() { return S(-1e9); }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<ii> v;
    vector<int> hs;
    for (int i = 1; i <= N; ++i) {
        int h; cin >> h;
        v.emplace_back(h, i);
        hs.push_back(h);
    }
    sort(v.begin(), v.end(), greater<ii>());

    sort(hs.begin(), hs.end());
    hs.erase(unique(hs.begin(), hs.end()), hs.end());
    for (auto& [h, i] : v) {
        h = lower_bound(hs.begin(), hs.end(), h) - hs.begin();
    }
    const int H = hs.size();

    int Q; cin >> Q;
    struct query { int l, r, w; };
    vector<query> que(Q);
    for (auto& [l, r, w] : que) cin >> l >> r >> w;

    vector<ii> ans(Q);
    for (auto& [lo, hi] : ans) lo = -1, hi = H;

    vector<vector<int>> bucket(H);

    bool again = true;
    while (again) {
        again = false;

        for (int h = 0; h < H; ++h) bucket[h].clear();
        for (int q = 0; q < Q; ++q) {
            auto [lo, hi] = ans[q];
            if (lo+1 < hi) bucket[(lo+hi)>>1].push_back(q);
        }

        segment_tree<S, op, e> segt(N+1);

        for (int st = 0, en = 0; st < N; st = en) {
            int h = v[st].first;
            while (en < N && h == v[en].first) ++en;
            for (int k = st; k < en; ++k) {
                segt.set(v[k].second, S(1));
            }

            for (int q : bucket[h]) {
                const auto& [l, r, w] = que[q];
                ll ret = segt.prod(l, r+1).mx;
                auto& [lo, hi] = ans[q];
                (ret >= w ? lo : hi) = h;
                again = again || (lo+1 < hi);
            }
        }
    }

    for (auto [lo, hi] : ans) cout << hs[lo] << '\n';
    return 0;
}
