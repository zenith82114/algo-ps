/*
 * ICPC, Regionals, Europe, Southwestern Europe Regional Contest, SWERC 2015
 * F. Landscaping
 * QOJ 3810
 *
 * max-flow min-cut duality
 * Date: 2026.11.6
 */

#include<bits/stdc++.h>
#include"library/graph_flow.hpp"
using namespace std;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M, A, B; cin >> N >> M >> A >> B;
    const int S = N*M;
    const int T = S+1;
    max_flow<int> mf(N*M + 2);

    for (int i = 0; i < N; ++i)
    for (int j = 0; j < M; ++j) {
        int x = i*M + j;
        char c; cin >> c;
        if (c == '.') mf.add_edge(S, x, B);
        else          mf.add_edge(x, T, B);
        if (i) mf.add_edge(x, x-M, A), mf.add_edge(x-M, x, A);
        if (j) mf.add_edge(x, x-1, A), mf.add_edge(x-1, x, A);
    }

    cout << mf.flow(S, T);
    return 0;
}
