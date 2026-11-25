#pragma once
#include<cassert>
#include<utility>
#include<vector>

struct directed_mst_graph {
    struct edge {
        int from = -1, to = -1;
        long long cost = -1;

        edge() {}
        edge(int x, int y, long long w) : from(x), to(y), cost(w) {}
    };

    struct node {
        edge e;
        long long delta = 0;
        int chld = -1, sibl = -1;

        node(int x, int y, long long w) : e(x, y, w) {}

        long long get_cost() const { return e.cost + delta; }
    };

    struct pairing_heap {
        int root = -1;
        unsigned sz = 0;
    };

    std::vector<node> nodes;

    int merge(int x, int y) {
        if (x == -1) return y;
        if (y == -1) return x;
        if (nodes[x].get_cost() > nodes[y].get_cost()) std::swap(x, y);
        nodes[y].delta -= nodes[x].delta;
        nodes[y].sibl = nodes[x].chld;
        nodes[x].chld = y;
        return x;
    }

    edge top(const pairing_heap& h) const {
        assert(h.root != -1);
        return nodes[h.root].e;
    }

    void emplace(pairing_heap& h, int x, int y, long long w) {
        ++h.sz;
        nodes.emplace_back(x, y, w);
        h.root = merge(h.root, (int)nodes.size() - 1);
    }

    void pop(pairing_heap& h) {
        assert(h.root != -1 && h.sz > 0);
        --h.sz;
        const long long d = nodes[h.root].delta;
        int x = -1, s = nodes[h.root].chld;

        while (s != -1) {
            int a = s;
            s = nodes[a].sibl;
            nodes[a].sibl = -1;
            nodes[a].delta += d;
            int b = -1;
            if (s != -1) {
                b = s;
                s = nodes[b].sibl;
                nodes[b].sibl = -1;
                nodes[b].delta += d;
            }
            a = merge(a, b);
            if (x == -1) x = a;
            else {
                nodes[a].sibl = nodes[x].sibl;
                nodes[x].sibl = a;
            }
        }
        h.root = -1;

        while (x != -1) {
            int a = x;
            x = nodes[a].sibl;
            nodes[a].sibl = -1;
            h.root = merge(a, h.root);
        }
    }

    void meld(pairing_heap& h, pairing_heap& g) {
        h.sz += g.sz;
        g.sz = 0;
        h.root = merge(h.root, g.root);
        g.root = -1;
    }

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
        emplace(heap[y], x, y, w);
    }

    // Finds a directed MST (minimum-weight arborescence) `T` rooted at `s`
    // and returns `enter[y] = {x, w}` for each edge `(x, y ; w)` in `T`.
    // All vertices must be reachable from `s`.
    // Amortized O(m log n) Tarjan/Camerini.
    std::vector<std::pair<int, long long>> find_directed_mst(int s) {
        int pc = n;
        for (int x = 0; x < pc; ++x) if (x != s) {
            assert(find_scc(x) == x);
            while (heap[x].sz > 0 && find_scc(top(heap[x]).from) == x) pop(heap[x]);
            assert(heap[x].sz > 0);

            const edge e = sel[x] = top(heap[x]);
            int u = find_wcc(e.from), v = find_wcc(e.to);
            if (u != v) wcc[u] = v;
            else {
                int nx = pc++;
                for (int y = x; y != nx; y = find_scc(sel[y].from)) {
                    assert(heap[y].root != -1);
                    nodes[heap[y].root].delta = -sel[y].cost;
                    meld(heap[nx], heap[y]);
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
