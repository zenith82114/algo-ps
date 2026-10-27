#include<bits/stdc++.h>
#include"library/linear_algebra.hpp"
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<998244353>;

// Kirchhoff's theorem
mint count_spanning_trees(int n, const vector<ii>& edges) {
    matrix<mint> L(n, n);
    for (const auto& [x, y] : edges) {
        L[x][x] += 1; L[y][y] += 1;
        L[x][y] -= 1; L[y][x] -= 1;
    }

    // take the upper-left cofactor
    --L.n; --L.m;
    L.a.pop_back();
    for (auto& row : L.a) row.pop_back();
    // (-1)^(n+n) = 1, ignored
    return mat_det(L);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<ii> edges(m);
    for (auto& [x, y] : edges) cin >> x >> y;
    cout << count_spanning_trees(n, edges);
    return 0;
}
