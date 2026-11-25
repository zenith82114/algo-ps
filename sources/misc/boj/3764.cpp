/*
 * International Autumn Tournament in Informatics 2010 Group A (Seniors)
 * C. Products
 * BOJ 3764
 *
 * backtracking
 * Date: 2023.7.3
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

int a[16];
ll l[16], r[16];

bool backtrack(int i, int k) {
    if (l[i-1] >= r[i-1]) return false;
    if (i == k) return l[i-1] % (r[i-1] - l[i-1]) == 0;

    a[i] = a[i-1];
    l[i] = l[i-1] * (1 + a[i]);
    r[i] = r[i-1] * a[i];
    ll nl = l[i-1], nr = r[i-1];
    for (int j = i; j <= k; ++j) {
        nl *= 1 + a[i];
        nr *= a[i];
    }
    while (nl >= nr) {
        if (backtrack(i+1, k)) return true;
        ++a[i];
        l[i] = l[i-1] * (1 + a[i]);
        r[i] = r[i-1] * a[i];
        nl = l[i-1];
        nr = r[i-1];
        for (int j = i; j <= k; ++j) {
            nl *= 1 + a[i];
            nr *= a[i];
        }
    }
    return false;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    int k = 1; while (1<<k < n) ++k;
    a[0] = 1;
    l[0] = 1;
    r[0] = n;
    while (!backtrack(1, k)) ++k;
    cout << k;
    return 0;
}
