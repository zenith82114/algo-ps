/*
 * 부분 수열 XOR합
 * BOJ 14878
 *
 * prefix sum, FWHT
 * Date: 2023.6.3
 */

#include<bits/stdc++.h>
#include"library/transform.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<ll> f(1<<16, 0);
    {
        int s = 0;
        f[0] = 1;
        for (int i = 0; i < n; ++i) {
            int a; cin >> a;
            f[s ^= a]++;
        }
    }
    walsh_hadamard_transform(f, false);
    for (ll& x : f) x *= x;
    walsh_hadamard_transform(f, true);
    f[0] -= n+1;    // empty ranges
    auto m = max_element(f.begin(), f.end());
    cout << (m - f.begin()) << ' ' << (*m/2);

    return 0;
}
