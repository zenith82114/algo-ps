/*
 * Polish Olympiad in Informatics, POI 2006/2007, Stage 1
 * E. Queries
 * BOJ 1792
 *
 * Mobius inversion, harmonic lemma
 * Date: 2026.12.12
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    auto M = mobius_function(5e4);
    partial_sum(M.begin(), M.end(), M.begin());

    // sum_{i=1..n} sum_{j=1..m} [gcd(i,j)=1]
    auto count = [&](int n, int m) {
        ll cnt = 0;
        for (int l = 1; l <= min(n, m);) {
            int r = min(n/(n/l), m/(m/l));
            cnt += ll(M[r] - M[l-1])*(n/l)*(m/l);
            l = r+1;
        }
        return cnt;
    };

    int q; cin >> q;
    while (q--) {
        int a, b, d; cin >> a >> b >> d;
        cout << count(a/d, b/d) << '\n';
    }
    return 0;
}
