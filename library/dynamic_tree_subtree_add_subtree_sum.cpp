#include<bits/stdc++.h>
#include"library/link_cut_tree.hpp"
using namespace std;
using ll = long long;

struct node : link_cut_node_base<node> {
    ll val, sum, lz, vir_sum, vir_lz;
    int sz, vir_sz;

    node(ll v = 0)
        : val(v), sum(v), lz(0), vir_sum(0), vir_lz(0),
          sz(1), vir_sz(0) {}

    void update() {
        link_cut_node_base::update();
        sum = val + vir_sum;
        sz = 1 + vir_sz;
        if (l) { sum += l->sum; sz += l->sz; }
        if (r) { sum += r->sum; sz += r->sz; }
    }

    void apply(ll v) {
        val += v;
        sum += v * sz;
        lz += v;
        vir_sum += v * vir_sz;
        vir_lz += v;
    }

    void push() {
        link_cut_node_base::push();
        if (l) l->apply(lz);
        if (r) r->apply(lz);
        lz = 0;
    }

    void set_r(node *c) {
        if (r) {
            vir_sum += r->sum;
            vir_sz += r->sz;
            r->apply(-vir_lz);
        }
        if (c) {
            c->apply(vir_lz);
            vir_sum -= c->sum;
            vir_sz -= c->sz;
        }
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

    void subtree_add(int a, int p, ll v) {
        make_root(&nodes[p]);
        access(&nodes[a]);
        // nodes[a].l is preferred path ancestors; cannot do nodes[a].apply(v)
        nodes[a].val += v;
        nodes[a].vir_sum += v * nodes[a].vir_sz;
        nodes[a].vir_lz += v;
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
                int a, p, v; cin >> a >> p >> v;
                lct.subtree_add(a, p, v);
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
