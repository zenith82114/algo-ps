/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2014
 * G. Virus synthesis
 * QOJ 11071
 *
 * DP, palindrome tree
 * Date: 2026.10.3
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

constexpr int MAXN = 1e5+4;

int sz;
int nxt[MAXN][4];
array<int, MAXN> len, par, slink, hlink;

int f[MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    len[0] = -1; par[0] = slink[0] = hlink[0] = 0;
    len[1] =  0; par[1] = slink[1] = hlink[1] = 0;

    int tc; cin >> tc;
    while (tc--) {
        string s; cin >> s;
        int n = s.size();

        sz = 2;
        memset(nxt[0], -1, sizeof nxt[0]);
        memset(nxt[1], -1, sizeof nxt[1]);
        int last = 1;

        for (int i = 0; i < n; ++i) {
            int x = last;
            while (i - len[x] - 1 < 0 || s[i - len[x] - 1] != s[i]) x = slink[x];

            int c = string("ACGT").find(s[i]);

            if (nxt[x][c] == -1) {
                int y = sz++;
                len[y] = len[x] + 2;
                nxt[x][c] = y;
                par[y] = x;
                memset(nxt[y], -1, sizeof nxt[0]);

                if (len[y] == 1) slink[y] = 1;
                else {
                    int z = slink[x];
                    while (i - len[z] - 1 < 0 || s[i - len[z] - 1] != s[i]) z = slink[z];
                    slink[y] = nxt[z][c];
                }

                if (len[y] <= 2) hlink[y] = slink[y];
                else {
                    int z = hlink[x];
                    while (2*(len[z] + 2) > len[y] || s[i - len[z] - 1] != s[i]) z = slink[z];
                    hlink[y] = nxt[z][c];
                }

                f[y] = len[y];

                if (len[y] & 1) {
                    f[y] = min(f[y], min(f[x] + 2, f[slink[y]] + len[y] - len[slink[y]]));
                }
                else if (len[y] > 2) {
                    f[y] = min(f[y], min(f[x] + 1, f[hlink[y]] + len[y]/2 - len[hlink[y]] + 1));
                }
            }

            last = nxt[x][c];
        }

        int ans = n;
        for (int i = 2; i < sz; ++i) ans = min(ans, f[i] + n - len[i]);
        cout << ans << '\n';
    }

    return 0;
}
