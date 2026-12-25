/*
 * 서로 다른 부분 문자열 쿼리 2
 * BOJ 16907
 *
 * suffix/LCP arrays, linked list
 * Date: 2026.12.25
 */

#include<bits/stdc++.h>
#include"library/string.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string que; cin >> que;
    string s;
    for (char c : que) {
        if (c != '?') s.push_back(c);
    }
    reverse(s.begin(), s.end());
    int n = s.size();

    auto sa = suffix_array(s);
    vector<int> isa(n);
    for (int i = 0; i < n; ++i) isa[sa[i]] = i;
    auto lcp = lcp_array(s, sa, isa);

    vector<ll> ans(n+1);
    ll cnt = (ll)n*(n+1)/2;
    for (int i = 1; i < n; ++i) cnt -= lcp[i];
    ans[n] = cnt;

    vector<int> prv(n), nxt(n);
    iota(prv.begin(), prv.end(), -1);
    iota(nxt.begin(), nxt.end(), 1);

    for (int i = 0; i < n; ++i) {
        int x = isa[i];   // rank
        int l = prv[x], r = nxt[x];
        int a = lcp[x];
        int b = (r < n ? lcp[r] : 0);
        cnt -= (n - i) - max(a, b);
        if (l >= 0) nxt[l] = r;
        if (r < n) prv[r] = l, lcp[r] = min(a, b);
        ans[n-1 - i] = cnt;
    }

    int i = 0;
    for (char c : que) {
        if (c != '?') ++i;
        else cout << ans[i] << '\n';
    }
    return 0;
}
