/*
 * 서로 다른 부분 문자열 쿼리 2
 * BOJ 16907
 *
 * suffix automaton
 * Date: 2026.12.25
 */

#include<bits/stdc++.h>
#include"library/string.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    suffix_automaton<26> sam;
    ll ans = 0;
    for (char c; cin >> c;) {
        if (c != '?') {
            sam.append(c - 'a');
            ans += sam.len[sam.last] - sam.len[sam.slink[sam.last]];
        }
        else cout << ans << '\n';
    }
    return 0;
}
