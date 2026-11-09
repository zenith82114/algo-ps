/*
 * 한국정보올림피아드, KOI 2013, 중등부 4. 수족관 2
 * QOJ 23179
 *
 * DnC, static RMQ
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/static_rmq.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<int> X {0}, Y {0};
    int x, y; cin >> x >> y;
    for (int i = 3; i < N; i += 2) {
        cin >> x >> y >> x >> y;
        X.push_back(x); Y.push_back(y);
    }
    cin >> x >> y;
    N = X.size();

    int K; cin >> K;
    vector<int> psum(N);
    while (K--) {
        cin >> x >> y >> x >> y;
        ++psum[lower_bound(X.begin(), X.end(), x) - X.begin()];
    }
    partial_sum(psum.begin(), psum.end(), psum.begin());

    static_rmq<ii> rmq([&]() {
        vector<ii> init;
        for (int i = 0; i < N; ++i) init.emplace_back(Y[i], i);
        return init;
    }());

    auto dnc = [&](auto self, int l, int r, int y_prev) -> pair<double, ll> {
        auto [y_min, k] = rmq.get_min(l, r);
        int holes = psum[r] - (l? psum[l-1] : 0);
        if (!holes) return make_pair(0., 0);

        ll volume = (ll)(y_min - y_prev) * (X[r] - X[l-1]);
        double time = (double)volume / holes;
        double time_l = 0., time_r = 0.;
        if (l < k) {
            auto ret = self(self, l, k-1, y_min);
            time_l = ret.first;
            volume += ret.second;
        }
        if (k < r) {
            auto ret = self(self, k+1, r, y_min);
            time_r = ret.first;
            volume += ret.second;
        }
        return make_pair(time + max(time_l, time_r), volume);
    };

    auto ans = dnc(dnc, 1, N-1, 0);

    ll vol_init = 0;
    for (int i = 1; i < N; ++i) vol_init += (ll)Y[i] * (X[i] - X[i-1]);

    cout << fixed << setprecision(2) << ans.first << '\n' << vol_init - ans.second;

    return 0;
}
