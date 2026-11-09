/*
 * Croatian Open Competition in Informatics, COCI 2011/2012, Contest #3
 * E. PLAĆE
 * QOJ 16671
 *
 * segment tree, Euler tour
 * Date: 2026.11.8
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 5e5+4;

int a[MAXN];
vector<int> chd[MAXN];
ii et[MAXN];

void dfs(int x, int& clk) {
    et[x].first = clk++;
    for (int y : chd[x]) dfs(y, clk);
    et[x].second = clk;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;
    vector<int> init(N);
    {
        vector<int> a(N+1);
        cin >> a[1];
        for (int x = 2; x <= N; ++x) {
            int px; cin >> a[x] >> px;
            chd[px].push_back(x);
        }
        int clk = 0; dfs(1, clk);

        for (int x = 1; x <= N; ++x) init[et[x].first] = a[x];
    }

    dual_segment_tree<int, int, plus{}, plus{}, integral_constant<int, 0>{}> segt(init);

    while (M--) {
        char c; cin >> c;
        int x, v;
        if (c == 'p') {
            cin >> x >> v;
            segt.apply(et[x].first+1, et[x].second, v);
        }
        else if (c == 'u') {
            cin >> x;
            cout << segt.get(et[x].first) << '\n';
        }
    }

    return 0;
}
