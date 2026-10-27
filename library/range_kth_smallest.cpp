#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct compressor {
    vector<int> s;

    compressor(const vector<int>& a) : s(a) {
        sort(begin(s), end(s));
        s.erase(unique(begin(s), end(s)), end(s));
    }

    int enc(int x) {
        return lower_bound(begin(s), end(s), x) - begin(s);
    }
    int dec(int i) { return s[i]; }
};

struct segment_tree {
    vector<vector<int>> tr;
    int N;

    segment_tree(int n) {
        N = 1; while (N < n) N *= 2;
        tr.resize(2*N);
    }

    void insert(int i, int x) {
        for (i |= N; i > 0; i >>= 1) tr[i].push_back(x);
    }

    // Returns k-th (0-based) smallest value in interval [l, r).
    int kth(int l, int r, int k) {
        int i = 1;
        while (i < N) {
            int cnt =
                lower_bound(begin(tr[2*i]), end(tr[2*i]), r)
              - lower_bound(begin(tr[2*i]), end(tr[2*i]), l);
            if (k < cnt) i = 2*i;
            else i = 2*i + 1, k -= cnt;
        }
        return i^N;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    compressor cp(a); for (int& x : a) x = cp.enc(x);

    segment_tree segt(cp.s.size());
    for (int i = 0; i < n; ++i) segt.insert(a[i], i);

    while (q--) {
        int l, r, k; cin >> l >> r >> k;
        cout << cp.dec(segt.kth(l, r, k)) << '\n';
    }

    return 0;
}
