/*
 * Croatian Open Competition in Informatics, COCI 2011/2012, Contest #6
 * F. KOŠARE
 * JUNGOL 3658
 *
 * sum over subsets DP
 * Date: 2026.10.31
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/transform.hpp"
using namespace std;
using mint = modint<int(1e9)+7>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;
    vector<mint> f(1<<M);
    for (int i = 0; i < N; ++i) {
        int a = 0;
        int k; cin >> k;
        while (k--) {
            int j; cin >> j;
            a |= (1<<(j-1));
        }
        f[a] += 1;
    }

    subset_zeta_transform(f, false);
    for (auto& a : f) a = mint(2).pow(a.val);
    subset_zeta_transform(f, true);
    cout << f.back();
    return 0;
}
