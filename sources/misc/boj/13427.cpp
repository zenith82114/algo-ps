/*
 * 레이저 타워
 * BOJ 13427
 *
 * s-t mincut
 * Date: 2026.11.24
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

constexpr int MAXN = 50, MAXM = 50;

char a[MAXN][MAXM];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<ii> hrz, vrt;
    for (int i = 0; i < n; ++i)
    for (int j = 0; j < m; ++j) {
        cin >> a[i][j];
        if (a[i][j] == '.') a[i][j] = '0';
        if (a[i][j] == '>' || a[i][j] == '<') hrz.emplace_back(i, j);
        if (a[i][j] == 'V' || a[i][j] == 'A') vrt.emplace_back(i, j);
    }

    const int V = n*m;
    max_flow<ll> mf(2*V + 2);
    const int s = 2*V, t = s+1;
    const int inf = 9*n*m + 1;
    int sumc = 0;

    auto cell = [&](int i, int j) { return i*m + j; };

    for (auto [i, j] : hrz) {
        int maxc = 0;
        if (a[i][j] == '>') {
            for (int z = j+1; z < m; ++z) {
                mf.add_edge(cell(i, z), cell(i, z-1), inf);
                int c = a[i][z]-'0';
                if (maxc < c) {
                    mf.add_edge(s, cell(i, z), c - maxc);
                    maxc = c;
                }
            }
        } else {
            for (int z = j-1; z >= 0; --z) {
                mf.add_edge(cell(i, z), cell(i, z+1), inf);
                int c = a[i][z]-'0';
                if (maxc < c) {
                    mf.add_edge(s, cell(i, z), c - maxc);
                    maxc = c;
                }
            }
        }
        sumc += maxc;
    }
    for (auto [i, j] : vrt) {
        int maxc = 0;
        if (a[i][j] == 'V') {
            for (int z = i+1; z < n; ++z) {
                if (z+1 < n) {
                    mf.add_edge(V+cell(z, j), V+cell(z+1, j), inf);
                }
                int c = a[z][j]-'0';
                if (maxc < c) {
                    mf.add_edge(V+cell(z, j), t, c - maxc);
                    maxc = c;
                }
            }
        } else {
            for (int z = i-1; z >= 0; --z) {
                if (z > 0) {
                    mf.add_edge(V+cell(z, j), V+cell(z-1, j), inf);
                }
                int c = a[z][j]-'0';
                if (maxc < c) {
                    mf.add_edge(V+cell(z, j), t, c - maxc);
                    maxc = c;
                }
            }
        }
        sumc += maxc;
    }
    for (auto [ih, jh] : hrz)
    for (auto [iv, jv] : vrt) {
        if (ih == iv || jh == jv) continue;
        bool ci = (ih < iv) == (a[iv][jv] == 'A');
        bool cj = (jh < jv) == (a[ih][jh] == '>');
        if (ci && cj) mf.add_edge(cell(ih, jv), V+cell(ih, jv), inf);
    }

    cout << (sumc - mf.flow(s, t));
    return 0;
}
