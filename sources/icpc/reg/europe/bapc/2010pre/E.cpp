/*
 * ICPC, Regionals, Europe, Benelux Algorithm Programming Contest, BAPC 2010 Preliminaries
 * E. The Great Cleanup
 * BOJ 5446
 *
 * trie, greedy
 * Date: 2026.12.6
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXT = 2e4+4;

map<char, int> chd[MAXT];
char del[MAXT], keep[MAXT];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc; cin >> tc;
    while (tc--) {
        int sz = 1;
        chd[0].clear();
        del[0] = keep[0] = 0;

        int n1; cin >> n1;
        while (n1--) {
            string s; cin >> s;
            int x = 0;
            for (char c : s) {
                if (!chd[x].count(c)) {
                    int y = sz++;
                    chd[x].emplace(c, y);
                    chd[y].clear();
                    del[y] = keep[y] = 0;
                }
                x = chd[x][c];
            }
            del[x] = 1;
        }

        int n2; cin >> n2;
        while (n2--) {
            string s; cin >> s;
            int x = 0; keep[x] = 1;
            for (char c : s) {
                if (!chd[x].count(c)) break;
                x = chd[x][c]; keep[x] = 1;
            }
        }

        auto dfs = [&](auto&& self, int x) -> int {
            if (!keep[x]) return 1;
            int cnt = del[x];
            for (auto [c, y] : chd[x]) cnt += self(self, y);
            return cnt;
        };
        cout << dfs(dfs, 0) << '\n';
    }

    return 0;
}
