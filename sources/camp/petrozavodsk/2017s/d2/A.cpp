/*
 * Petrozavodsk Programming Camp, Summer 2017, Day 2: UniBuc Contest
 * A. Balance
 * Open Cup 2017/2018 Stage 1: Grand Prix of Romania
 * A. Balance
 * QOJ 4786
 *
 * LP duality, Hungarian
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/hungarian.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<vector<ll>> a(n, vector<ll>(n));
    for (int i = 0; i < n; ++i)
    for (int j = 0; j < n; ++j) {
        cin >> a[i][j]; a[i][j] = -a[i][j];
    }

    auto p = hungarian(a);

    vector<ll> lx(n), ly(n);

    for (int t = 0; t < n; ++t) {
        bool upd = false;
        for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) {
            ll d = a[j][p[i]] - a[i][p[i]];
            if (lx[j] > lx[i] + d) {
                lx[j] = lx[i] + d;
                upd = true;
            }
        }
        if (!upd) break;
    }
    for (int i = 0; i < n; ++i) ly[p[i]] = a[i][p[i]] - lx[i];

    ll ans = 0;
    for (int i = 0; i < n; ++i) ans += a[i][p[i]];
    cout << (n * -ans) << '\n';

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) cout << (-lx[i] + -ly[j]) << ' ';
        cout << '\n';
    }
    return 0;
}
