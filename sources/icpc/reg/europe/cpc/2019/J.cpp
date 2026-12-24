/*
 * ICPC, Regionals, Europe, The Croatian Programming Contest, CPC 2019
 * J. Jaki Jovsi
 * BOJ 18285
 *
 * palindrome tree
 * Date: 2026.9.30
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
using mint = modint<998244353>;

struct eertree {
    vector<array<int, 26>> nxt;
    vector<int> len, slink;
    vector<mint> F;
    int last;

    eertree() {
        add_node(-1);
        add_node(0);
        last = 1;
    }

    mint build(const string& s) {
        mint ans;
        for (int i = 0; i < (int)s.size(); ++i) {
            int x = last;
            while (i - len[x] - 1 < 0 || s[i - len[x] - 1] != s[i]) x = slink[x];

            int c = s[i] - 'a';
            if (nxt[x][c] == -1) {
                int y = add_node(len[x] + 2);
                nxt[x][c] = y;
                if (len[y] == 1) slink[y] = 1;
                else {
                    int z = slink[x];
                    while (i - len[z] - 1 < 0 || s[i - len[z] - 1] != s[i]) z = slink[z];
                    slink[y] = nxt[z][c];
                }
                F[y] = F[slink[y]] + (x < 2 ? 1 : 2*F[x]);
            }
            last = nxt[x][c];
            ans += F[last];
        }
        return ans;
    }

private:
    int add_node(int l) {
        array<int, 26> a; a.fill(-1);
        nxt.push_back(a);
        len.push_back(l);
        slink.push_back(0);
        F.emplace_back(0);
        return nxt.size() - 1;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s; cin >> s;
    eertree T;
    cout << T.build(s);
    return 0;
}
