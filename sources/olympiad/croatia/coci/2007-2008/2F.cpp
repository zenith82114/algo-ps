/*
 * Croatian Open Competition in Informatics, COCI 2007/2008, Contest #2
 * F. PRAVOKUTNI
 * QOJ 17107
 *
 * two pointers
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;

struct orient {
    vec2<int> v;
    int q;

    orient(vec2<int> v): v(v), q(0) {}
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<vec2<int>> a(n);
    for (auto& v : a) cin >> v;
    ll cnt[4];
    ll ans = 0;

    for (int i = 0; i < n; ++i) {
        vector<orient> b;
        for (int j = 0; j < n; ++j) if (i != j) {
            b.emplace_back(a[j] - a[i]);
        }
        for (auto& [v, q] : b) {
            while (v.x < 0 || v.y <= 0) { v = -v.perp(); ++q; }
        }
        sort(b.begin(), b.end(), [] (const orient& i, const orient& j) {
            return i.v.cross(j.v) > 0;
        });
        for (int l = 0, r = 0; l < n - 1; l = r) {
            memset(cnt, 0, sizeof cnt);
            while (r < n - 1 && b[l].v.cross(b[r].v) == 0) ++cnt[b[r++].q];
            for (int k = 0; k < 4; ++k) ans += cnt[k] * cnt[(k + 1) & 3];
        }
    }

    cout << ans;
    return 0;
}
