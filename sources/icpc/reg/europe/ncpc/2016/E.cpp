/*
 * ICPC, Regionals, Europe, Northwestern Europe Regional Contest,
 * Nordic Collegiate Programming Contest, NCPC 2016 E. Exponial
 * JUNGOL 15877
 *
 * Euler's totient function
 * Date: 2026.10.24
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    int sz = min(n, 100);
    vector<int> a(sz);
    for (int i = 0; i < sz; ++i) a[i] = n - i;
    cout << power_tower(a, m);
    return 0;
}
