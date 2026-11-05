/*
 * Croatian Highschool Competitions in Informatics, 2009, Croatian Olympiad in Informatics 2009
 * B. OTOCI
 * QOJ 18854
 *
 * link-cut tree
 * Date: 2026.11.4
 */

#include<bits/stdc++.h>
#include"library/link_cut_tree.hpp"
using namespace std;
using ii = pair<int, int>;

struct node : link_cut_node_base<node> {
    int val = 0, sum = 0;

    node(int v) : val(v), sum(v) {}

    void update() {
        link_cut_node_base::update();
        sum = val;
        if (l) sum += l->sum;
        if (r) sum += r->sum;
    }
};

struct link_cut_tree : link_cut_tree_base<node> {
    vector<node> nodes;

    link_cut_tree(const vector<int>& a) {
        nodes.reserve(a.size()+1);
        nodes.emplace_back(-1); // dummy
        for (int x : a) nodes.emplace_back(x);
    }

    bool connected(int a, int b) {
        return same_tree(&nodes[a], &nodes[b]);
    }

    void connect(int a, int b) {
        make_root(&nodes[a]);
        return link(&nodes[a], &nodes[b]);
    }

    void update(int a, int v) {
        splay(&nodes[a]);
        nodes[a].val = v;
        nodes[a].update();
    }

    int path_sum(int a, int b) {
        node *x = &nodes[a], *y = &nodes[b];
        node *z = lca(y, x);
        int s = z->val;
        access(x); splay(z);
        if (z->r) s += z->r->sum;
        access(y); splay(z);
        if (z->r) s += z->r->sum;
        return s;
    }
};

int main() {
    ios_base::sync_with_stdio(false);

    int N; cin >> N;
    vector<int> a(N); for (int& x : a) cin >> x;
    link_cut_tree lct(a);

    int Q; cin >> Q;
    while (Q--) {
        string s; int a, b; cin >> s >> a >> b;
        if (s[0] == 'b') {
            if (lct.connected(a, b)) cout << "no" << endl;
            else {
                cout << "yes" << endl;
                lct.connect(a, b);
            }
        }
        else if (s[0] == 'p') lct.update(a, b);
        else {
            if (lct.connected(a, b)) cout << lct.path_sum(a, b) << endl;
            else cout << "impossible" << endl;
        }
    }

    return 0;
}
