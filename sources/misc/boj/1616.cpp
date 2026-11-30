/*
 * 드럼통 메시지
 * BOJ 1616
 *
 * Eulerian circuit (de Brujin sequence)
 * Date: 2023.8.7
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXV = 5e6;   // K^(M-1)

vector<int> adj[MAXV];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int K, M; cin >> K >> M;
    if (M == 1) {
        for (int x = 0; x < K; ++x) cout << x << ' ';
        return 0;
    }

    int E = 1; for (int i = 0; i < M; ++i) E *= K; // K^M
    int W = E/K/K;  // K^(M-2)

    for (int a = 0; a < K; ++a)
    for (int b = 0; b < W; ++b)
    for (int c = 0; c < K; ++c) {
        int x = a*W + b;
        int y = b*K + c;
        adj[x].push_back(y);
    }

    vector<int> st {0};
    while (!st.empty()) {
        int x = st.back();
        if (!adj[x].empty()) {
            st.push_back(adj[x].back());
            adj[x].pop_back();
        } else {
            if (st.size() > 1) cout << (x % K) << ' ';
            st.pop_back();
        }
    }

    return 0;
}
