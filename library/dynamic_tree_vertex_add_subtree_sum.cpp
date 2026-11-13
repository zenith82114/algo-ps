#include<bits/stdc++.h>
#include"library/link_cut_tree.hpp"
using namespace std;
using ll = long long;

struct node : link_cut_node_base<node> {
    ll val, sum, vir_sum;

    node(ll v = 0) : val(v), sum(v), vir_sum(0) {}

    void update() {
        link_cut_node_base::update();
        sum = val + vir_sum;
        if (l) sum += l->sum;
        if (r) sum += r->sum;
    }

    void set_r(node *c) {
        if (r) vir_sum += r->sum;
        if (c) vir_sum -= c->sum;
        link_cut_node_base::set_r(c);
    }
};

struct link_cut_tree : link_cut_tree_base<node> {
    vector<node> nodes;

    link_cut_tree(const vector<int>& a) {
        nodes.reserve(a.size());
        for (int x : a) nodes.emplace_back(x);
    }

    void add_edge(int a, int b) {
        make_root(&nodes[a]);
        link(&nodes[a], &nodes[b]);
    }

    void remove_edge(int a, int b) {
        make_root(&nodes[a]);
        cut(&nodes[b]);
    }

    void vertex_add(int a, ll v) {
        access(&nodes[a]);
        nodes[a].val += v;
        nodes[a].update();
    }

    ll subtree_sum(int a, int p) {
        make_root(&nodes[p]);
        access(&nodes[a]);
        return nodes[a].val + nodes[a].vir_sum;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    link_cut_tree lct(a);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        lct.add_edge(x, y);
    }
    while (q--) {
        int op; cin >> op;
        switch (op) {
            case 0: {
                int a, b, c, d; cin >> a >> b >> c >> d;
                lct.remove_edge(a, b);
                lct.add_edge(c, d);
                break;
            }
            case 1: {
                int a, v; cin >> a >> v;
                lct.vertex_add(a, v);
                break;
            }
            case 2: {
                int a, p; cin >> a >> p;
                cout << lct.subtree_sum(a, p) << '\n';
                break;
            }
            default:
                break;
        }
    }
}
