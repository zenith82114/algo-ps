/*
 * 수열과 쿼리 2
 * QOJ 18760
 *
 * splay tree
 * Date: 2026.9.1
 */

#include<bits/stdc++.h>
#include"library/splay_tree.hpp"
using namespace std;
using u32 = unsigned;
using ii = pair<int, int>;

constexpr int MAXK = 10;

u32 binom[MAXK+1][MAXK+1];

struct node : splay_node_base<node> {
    u32 val, sum[MAXK+1];

    node(u32 v = 0) : val(v) { update(); }

    void update() {
        splay_node_base::update();

        int d = (l ? l->sz : 0) + 1;
        u32 dpow[MAXK+1] {1,};
        for (int k = 1; k <= MAXK; ++k) dpow[k] = dpow[k-1] * d;

        for (int k = 0; k <= MAXK; ++k) {
            sum[k] = val * dpow[k];
            if (l) sum[k] += l->sum[k];
            if (r) for (int j = 0; j <= k; ++j) {
                sum[k] += binom[k][j] * dpow[k-j] * r->sum[j];
            }
        }
    }
};

struct splay_tree : splay_tree_base<node> {
    deque<node> nodes;

    splay_tree(const vector<u32>& a) {
        init(a.size(), [&](int i) { return &nodes.emplace_back(a[i]); });
    }

    void insert(int p, u32 v) {
        splay_tree_base::insert(p, &nodes.emplace_back(v));
    }

    void erase(int p) {
        splay_tree_base::erase(p, p+1);
    }

    void update(int p, u32 v) {
        node *x = range(p, p+1);
        x->val = v;
        x->update();
    }

    u32 query(int l, int r, int k) {
        node *x = range(l, r);
        return x ? x->sum[k] : 0;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    for (int a = 0; a <= MAXK; ++a) {
        binom[a][0] = binom[a][a] = 1;
        for (int b = 1; b < a; ++b) {
            binom[a][b] = binom[a-1][b-1] + binom[a-1][b];
        }
    }

    int n; cin >> n;
    vector<u32> a(n);
    for (u32& x : a) cin >> x;
    splay_tree T(a);

    int m; cin >> m;
    while (m--) {
        int op; cin >> op;
        int p; u32 v;
        int l, r, k;

        switch (op) {
            case 1:
                cin >> p >> v;
                T.insert(p, v);
                break;
            case 2:
                cin >> p;
                T.erase(p);
                break;
            case 3:
                cin >> p >> v;
                T.update(p, v);
                break;
            case 4:
                cin >> l >> r >> k;
                cout << T.query(l, r+1, k) << '\n';
                break;
        }
    }
    return 0;
}
