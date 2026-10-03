/*
 * The 2020 ICPC Croatian Programming Contest
 * J. Jači Jovsi
 * QOJ 3633
 *
 * palindrome tree
 * Date: 2026.9.30
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

constexpr int MOD = 998244353;

struct node {
    int next[26], slink;
    int len, W;

    node(int len = 0) : slink(0), len(len), W(0) {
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
    int ans = 1;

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
            tr[y].W = (tr[tr[y].slink].W + (x < 2 ? 1 : (2*tr[x].W)%MOD))%MOD;
        }

        last = tr[x].next[c];
        ans = (ans + tr[last].W)%MOD;
    }

    cout << (ans + MOD-1)%MOD;
    return 0;
}
