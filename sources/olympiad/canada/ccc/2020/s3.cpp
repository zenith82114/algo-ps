/*
 * Olympiad, Canadian Computing Competition, CCC 2020 Senior Division
 * 3. Searching for Strings
 * BOJ 19608
 *
 * suffix array, LCP array
 * Date: 2026.12.13
 */

#include<bits/stdc++.h>
#include"library/string.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s, t; cin >> s >> t;
    int m = s.size(), n = t.size();
    vector<bool> cand(n, false);
    {
        array<int, 26> fs{}, ft{};
        for (char c : s) ++fs[c - 'a'];

        for (int i = -m+1; i <= n - m; ++i) {
            ++ft[t[i + m-1] - 'a'];
            if (i > 0) --ft[t[i -1] - 'a'];
            if (fs == ft) cand[i] = true;
        }
    }

    auto sa = suffix_array(t);
    vector<int> isa(n);
    for (int i = 0; i < n; ++i) isa[sa[i]] = i;
    auto lcp = lcp_array(t, sa, isa);
    lcp[0] = 0;

    int ans = 0;
    for (int i = 0; i < n; ++i) ans += (cand[sa[i]] && lcp[i] < m);
    cout << ans;
    return 0;
}
