#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct binary_trie {
    struct node { int c[2] {-1, -1}, p = -1; };
    vector<node> tr;

    binary_trie() : tr(1) {}

    int _search(int x) {
        int u = 0;
        for (int i = 29; i >= 0; --i) {
            int v = tr[u].c[(x>>i)&1];
            if (v == -1) return -1;
            u = v;
        }
        return u;
    }

    void insert(int x) {
        int u = _search(x);
        if (u != -1) return;
        u = 0;
        for (int i = 29; i >= 0; --i) {
            int b = (x>>i)&1;
            if (tr[u].c[b] == -1) {
                tr[u].c[b] = tr.size();
                tr.emplace_back();
                tr.back().p = u;
            }
            u = tr[u].c[b];
        }
    }

    void remove(int x) {
        int u = _search(x);
        if (u == -1) return;
        for (int i = 0; i < 30; ++i) {
            int p = tr[u].p;
            int b = (x>>i)&1;
            tr[p].c[b] = -1;
            if (tr[p].c[b^1] == -1) u = p;
            else return;
        }
    }

    int xor_min(int x) {
        int ans = 0;
        int u = 0;
        for (int i = 29; i >= 0; --i) {
            int b = (x>>i)&1;
            if (tr[u].c[b] == -1) {
                ans |= (1<<i);
                b ^= 1;
            }
            assert(tr[u].c[b] != -1);
            u = tr[u].c[b];
        }
        return ans;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    binary_trie bt;

    int q; cin >> q;
    while (q--) {
        int op, x; cin >> op >> x;
        if (op == 0) bt.insert(x);
        else if (op == 1) bt.remove(x);
        else cout << bt.xor_min(x) << '\n';
    }

    return 0;
}
