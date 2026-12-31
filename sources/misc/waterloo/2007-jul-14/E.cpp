/*
 * Waterloo's local Programming Contests, 14 July, 2007
 * E. Texas Trip
 * BOJ 4240
 *
 * bruteforce, geometry
 * Date: 2026.12.31
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using point = vec2<double>;
using vec = vec2<double>;

double mod(double x, double m) {
    x = fmod(x, m);
    return x < 0 ? x + m : x;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    cout << fixed << setprecision(2);

    int tc; cin >> tc;
    while (tc--) {
        int n; cin >> n;
        vector<point> p(n); for (auto& q : p) cin >> q;
        if (n == 1) { cout << "0\n"; continue; }

        vector<double> theta {0, M_PI_2};
        for (int i = 0; i < n; ++i)
        for (int j = i+1; j < n; ++j) {
            theta.push_back(mod((p[j] - p[i]).angle(), M_PI_2));
        }
        sort(theta.begin(), theta.end());

        auto argmax_dot = [&](vec u) {
            int i = 0;
            for (int j = 1; j < n; ++j) {
                if (u.dot(p[i]) < u.dot(p[j])) i = j;
            }
            return p[i];
        };

        double ans = 1e9;

        for (int j = 0; j+1 < (int)theta.size(); ++j) {
            double t0 = theta[j], t1 = theta[j+1];
            if (abs(t1 - t0) < 1e-9) continue;

            double t = (t0 + t1)/2;
            vec u(cos(t), sin(t)), v = u.perp();
            auto [A, B] = argmax_dot(u) - argmax_dot(-u);
            auto [C, D] = argmax_dot(v) - argmax_dot(-v);

            auto L = [&](double t) {
                return max(A*cos(t) + B*sin(t), D*cos(t) - C*sin(t));
            };

            ans = min(ans, min(L(t0), L(t1)));
            if (A != D || B != -C) {
                double tm = mod(atan2(D - A, B + C), M_PI);
                if (t0 < tm && tm < t1) ans = min(ans, L(tm));
            }
        }

        cout << pow(ans, 2) << '\n';
    }

    return 0;
}
