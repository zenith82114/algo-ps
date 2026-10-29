/*
 * USA Computing Olympiad, USACO 2026 First Contest, Platinum
 * 1. Hoof, Paper, Scissors Triples
 * QOJ 16292
 *
 * geometry, two pointers
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using vec = vec2<int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        vector<vec> vs;
        int n; cin >> n;
        while (n--) {
            int h, p, s; cin >> h >> p >> s;
            int x = h - s, y = p - s;
            if (x || y) vs.emplace_back(x, y);
        }
        sort_by_argument(vs);

        vector<vec> uvs;
        vector<int> cnt;
        for (auto v : vs) {
            if (uvs.empty()) {
                uvs.push_back(v), cnt.push_back(1);
                continue;
            }

            vec w = uvs.back();
            if (v.cross(w) == 0 && v.dot(w) > 0) ++cnt.back();
            else uvs.push_back(v), cnt.push_back(1);
        }

        auto ch2 = [](int n) { return (ll)n*(n-1)/2; };
        auto ch3 = [](int n) { return (ll)n*(n-1)*(n-2)/6; };

        const int m = uvs.size();
        ll sum = 0;
        ll ans = ch3(vs.size());

        for (int r = 0, l = 0; l < m; ++l) {
            if (sum > 0) sum -= cnt[l];
            else r = l;

            while (uvs[l].cross(uvs[(r+1)%m]) > 0) {
                sum += cnt[r = (r+1)%m];
            }
            ans -= ch3(cnt[l] + sum) - ch3(sum);

            if (l != (r+1)%m && uvs[l].cross(uvs[(r+1)%m]) == 0) {
                ans -= ch2(cnt[l]) * cnt[(r+1)%m];
                ans -= cnt[l] * sum * cnt[(r+1)%m];
            }
        }

        cout << ans << '\n';
    }

    return 0;
}
