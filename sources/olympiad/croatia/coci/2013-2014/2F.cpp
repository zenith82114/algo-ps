/*
 * Croatian Open Competition in Informatics, COCI 2013/2014, Contest #2
 * F. LINIJE
 * BOJ 9522
 *
 * bipartite matching
 * Date: 2025.9.5
 */

#include<bits/stdc++.h>
#include"library/bipartite_matching.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    bitset<501> X, Y;
    bipartite_matching gph(501, 501);
    int n; cin >> n;
    while (n--) {
        int x, y; cin >> x >> y;
        X.set(x); Y.set(y);
        gph.add_edge(x, y);
    }
    if (X.count() != Y.count()) {
        cout << "Mirko";
        return 0;
    }
    cout << (gph.max_matching().size() != X.count() ? "Mirko" : "Slavko");

    return 0;
}
