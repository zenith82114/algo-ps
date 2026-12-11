/*
 * 부분 염기서열
 * BOJ 2020
 *
 * trie, BFS
 * Date: 2026.12.11
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m, k; cin >> n >> m >> k;
    string s; cin >> s;

    vector<int> loc(n), nloc;
    iota(loc.begin(), loc.end(), 0);
    vector<int> idx {0, n}, nidx;
    vector<int> bucket[4];
    int cnt = 0;
    string ans;

    auto enc = [](char c) {
        const char V[] {"ACGT"};
        return find(V, V+4, c) - V;
    };

    for (int L = 0; L < n && idx.size() > 1; ++L) {
        nloc.clear();
        nidx.clear();
        nidx.push_back(0);

        for (size_t p = 0; p+1 < idx.size(); ++p) {
            for (int i = idx[p]; i < idx[p+1]; ++i) {
                int x = loc[i];
                if (x + L < n) {
                    bucket[enc(s[x + L])].push_back(x);
                }
            }
            for (int c = 0; c < 4; ++c) {
                if ((int)bucket[c].size() >= m) {
                    if (++cnt == k) ans = s.substr(bucket[c][0], L+1);
                    nloc.insert(nloc.end(), bucket[c].begin(), bucket[c].end());
                    nidx.push_back(nloc.size());
                }
                bucket[c].clear();
            }
        }

        loc.swap(nloc);
        idx.swap(nidx);
    }

    cout << cnt << '\n' << ans;
    return 0;
}
