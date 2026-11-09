/*
 * 한국정보올림피아드, KOI 2017, 고등부 4. 조개 줍기
 * QOJ 23249
 *
 * DP, segment tree, two pointers
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<dual_segment_tree<ll, ll, plus{}, plus{}, integral_constant<ll, 0>{}>> segt;
    ll ans = 0;
    {
        vector<ll> dp0(N+1), dp1(N+1);
        segt.emplace_back(dp1);
        for (int i = 1; i <= N; ++i) {
            for (int j = 1; j <= N; ++j) {
                cin >> dp1[j];
                dp1[j] += max(dp0[j], dp1[j-1]);
                ans += dp1[j];
            }
            segt.emplace_back(dp1);
            dp1.swap(dp0);
        }
    }
    cout << ans << '\n';

    vector<int> st(N+1), ed(N+1);
    auto f = [&](int i, int j) { return segt[i].get(j); };

    for (int q = 0; q < N; ++q) {
        char op; int i0, j0; cin >> op >> i0 >> j0;
        int k = op == 'U' ? +1 : -1;

        st[i0] = ed[i0] = j0;
        for (int& e = ed[i0]; e < N; ++e) {
            auto left = f(i0, e);
            auto up = f(i0-1, e+1);
            if (left < up || left + k < up) break;
        }

        int i1 = i0+1;
        for (; i1 <= N; ++i1) {
            int& s = st[i1] = st[i1-1]; int& e = ed[i1] = ed[i1-1];
            for (; s <= N; ++s) {
                auto left = f(i1, s-1);
                auto up = f(i1-1, s);
                if (left <= up && left <= up + k) break;
            }
            if (s > e) break;
            for (; e < N; ++e) {
                auto left = f(i1, e);
                auto up = f(i1-1, e+1);
                if (left < up || left + k < up) break;
            }
        }

        for (int i = i0; i < i1; ++i) {
            ans += k * (ed[i] - st[i] + 1);
            segt[i].apply(st[i], ed[i] + 1, k);
        }
        cout << ans << '\n';
    }

    return 0;
}
