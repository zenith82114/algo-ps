/*
 * Polish Olympiad in Informatics, POI 2003/2004, Stage 3 Day 1
 * A. East-West
 * QOJ 11884
 *
 * greedy, iterative tree traversal
 * Date: 2026.9.12
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, w, z; cin >> n >> w >> z;

    vector<int> off(n+2), vrt(2*(n-1)); // CSR format
    {
        vector<ii> edg(n-1);
        for (auto& [x, y] : edg) {
            cin >> x >> y;
            ++off[x]; ++off[y];
        }

        for (int x = 1; x <= n+1; ++x) off[x] += off[x-1];

        for (auto [x, y] : edg) {
            vrt[--off[x]] = y;
            vrt[--off[y]] = x;
        }
    } // edg freed here

    int p; cin >> p;
    vector<int> s(p);
    for (int& x : s) cin >> x;

    vector<int> par(n+1), ord(n+1), a(n+1);

    auto make_tree = [&](int root, bool a_is_dist) {
        int sz = 1;
        ord[0] = root;
        par[root] = 0;
        if (a_is_dist) a[root] = 0;

        for (int i = 0; i < sz; ++i) {
            int x = ord[i];

            for (int j = off[x]; j < off[x+1]; ++j) {
                int y = vrt[j];
                if (y == par[x]) continue;
                par[y] = x;
                if (a_is_dist) a[y] = a[x] + 1;
                ord[sz++] = y;
            }
        }
    };

    // find bottleneck edge (L,R)
    make_tree(1, false);
    for (int x = n-z+1; x <= n; ++x) a[x] = 1;
    for (int i = n-1; i > 0; --i) {
        int x = ord[i];
        a[par[x]] += a[x];
    }
    int L = 1;
    while (true) {
        int nxt = 0;
        for (int j = off[L]; j < off[L+1]; ++j) {
            int y = vrt[j];
            if (par[y] == L && a[y] == z) { nxt = y; break; }
        }
        if (!nxt) break;
        L = nxt;
    }
    int R = par[L];

    make_tree(R, true);
    sort(begin(s), end(s), [&](int x, int y) { return a[x] < a[y]; });
    // reuse ord as west destinations
    ord.resize(z);
    iota(ord.begin(), ord.end(), n-z+1);
    sort(begin(ord), end(ord), [&](int x, int y) { return a[x] < a[y]; });

    int c = -1;
    int ans = 0;
    for (int i = 0; i < p; ++i) {
        c = max(a[s[i]], c + 1);
        ans = max(ans, c + a[ord[p-1-i]]);
    }
    cout << ans;

    return 0;
}
