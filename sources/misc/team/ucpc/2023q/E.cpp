/*
 * UCPC 2023 Qualifier
 * E. 반전수
 * JUNGOL 9754
 *
 * probability theory, combinatorics
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using mint = modint<998244353>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    vector<mint> A(N); for (mint& a : A) cin >> a;
    mint b = accumulate(A.begin(), A.end(), mint());
    mint es(0), es2(0);

    for (mint a : A) {
        b -= a;
        mint ex = a*b/2;
        mint ex2 = a*(a-1)*b*(b-1)/4 + a*b*(a+b-2)/3 + ex;
        es2 += es*ex*2 + ex2;
        es += ex;
    }
    cout << es2;
    return 0;
}
