/*
 * XOR MST
 * BOJ 16901
 *
 * DnC, trie
 * Date: 2023.5.1
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

class trie {
    struct node { int l = -1, r = -1; };
    vector<node> nodes;
public:
    trie() : nodes(1) {}
    void insert(int x) {
        int i = 0;
        for (int b = 1<<29; b; b >>= 1) {
            if (x & b) {
                if (nodes[i].r == -1) {
                    nodes[i].r = nodes.size();
                    nodes.emplace_back();
                }
                i = nodes[i].r;
            } else {
                if (nodes[i].l == -1) {
                    nodes[i].l = nodes.size();
                    nodes.emplace_back();
                }
                i = nodes[i].l;
            }
        }
    }
    int query(int x) {
        int i = 0, y = 0;
        for (int b = 1<<29; b; b >>= 1) {
            auto& [l, r] = nodes[i];
            if ((x & b && r != -1) || (~x & b && l == -1)) {
                i = r; y |= b;
            } else i = l;
        }
        return x ^ y;
    }
};

int A[int(2e5)];

ll dnc(int l, int r, int b) {
    if (l+1 == r || !b) return 0;
    if (A[l] & b || ~A[r-1] & b) return dnc(l, r, b>>1);

    int m = l; while (m < r && ~A[m] & b) ++m;
    ll ret = dnc(l, m, b>>1) + dnc(m, r, b>>1);

    trie tr;
    for (int i = l; i < m; ++i) tr.insert(A[i]);
    int w = INT_MAX;
    for (int i = m; i < r; ++i) w = min(w, tr.query(A[i]));
    return ret + w;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 0; i < n; ++i) cin >> A[i];
    sort(A, A + n);
    cout << dnc(0, n, 1<<29);
    return 0;
}
