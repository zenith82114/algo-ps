/*
 * Asia-Pacific Informatics Olympiad, APIO 2014
 * A. Palindromes
 * QOJ 275
 *
 * palindrome tree
 * Date: 2026.9.29
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

struct node {
    int next[26], slink;
    int len, cnt;

    node(int len = 0) : slink(0), len(len), cnt(0) {
        memset(next, -1, sizeof next);
    }
};
vector<node> tr;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s; cin >> s;
    int n = s.size();
    tr.reserve(n + 2);
    tr.emplace_back(-1);
    tr.emplace_back(0);

    int last = 1;

    for (int i = 0; i < n; ++i) {
        int x = last;
        while (true) {
            int l = tr[x].len;
            if (i - l - 1 >= 0 && s[i - l - 1] == s[i]) break;
            x = tr[x].slink;
        }

        int c = s[i] - 'a';

        if (tr[x].next[c] == -1) {
            int y = tr.size();
            tr.emplace_back(tr[x].len + 2);

            if (tr[y].len == 1) tr[y].slink = 1;
            else {
                int z = tr[x].slink;
                while (true) {
                    int l = tr[z].len;
                    if (i - l - 1 >= 0 && s[i - l - 1] == s[i]) break;
                    z = tr[z].slink;
                }
                tr[y].slink = tr[z].next[c];
            }

            tr[x].next[c] = y;
        }

        last = tr[x].next[c];
        ++tr[last].cnt;
    }

    int m = tr.size();
    for (int x = m-1; x >= 2; --x) tr[tr[x].slink].cnt += tr[x].cnt;

    i64 ans = 0;
    for (int x = 2; x < m; ++x) ans = max(ans, (i64)tr[x].len * tr[x].cnt);
    cout << ans;
    return 0;
}
