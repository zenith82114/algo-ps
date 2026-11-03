/*
 * ICPC, Regionals, Europe, Central Europe Regional Contest, CERC 2007
 * I. Robotic Sort
 * QOJ 16135
 *
 * splay tree
 * Date: 2026.11.3
 */

#include<bits/stdc++.h>
#include"library/splay_tree.hpp"
using namespace std;

struct node : splay_node_base<node> {
    int val, val_min;
    bool rev;

    node(int v = 0) : val(v), val_min(v), rev(false) {}

    void update() {
        splay_node_base::update();
        val_min = val;
        if (l) val_min = min(val_min, l->val_min);
        if (r) val_min = min(val_min, r->val_min);
    }

    void push() {
        if (!rev) return;
        if (l) l->rev = !l->rev;
        if (r) r->rev = !r->rev;
        swap(l, r);
        rev = false;
    }
};

struct splay_tree : splay_tree_base<node> {
    vector<node> nodes;

    splay_tree(const vector<int>& V) {
        int n = V.size();
        nodes.reserve(n);
        init(n, [&](int i) { return &nodes.emplace_back(V[i]); });
    }

    node* get_min(int l, int r) {
        node *x = range(l, r);
        while (true) {
            x->push();
            if (x->l && x->l->val_min == x->val_min) x = x->l;
            else if (x->val == x->val_min) break;
            else x = x->r;
        }
        splay(x);
        return x;
    }

    void reverse(int l, int r) {
        node *x = range(l, r);
        if (x) x->rev = !x->rev;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    for (; N; cin >> N) {
        vector<int> V(N);
        {
            int M = 0;
            for (int i = 0; i < N; ++i) {
                cin >> V[i];
                M = max(M, V[i]);
            }
            vector<int> C(M+1, 0);
            for (int i = 0; i < N; ++i) ++C[V[i]];
            for (int i = 0; i < M; ++i) C[i+1] += C[i];
            for (int i = N-1; i >= 0; --i) V[i] = C[V[i]]--;
        }

        splay_tree T(V);
        for (int i = 0; i < N; ++i) {
            int j = T.get_min(i, N)->l->sz;    // left dummy included
            T.reverse(i, j);
            cout << j << ' ';
        }
        cout << '\n';
    }
    return 0;
}
