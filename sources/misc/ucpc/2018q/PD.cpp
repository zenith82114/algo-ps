/*
 * UCPC 2018 Qualifier Practice Session
 * PD. 가장 긴 공통부분 팰린드롬
 * BOJ 15893
 *
 * palindrome tree
 * Date: 2026.12.20
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct eertree {
    vector<array<int, 26>> nxt;
    vector<int> len, par, slink, cnt, seen;
    int last;

    eertree() {
        add_node(-1);
        add_node(0);
        last = 1;
    }

    void insert(const string& s, int id) {
        for (int i = 0; i < (int)s.size(); ++i) {
            int x = last;
            while (i - len[x] - 1 < 0 || s[i - len[x] - 1] != s[i]) x = slink[x];

            int c = s[i] - 'a';
            if (nxt[x][c] == -1) {
                int y = add_node(len[x] + 2);
                nxt[x][c] = y;
                par[y] = x;
                if (len[y] == 1) slink[y] = 1;
                else {
                    int z = slink[x];
                    while (i - len[z] - 1 < 0 || s[i - len[z] - 1] != s[i]) z = slink[z];
                    slink[y] = nxt[z][c];
                }
            }
            last = nxt[x][c];

            if (seen[last] != id) {
                ++cnt[last];
                seen[last] = id;
            }
        }
        last = 1;
    }

private:
    int add_node(int l) {
        array<int, 26> a; a.fill(-1);
        nxt.push_back(a);
        len.push_back(l);
        par.push_back(-1);
        slink.push_back(0);
        cnt.push_back(0);
        seen.push_back(-1);
        return nxt.size() - 1;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    eertree T;
    int n; cin >> n;
    for (int i = 0; i < n; ++i) {
        string s; cin >> s;
        T.insert(s, i);
    }

    int ans = 0;
    for (size_t i = 2; i < T.nxt.size(); ++i) {
        if (T.cnt[i] == n) ans = max(ans, T.len[i]);
    }
    cout << ans;
    return 0;
}
