/*
 * 트리와 쿼리 11
 * QOJ 18814
 *
 * link-cut tree
 * Date: 2026.11.3
 */

#include<bits/stdc++.h>
#include"library/link_cut_tree.hpp"
using namespace std;
using ii = pair<int, int>;

struct node : link_cut_node_base<node> {};

struct link_cut_tree : link_cut_tree_base<node> {};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;
    vector<node> nodes(n+1);
    using lct = link_cut_tree;

    while (m--) {
        int q, u, v; cin >> q;
        switch (q) {
            case 1: {
                cin >> u >> v;
                lct::link(&nodes[u], &nodes[v]);
                break;
            }
            case 2: {
                cin >> v;
                lct::cut(&nodes[v]);
                break;
            }
            case 3: {
                cin >> u >> v;
                cout << (lct::lca(&nodes[u], &nodes[v]) - &nodes[0]) << '\n';
                break;
            }
            default:
                break;
        }
    }

    return 0;
}
