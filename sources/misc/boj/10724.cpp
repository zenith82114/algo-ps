/*
 * Coder's High 2015 Side Contest
 * C2. 판게아 2
 * BOJ 10724
 *
 * link-cut tree
 * Date: 2023.3.25
 */

#include<bits/stdc++.h>
#include"library/link_cut_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct node : link_cut_node_base<node> {
    node *argmax = this;
    int id = -1, val = 0;

    node(int id = -1, int v = 0) : id(id), val(v) {}

    void update() {
        link_cut_node_base::update();
        argmax = this;
        if (l && argmax->val < l->argmax->val) argmax = l->argmax;
        if (r && argmax->val < r->argmax->val) argmax = r->argmax;
    }
};

struct link_cut_tree : link_cut_tree_base<node> {
    static node* path_argmax(node *x, node *y) {
        node *z = lca(y, x);
        node *u = z;
        access(x); splay(z);
        if (z->r && u->val < z->r->argmax->val) u = z->r->argmax;
        access(y); splay(z);
        if (z->r && u->val < z->r->argmax->val) u = z->r->argmax;
        return u;
    }
};

struct edge { int x, y, c; };

int main() {
    cin.tie(0)->sync_with_stdio(0);
    using lct = link_cut_tree;

    int tc; cin >> tc;
    while (tc--) {
        int n, m; cin >> n >> m;
        vector<edge> edges; edges.reserve(n + m);
        vector<node> nodes; nodes.reserve(2*n + m);
        nodes.resize(n);
        ll csum = 0;

        for (int i = 1; i < n; ++i) {
            int x, c; cin >> x >> c;
            auto *e = &nodes.emplace_back(i-1, c);
            lct::link(&nodes[i], e);
            lct::link(e, &nodes[x]);
            edges.push_back({i, x, c});
            csum += c;
        }

        ll ans = 0;
        for (int i = n; i < n + m; ++i) {
            int x, y, c; cin >> x >> y >> c;
            node *u = lct::path_argmax(&nodes[x], &nodes[y]);
            auto [a, b, c0] = edges[u->id];
            if (c < c0) {
                lct::cut(lct::get_parent(u) == &nodes[a] ? &nodes[b] : &nodes[a]);
                lct::cut(u);
                node *e = &nodes.emplace_back(edges.size(), c);
                lct::make_root(&nodes[x]);
                lct::link(&nodes[x], e);
                lct::link(e, &nodes[y]);
                edges.push_back({x, y, c});
                csum += c - c0;
            }
            ans ^= csum;
        }

        cout << ans << '\n';
    }

    return 0;
}
