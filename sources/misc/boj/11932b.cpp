/*
 * 트리와 K번째 수
 * BOJ 11932
 *
 * Euler tour, parallel binary search, segment tree
 * Date: 2026.3.13
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

vector<int> tree[MAXN];

vector<ii> et;
array<int, MAXN> eti, eto, dep, par;

void dfs(int x) {
    eti[x] = et.size();
    et.emplace_back(dep[x], x);
    for (int y : tree[x]) if (y != par[x]) {
        par[y] = x;
        dep[y] = dep[x] + 1;
        dfs(y);
        et.emplace_back(dep[x], x);
    }
    eto[x] = et.size();
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<int> tag(n+1);
    for (int x = 1; x <= n; ++x) cin >> tag[x];
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        tree[x].push_back(y);
        tree[y].push_back(x);
    }

    struct query { int x, y, k, w; };
    vector<query> que(m);
    vector<ii> ans(m);
    for (int i = 0; i < m; ++i) {
        auto& q = que[i];
        cin >> q.x >> q.y >> q.k;
        ans[i] = (q.x == q.y ? ii(-1, -1) : ii(0, n));
    }

    dfs(1);
    static_rmq<ii> rmq(et);

    auto lca = [&](int x, int y) {
        int l = eti[x], r = eti[y];
        if (l > r) swap(l, r);
        return rmq.get_min(l, r).second;
    };

    for (auto& q : que) q.w = lca(q.x, q.y);

    vector<int> tag_asc(n+1);
    iota(tag_asc.begin(), tag_asc.end(), 0);
    sort(tag_asc.begin()+1, tag_asc.end(),
        [&](int x, int y) { return tag[x] < tag[y]; });

    vector<vector<int>> bucket(n+1);

    for (int phase = 1; phase < n; phase *= 2) {
        for (int j = 1; j <= n; ++j) bucket[j].clear();

        bool early_exit = true;
        for (int i = 0; i < m; ++i) {
            auto [lo, hi] = ans[i];
            if (lo+1 < hi) {
                bucket[(lo + hi)/2].push_back(i);
                early_exit = false;
            }
        }
        if (early_exit) break;

        dual_segment_tree<int, int, plus{}, plus{}, integral_constant<int, 0>{}> segt(2*n, 0);

        for (int j = 1; j <= n; ++j) {
            int x = tag_asc[j];
            segt.apply(eti[x], eto[x], 1);
            for (int i : bucket[j]) {
                auto q = que[i];
                int cnt = segt.get(eti[q.x])
                        + segt.get(eti[q.y])
                        - segt.get(eti[q.w])
                        - (q.w != 1 ? segt.get(eti[par[q.w]]) : 0);
                (cnt < q.k ? ans[i].first : ans[i].second) = j;
            }
        }
    }

    for (int i = 0; i < m; ++i) {
        auto q = que[i];
        cout << (q.x == q.y ? tag[q.x] : tag[tag_asc[ans[i].second]]) << '\n';
    }

    return 0;
}
