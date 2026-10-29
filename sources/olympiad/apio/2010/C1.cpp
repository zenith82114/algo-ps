/*
 * Asia-Pacific Informatics Olympiad, APIO 2010
 * C. Signaling
 * QOJ 393
 *
 * rotating sweep line
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;

ll ch2(ll n) { return n*(n-1)/2; }
ll ch3(ll n) { return n*(n-1)*(n-2)/6; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<point> p(n);
    for (auto& pi : p) cin >> pi;
    ll cnt = 0;

    for (int c = 0; c < n; ++c) {
        vector<point> v; v.reserve(n-1);
        for (int i = 0; i < n; ++i) if (i != c) v.push_back(p[i] - p[c]);

        sort_by_argument(v);

        for (int i = 0, j = 1; i < n-1; ++i) {
            j = max(j, i+1);
            while (j < i + n-1 && v[i].cross(v[j%(n-1)]) > 0) ++j;
            cnt += ch2(j - i -1);
        }
    }

    cnt = n*ch3(n-1) - cnt;
    double ans = (double)(n+3)/2. - (double)cnt/ch3(n);
    cout << ans;
    return 0;
}
