/*
 * ICPC Japanese Alumni Group, JAG Summer Camp 2017 Day 3
 * K. Permutation Period
 * AtCoder
 *
 * treap
 * Date: 2026.11.2
 */

#include<bits/stdc++.h>
#include"library/number_theory.hpp"
#include"library/treap.hpp"
using namespace std;
using ll = long long;

struct node : treap_node_base<node> {
    node *p = nullptr;

    void update() {
        treap_node_base::update();
        if (l) l->p = this;
        if (r) r->p = this;
    }
};

struct treap : treap_base<node> {
    static void split(node *t, node *&u, node *&v, int n) {
        treap_base::split(t, u, v, n);
        if (u) u->p = nullptr;
        if (v) v->p = nullptr;
    }

    // Returns the root and the 1-based rank of `t`.
    static pair<node*, int> get_rank(node *t) {
        int rank = 1 + (t->l ? t->l->sz : 0);
        for (; t->p; t = t->p) {
            if (t->p->r == t) rank += 1 + (t->p->l ? t->p->l->sz : 0);
        }
        return {t, rank};
    }

    static node* make_end(node *t) {
        auto [root, k] = get_rank(t);
        if (k == root->sz) return root;
        node *u, *v;
        split(root, u, v, k);
        merge(root, v, u);
        return root;
    }
};

struct counter {
    static constexpr int MOD = 1e9 + 7;
    vector<int> spf;
    vector<array<int, 20>> freq;
    vector<int> mfreq;
    int ans;

    counter(int n)
      : spf(prime_sieve(n).first),
        freq(n+1),
        mfreq(n+1),
        ans(1) {
        for (auto& a : freq) a.fill(0);
    }

    void add(int i) {
        while (i > 1) {
            int p = spf[i], e = 0;
            while (spf[i] == p) i /= spf[i], e++;
            freq[p][e]++;
            if (mfreq[p] < e) {
                for (int j = mfreq[p]; j < e; ++j) ans = mul_mod(ans, p, MOD);
                mfreq[p] = e;
            }
        }
    }

    void remove(int i) {
        while (i > 1) {
            int p = spf[i], e = 0;
            while (spf[i] == p) i /= spf[i], e++;
            freq[p][e]--;
            if (mfreq[p] == e && !freq[p][e]) {
                for (; e && !freq[p][e]; --e) ans = div_mod(ans, p, MOD);
                mfreq[p] = e;
            }
        }
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<node> nodes(n+1);
    counter cnt(n);

    while (q--) {
        int i, j; cin >> i >> j;
        node *root_i = treap::get_rank(&nodes[i]).first;
        node *root_j = treap::get_rank(&nodes[j]).first;
        cnt.remove(root_i->sz);

        if (root_i != root_j) {
            cnt.remove(root_j->sz);
            root_i = treap::make_end(&nodes[i]);
            root_j = treap::make_end(&nodes[j]);
            node *root;
            treap::merge(root, root_i, root_j);
            cnt.add(root->sz);
        } else {
            node *root = treap::make_end(&nodes[i]);
            int rank_j = treap::get_rank(&nodes[j]).second;
            node *u, *v;
            treap::split(root, u, v, rank_j);
            cnt.add(u->sz);
            cnt.add(v->sz);
        }

        cout << cnt.ans << '\n';
    }

    return 0;
}
