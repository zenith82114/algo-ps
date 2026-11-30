/*
 * RNG 2
 * BOJ 13758
 *
 * FWHT
 * Date: 2024.1.4
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/transform.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<30011>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k; cin >> n >> k;
    vector<mint> f(1<<16);
    for (int i = 0; i <= k; ++i) f[i] = 1;
    walsh_hadamard_transform(f, false);
    for (auto& a : f) a = a.pow(n);
    walsh_hadamard_transform(f, true);
    cout << mint(k+1).pow(n) - f[0];
    return 0;
}
