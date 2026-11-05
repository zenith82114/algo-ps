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

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;

    struct edge { int x, y, w; };
    vector<edge> edges; edges.reserve(m);
    vector<node> nodes; nodes.reserve(n + m); nodes.resize(n);
    using lct = link_cut_tree;

    for (int id = 0; id < m; ++id) {
        int x, y, w; cin >> x >> y >> w;
        edges.push_back({ x, y, w });

        if (!lct::same_tree(&nodes[x], &nodes[y])) {
            node *e = &nodes.emplace_back(id, w);
            lct::make_root(&nodes[x]);
            lct::link(&nodes[x], e);
            lct::link(e, &nodes[y]);
            cout << "-1 ";
        }
        else {
            node *u = lct::path_argmax(&nodes[x], &nodes[y]);
            auto [a, b, w0] = edges[u->id];

            if (w < w0) {
                lct::cut(lct::get_parent(u) == &nodes[a] ? &nodes[b] : &nodes[a]);
                lct::cut(u);

                node *e = &nodes.emplace_back(id, w);
                lct::make_root(&nodes[x]);
                lct::link(&nodes[x], e);
                lct::link(e, &nodes[y]);
                cout << u->id << ' ';
            }
            else cout << id << ' ';
        }
    }

    return 0;
}
