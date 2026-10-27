#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

using mint = modint<998244353>;

struct union_find {
    vector<int> p;
    vector<mint> diff;  // diff[x] := f(x) - f(p[x])

    union_find(int n) : p(n, -1), diff(n, 0) {}

    int find(int x) {
        if (p[x] < 0) return x;
        int r = find(p[x]);
        diff[x] += diff[p[x]];
        return p[x] = r;
    }

    // f(x) <- f(y) + d ?
    int merge(int x, int y, int d) {
        int rx = find(x), ry = find(y);
        if (rx != ry) {
            if (p[rx] < p[ry]) swap(rx, ry), swap(x, y), d = -d;
            p[ry] += p[rx];
            p[rx] = ry;
            diff[rx] = diff[y] - diff[x] + d;
            return 1;
        }
        else return diff[x] == diff[y] + d;
    }

    // f(x) - f(y)
    int query(int x, int y) {
        if (find(x) == find(y)) return (diff[x] - diff[y]).val;
        else return -1;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    union_find dsu(n);

    while (q--) {
        int op, x, y; cin >> op >> x >> y;
        if (op == 0) {
            int d; cin >> d;
            cout << dsu.merge(x, y, d) << '\n';
        }
        else {
            cout << dsu.query(x, y) << '\n';
        }
    }

    return 0;
}
