/*
 * 트리와 쿼리 9
 * BOJ 13518
 *
 * Euler tour, LCA, Mo's
 * Date: 2026.12.14
 */

#include<bits/stdc++.h>
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

vector<int> adj[MAXN], et;
array<int, MAXN> dep{}, eti, eto;

void dfs(int px, int x, vector<ii>& v) {
    eti[x] = et.size();
    et.push_back(x);
    v.emplace_back(dep[x], x);
    for (int y : adj[x]) if (y != px) {
        dep[y] = dep[x] + 1;
        dfs(x, y, v);
    }
    eto[x] = et.size();
    et.push_back(x);
    v.emplace_back(dep[px], px);
}

struct query { int l, r, z, id; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<int> val(n+1);
    for (int x = 1; x <= n; ++x) cin >> val[x];
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        adj[x].push_back(y);
        adj[y].push_back(x);
    }
    vector<ii> v; dfs(0, 1, v);
    static_rmq<ii> rmq(std::move(v));

    vector<query> que;
    int q; cin >> q;
    for (int i = 0; i < q; ++i) {
        int x, y; cin >> x >> y;
        if (eti[x] > eti[y]) swap(x, y);
        if (eto[y] <= eto[x]) que.emplace_back(eti[x], eti[y], 0, i);
        else {
            int lca = rmq.get_min(eto[x], eti[y]).second;
            que.emplace_back(eto[x], eti[y], lca, i);
        }
    }
    const int blk = (int)sqrt(2*n);
    sort(begin(que), end(que), [&blk](const query &a, const query &b) {
        if (a.l/blk != b.l/blk) return a.l < b.l;
        return ((a.l/blk) & 1) ? (a.r > b.r) : (a.r < b.r);
    });

    vector<char> active(n+1, 0);
    vector<int> cnt(1e6+4);
    int unq = 0;

    auto toggle = [&](int x) {
        if (active[x]) { if (--cnt[val[x]] == 0) --unq; }
        else           { if (cnt[val[x]]++ == 0) ++unq; }
        active[x] ^= 1;
    };

    vector<int> ans(q);
    int L = 0, R = -1;
    for (const auto& [l, r, z, id] : que) {
        while (L > l) toggle(et[--L]);
        while (R < r) toggle(et[++R]);
        while (L < l) toggle(et[L++]);
        while (R > r) toggle(et[R--]);
        ans[id] = unq;
        if (z && cnt[val[z]] == 0) ++ans[id];
    }
    for (int a : ans) cout << a << '\n';
    return 0;
}
