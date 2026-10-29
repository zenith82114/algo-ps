/*
 * Croatian Open Competition in Informatics, COCI 2012/2013, Contest #3
 * E. HERKABE
 * QOJ 16635
 *
 * DnC
 * Date: 2026.10.30
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
constexpr int MOD = 1e9+7;

int dnc(const vector<string>& v, int l, int r, int pos) {
    if (l == r) return 1;

    int m = 0;
    int ans = 1;
    if ((int)v[l].size() == pos) { ++l; ++m; }

    for (int s = l, e = l; s < r; s = e) {
        while (e < r && v[s][pos] == v[e][pos]) ++e;
        ans = mul_mod(ans, dnc(v, s, e, pos+1), MOD);
        ans = mul_mod(ans, ++m, MOD);
    }
    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<string> v(n); for (auto& w : v) cin >> w;
    sort(v.begin(), v.end());
    cout << dnc(v, 0, n, 0);
    return 0;
}
