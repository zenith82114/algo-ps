#pragma once
#include<cassert>
#include<utility>
#include<vector>

struct directed_mst_graph {
    struct edge {
        int from = -1, to = -1;
        long long cost = -1;

        edge() {}
        edge(int x, int y, long long w): from(x), to(y), cost(w) {}
    };

    struct pairing_heap {
        struct node {
            edge e;
            long long delta = 0;
            node *chld = nullptr, *sibl = nullptr;

            node(int x, int y, long long w) : e(x, y, w) {}
            node(const edge& e) : e(e) {}
            ~node() {
                if (chld) delete chld;
                if (sibl) delete sibl;
            }

            long long get_cost() const { return e.cost + delta; }
        };
        node *root = nullptr;
        unsigned sz = 0;

        ~pairing_heap() { if (root) delete root; }

        node* merge(node *x, node *y) {
            if (!x) return y;
            if (!y) return x;
            if (x->get_cost() > y->get_cost()) std::swap(x, y);
            y->delta -= x->delta;
            y->sibl = x->chld;
            x->chld = y;
            return x;
        }

        long long& delta() {
            assert(root);
            return root->delta;
        }

        edge top() const {
            assert(root);
            return root->e;
        }

        void emplace(int x, int y, long long w) {
            ++sz;
            root = merge(root, new node(x, y, w));
        }

        void pop() {
            assert(root && sz > 0);
            --sz;
            node *x = nullptr;
            node *s = root->chld;
            root->chld = nullptr;

            while (s) {
                node *a = s;
                s = s->sibl;
                a->sibl = nullptr;
                a->delta += root->delta;
                node *b = nullptr;
                if (s) {
                    b = s;
                    s = s->sibl;
                    b->sibl = nullptr;
                    b->delta += root->delta;
                }
                a = merge(a, b);
                if (!x) x = a;
                else {
                    a->sibl = x->sibl;
                    x->sibl = a;
                }
            }
            root->chld = nullptr;
            root->sibl = nullptr;
            delete root;
            root = nullptr;

            while (x) {
                node *a = x;
                x = x->sibl;
                a->sibl = nullptr;
                root = merge(a, root);
            }
        }

        void meld(pairing_heap& h) {
            sz += h.sz;
            h.sz = 0;
            root = merge(root, h.root);
            h.root = nullptr;
        }
    };

    int n;
    std::vector<pairing_heap> heap;
    std::vector<int> wcc, scc, par;
    std::vector<edge> sel;
    std::vector<char> chk;

    int find_wcc(int x) {
        if (wcc[x] == -1) return x;
        return wcc[x] = find_wcc(wcc[x]);
    }

    int find_scc(int x) {
        if (scc[x] == -1) return x;
        return scc[x] = find_scc(scc[x]);
    }

    directed_mst_graph(int n)
        : n(n), heap(2*n), wcc(n, -1), scc(2*n, -1), par(2*n, -1),
          sel(2*n), chk(2*n, 0) {}

    void add_edge(int x, int y, long long w) {
        heap[y].emplace(x, y, w);
    }

    // Finds a directed MST (minimum-weight arborescence) `T` rooted at `s`
    // and returns `enter[y] = {x, w}` for each edge `(x, y ; w)` in `T`.
    // All vertices must be reachable from `s`.
    // Amortized O(m log n) Tarjan/Camerini.
    std::vector<std::pair<int, long long>> find_directed_mst(int s) {
        int pc = n;
        for (int x = 0; x < pc; ++x) if (x != s) {
            assert(find_scc(x) == x);
            while (heap[x].sz > 0 && find_scc(heap[x].top().from) == x) heap[x].pop();
            assert(heap[x].sz > 0);

            const edge e = sel[x] = heap[x].top();
            int u = find_wcc(e.from), v = find_wcc(e.to);
            if (u != v) wcc[u] = v;
            else {
                int nx = pc++;
                for (int y = x; y != nx; y = find_scc(sel[y].from)) {
                    heap[y].delta() = -sel[y].cost;
                    heap[nx].meld(heap[y]);
                    scc[y] = par[y] = nx;
                }
            }
        }

        std::vector<std::pair<int, long long>> enter(n);
        for (int x = pc - 1; x >= 0; --x) {
            if (x == s || chk[x]) continue;
            for (int y = sel[x].to; y != -1 && !chk[y]; y = par[y]) chk[y] = 1;
            enter[sel[x].to] = {sel[x].from, sel[x].cost};
        }
        return enter;
    }
};
