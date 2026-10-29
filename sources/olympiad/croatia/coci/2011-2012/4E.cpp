/*
 * Croatian Open Competition in Informatics, COCI 2011/2012, Contest #4
 * E. BROJ
 * QOJ 16677
 *
 * inclusion/exclusion, binary search
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, P; cin >> N >> P;
    if (P > 31607) { cout << (N == 1? P : 0); return 0; }

    auto primes = prime_sieve(P-1).second;

    if (P < 50) {
        const int M = primes.size(); // M <= 16
        auto solve = [&] (int x) {
            x /= P;
            ll ans = 0;
            for (int mask = 0; mask < 1<<M; ++mask) {
                ll q = 1;
                for (int i = 0; i < M && q <= x; ++i)
                    if ((1<<i) & mask) q *= primes[i];
                ans += __builtin_popcount(mask) & 1? -(x/q) : x/q;
            }
            return ans;
        };

        int l = 1, r = 1e9 + 1;
        while (l+1 < r) {
            int m = (l + r) >> 1;
            (solve(m) < N ? l : r) = m;
        }
        cout << (r > 1e9? 0 : r);
    } else {
        const int K = 1e9 / P;
        vector<char> chk(K+1, 1);
        for (int p : primes) for (int i = p; i <= K; i += p) chk[i] = 0;
        int cnt = 0;
        for (int i = 1; i <= K; ++i) {
            if ((cnt += chk[i]) == N) { cout << i * P; return 0; }
        }
        cout << 0;
    }

    return 0;
}
