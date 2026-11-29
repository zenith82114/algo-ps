/*
 * 숭고한 연합 Algorithm Camp, 2022 숭고한 연합 알고리즘 콘테스트, Division 1
 * E. 다트
 * BOJ 24895
 *
 * convex polygon tangent, prefix sum
 * Date: 2026.11.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<int>;
using mint = modint<int(1e9)+7>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<point> p(n); for (auto& a : p) cin >> a;

    vector<ll> psum(n, 0);
    for (int i = 1; i+1 < n; ++i) {
        psum[i+1] = psum[i] + cross(p[0], p[i], p[i+1]);
    }
    const ll ap = psum[n-1];

    auto play = [&]() {
        mint sum(0);
        for (int i = 0; i < m; ++i) {
            point a; cin >> a;
            int s = inside_convex(p, a);
            if (s > 0) sum += ap;
            else if (s < 0) {
                auto [u, v] = convex_tangent_vertices(p, a);
                if (u > v) swap(u, v);
                ll aq = psum[v] - psum[u] - cross(p[0], p[u], p[v]);
                sum += min(aq, ap - aq);
            }
        }
        return sum;
    };

    mint ym = play(), hb = play();
    cout << (ym.val > hb.val ? "ym" : ym.val < hb.val ? "hb" : "same") << '\n';
    cout << ym << ' ' << hb;
    return 0;
}
