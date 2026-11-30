/*
 * ICPC, Regionals, Asia Pacific, Korea, Asia Regional - Daejeon 2016
 * K. Rounding
 * BOJ 13569
 *
 * circulation
 * Date: 2023.8.23
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;

int val[201][201] {};
int eid[201][201] {};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    const int s0 = n+m, s1 = n+m+1, t0 = n+m+2, t1 = n+m+3;
    max_flow<int> mf(n+m+4);

    string s;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cin >> s; char b = s.back();
            s.pop_back(); s.pop_back();
            int& c = val[i][j] = stoi(s);
            mf.add_edge(s1, n+j, c);
            mf.add_edge(i, t1, c);
            eid[i][j] = mf.cap.size();
            mf.add_edge(i, n+j, b == '0' ? 0 : 1);
        }
        cin >> s; char b = s.back();
        s.pop_back(); s.pop_back();
        int& c = val[i][m] = stoi(s);
        mf.add_edge(s1, i, c);
        mf.add_edge(s0, t1, c);
        eid[i][m] = mf.cap.size();
        mf.add_edge(s0, i, b == '0' ? 0 : 1);
    }
    for (int j = 0; j < m; ++j) {
        cin >> s; char b = s.back();
        s.pop_back(); s.pop_back();
        int& c = val[n][j] = stoi(s);
        mf.add_edge(s1, t0, c);
        mf.add_edge(n+j, t1, c);
        eid[n][j] = mf.cap.size();
        mf.add_edge(n+j, t0, b == '0' ? 0 : 1);
    }
    mf.add_edge(t0, s0, INT32_MAX);

    mf.flow(s1, t1);

    auto up = [&](int i, int j) { return mf.cap[eid[i][j] ^ 1]; };

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            cout << (val[i][j] + up(i, j)) << ' ';
        }
        cout << (val[i][m] + up(i, m)) << '\n';
    }
    for (int j = 0; j < m; ++j) {
        cout << (val[n][j] + up(n, j)) << ' ';
    }
    return 0;
}
