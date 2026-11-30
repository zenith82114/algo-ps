/*
 * LCM 더하기
 * BOJ 14861
 *
 * Mobius inversion
 * Date: 2023.4.30
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 4e6;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    vector<uint> F(MAXN+1); F[1] = 1;
    vector<int> mu;
    {
        auto sv = linear_sieve<SIEVE_MU>(MAXN);

        for (int i = 2; i <= MAXN; ++i) {
            int sp = sv.spf[i];
            if (sp == i) F[i] = i - (ll)i*i;
            for (int p : sv.primes) {
                if (p < sp && (ll)i*p <= MAXN) F[i*p] = F[i] * F[p];
                else break;
            }
            if ((ll)i*sp <= MAXN) {
                F[i*sp] = F[i] * sp;
            }
        }
        partial_sum(F.begin(), F.end(), F.begin());
        mu = std::move(sv.mu);
    }

    auto T = [](uint n) { return n*(n+1)/2; };

    auto calc = [&](uint a, uint b) {
        uint sum = 0;
        for (uint i = 1, j = 0; i <= min(a, b); i = j+1) {
            j = min(a/(a/i), b/(b/i));
            sum += T(a/i) * T(b/i) * (F[j] - F[i-1]);
        }
        return sum;
    };

    int tc; cin >> tc;
    while (tc--) {
        uint n, m; cin >> n >> m;
        uint ans = 0;
        for (uint k = 1; k*k <= min(n, m); ++k) {
            ans += mu[k] * (k*k) * calc(n / (k*k), m / (k*k));
        }
        cout << (ans & ((1<<30)-1)) << '\n';
    }

    return 0;
}
