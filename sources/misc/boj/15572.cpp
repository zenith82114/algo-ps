/*
 * 제1회 웰노운컵
 * F4. 블록 4
 * BOJ 15572
 *
 * linear recurrence
 * Date: 2025.7.23
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
#include"library/linear_recurrence.hpp"
using namespace std;
using ll = long long;
using mint = modint<1999>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; ll m; cin >> n >> m;
    vector<mint> a(n, 1), c(n+1, -1);
    for (int i = 2; i < n; ++i) a[i] = 2*a[i-1];
    c[0] = 1;
    c[n] = -mint(2).pow(n-1);
    cout << kth_of_linear_recurrence(a, c, m);
    return 0;
}
