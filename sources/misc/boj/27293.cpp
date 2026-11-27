/*
 * 거듭제곱의 합
 * BOJ 27293
 *
 * polynomial interpolation
 * Date: 2023.12.27
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<int(1e9)+7>;

mint solve(int n, int d, vector<mint>& f) {
    if (n <= d+1) return f[n];
    mint x(1); for (int i = 0; i <= d+1; ++i) x *= n-i;
    mint y(1); for (int i = 1; i <= d+1; ++i) y *= -i;
    y = y.inv();
    mint ans(0);
    for (int i = 0; i <= d+1; ++i) {
        ans += x/(n-i)*y*f[i];
        y /= i+1; y *= i-d-1;
    }
    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc; while (tc--) {
        int a, b, d; cin >> a >> b >> d;
        if (!d) { cout << b-a+1 << '\n'; continue; }

        vector<mint> f(d+2);
        for (int i = 1; i <= d+1; ++i) f[i] = f[i-1] + mint(i).pow(d);
        cout << solve(b, d, f) - solve(a-1, d, f) << '\n';
    }

    return 0;
}
