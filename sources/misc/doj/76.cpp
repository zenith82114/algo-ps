/*
 * 선분과 삼각형
 * DOJ 76
 *
 * rotating sweep line
 * Date: 2026.12.7
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

struct event {
    vec2<int> v; int id;

    bool operator<(const event& o) const {
        return ccw(v, o.v) > 0;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    auto ch2 = [](ll n) { return n*(n-1)/2; };
    auto ch3 = [](ll n) { return n*(n-1)*(n-2)/6; };

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        point p, q; cin >> p >> q;
        vector<point> a(n); for (auto& ai : a) cin >> ai;

        vector<char> side(n);
        int nL = 0, nR = 0;
        for (int i = 0; i < n; ++i) {
            if (ccw(p, q, a[i]) > 0) side[i] = 0, ++nL;
            else                     side[i] = 1, ++nR;
        }

        vector<ll> l(n), r(n);
        {
            vector<event> e;
            for (int i = 0; i < n; ++i) {
                if (side[i] == 0) e.emplace_back(a[i] - p, i);
                else              e.emplace_back(p - a[i], i);
            }
            sort(e.begin(), e.end());
            int cL = 0, cR = 0;
            for (const auto& [_, id] : e) {
                if (side[id] == 0) l[id] = cR, ++cL;
                else               l[id] = nL - cL, ++cR;
            }
        }{
            vector<event> e;
            for (int i = 0; i < n; ++i) {
                if (side[i] == 1) e.emplace_back(a[i] - q, i);
                else              e.emplace_back(q - a[i], i);
            }
            sort(e.begin(), e.end());
            int cL = 0, cR = 0;
            for (const auto& [_, id] : e) {
                if (side[id] == 1) r[id] = cL, ++cR;
                else               r[id] = nR - cR, ++cL;
            }
        }

        ll ans[4] {};
        for (int i = 0; i < n; ++i) {
            ll m = (side[i] == 0 ? nR : nL) - l[i] - r[i];
            ans[0] += l[i]*r[i];
            ans[1] += m*(l[i] + r[i]);
            ans[2] += ch2(m);
            ans[3] += ch2(l[i]) + ch2(r[i]);
        }
        ans[3] += ch3(nL) + ch3(nR);

        for (ll x : ans) cout << x << ' ';
        cout << '\n';
    }

    return 0;
}
