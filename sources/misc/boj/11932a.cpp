/*
 * 트리와 K번째 수
 * BOJ 11932
 *
 * persistent segment tree
 * Date: 2023.1.2
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

#include<bits/stdc++.h>
using namespace std;

class persistent_segment_tree {
    class compressor {
        vector<int> ar;
    public:
        compressor(const vector<int>& data) {
            ar = data;
            sort(ar.begin(), ar.end());
        }
        int encode(int x) {
            return lower_bound(ar.begin(), ar.end(), x) - ar.begin();
        }
        int decode(int i) { return ar[i]; }
    } comp;

    struct node {
        int l = -1, r = -1, val = 0;
    };
    vector<int> roots;
    vector<node> nodes;
    vector<int> dep;
    vector<vector<int>> par;
    int N, lgN;

    void init_util(int n, int s, int e) {
        if (s == e) return;
        nodes[n].l = nodes.size();
        nodes[n].r = nodes.size() + 1;
        nodes.emplace_back();
        nodes.emplace_back();
        int m = (s + e)>>1;
        init_util(nodes[n].l, s, m);
        init_util(nodes[n].r, m+1, e);
    }
    void insert_util(int pn, int n, int s, int e, int i) {
        if (i < s || e < i) return;
        if (s == e) {
            nodes[n].val++;
            return;
        }
        int m = (s + e)>>1;
        if (i <= m) {
            nodes[n].l = nodes.size();
            nodes[n].r = nodes[pn].r;
            nodes.emplace_back();
            insert_util(nodes[pn].l, nodes[n].l, s, m, i);
        }
        else {
            nodes[n].l = nodes[pn].l;
            nodes[n].r = nodes.size();
            nodes.emplace_back();
            insert_util(nodes[pn].r, nodes[n].r, m+1, e, i);
        }
        nodes[n].val = nodes[nodes[n].l].val + nodes[nodes[n].r].val;
    }
    void dfs(int px, int x, const vector<vector<int>>& tree, const vector<int>& wgt) {
        for (const int& y : tree[x]) if (y != px) {
            roots[y] = nodes.size();
            nodes.emplace_back();
            insert_util(roots[x], roots[y], 0, N-1, comp.encode(wgt[y]));
            dep[y] = dep[x] + 1;
            par[0][y] = x;
            dfs(x, y, tree, wgt);
        }
    }
    int query_util(int n1, int n2, int n3, int n4, int s, int e, int k) {
        if (s == e) return s;
        int m = (s + e)>>1;
        int d = nodes[nodes[n1].l].val + nodes[nodes[n2].l].val
                - nodes[nodes[n3].l].val - nodes[nodes[n4].l].val;
        if (k <= d)
            return query_util(nodes[n1].l, nodes[n2].l, nodes[n3].l, nodes[n4].l, s, m, k);
        else
            return query_util(nodes[n1].r, nodes[n2].r, nodes[n3].r, nodes[n4].r, m+1, e, k - d);
    }
public:
    persistent_segment_tree(const vector<vector<int>>& tree, const vector<int>& wgt)
    : comp(wgt), N(tree.size() - 1) {
        roots.resize(N+1, 0);
        nodes.emplace_back();
        init_util(0, 0, N-1);

        roots[1] = nodes.size();
        nodes.emplace_back();
        insert_util(roots[0], roots[1], 0, N-1, comp.encode(wgt[1]));

        dep.resize(N+1, 0);
        lgN = [](int n) {
            int k = 0;
            for (; n > 1; n >>= 1) k++;
            return k;
        }(N);
        par.resize(lgN+1, vector<int>(N+1, -1));
        dfs(0, 1, tree, wgt);

        for (int i = 1; i <= lgN; ++i)
        for (int x = 2; x <= N; ++x) if (par[i-1][x] > 0) {
            par[i][x] = par[i-1][par[i-1][x]];
        }
    }
    int query(int x, int y, int k) {
        int a = x, b = y;
        if (dep[a] < dep[b]) swap(a, b);
        for (int d = dep[a] - dep[b], k = 0; d; d >>= 1, ++k) {
            if (d&1) a = par[k][a];
        }

        if (a != b) {
            for (int k = lgN; k > -1; --k) if (par[k][a] != par[k][b]) {
                a = par[k][a];
                b = par[k][b];
            }
            a = par[0][a];
        }
        int pa = a != 1 ? par[0][a] : 0;
        return comp.decode(
            query_util(roots[x], roots[y], roots[a], roots[pa], 0, N-1, k)
        );
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; cin >> n >> m;

    vector<int> wgt(n+1);
    wgt[0] = INT_MAX;
    for (int i = 1; i <= n; ++i) cin >> wgt[i];

    vector<vector<int>> tree(n+1);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        tree[x].push_back(y);
        tree[y].push_back(x);
    }

    persistent_segment_tree psegt(tree, wgt);
    while (m--) {
        int x, y, k; cin >> x >> y >> k;
        cout << psegt.query(x, y, k) << '\n';
    }

    return 0;
}
