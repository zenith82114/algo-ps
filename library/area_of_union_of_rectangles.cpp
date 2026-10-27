#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct segment_tree {
    int N;
    vector<int> cnt, len, val;

    void _update(int p) {
        if (cnt[p]) val[p] = len[p];
        else val[p] = (p < N) ? (val[p<<1] + val[p<<1|1]) : 0;
    }

    void _apply(int p, int x) {
        cnt[p] += x;
        _update(p);
    }

    segment_tree(const vector<int>& ys) {
        int sz = ys.size();
        N = 1; while (N < sz) N *= 2;
        cnt.assign(2*N, 0);
        val.assign(2*N, 0);
        len.assign(2*N, 0);
        for (int i = 0; i < sz-1; ++i) len[N + i] = ys[i+1] - ys[i];
        for (int i = N-1; i > 0; --i) len[i] = len[i<<1] + len[i<<1|1];
    }

    void add(int l, int r, int x) {
        l |= N; r |= N;
        for (int i = l, j = r; i <= j; i >>= 1, j >>= 1) {
            if ( i&1) _apply(i++, x);
            if (~j&1) _apply(j--, x);
        }
        for (int i = 1; (l>>i) > 0; ++i) {
            _update(l>>i);
            _update(r>>i);
        }
    }

    int query() { return val[1]; }
};

struct rectangle_union_area {
    struct edge {
        int x, yl, yh;
        bool is_left;
        bool operator<(const edge &rhs) const {
            return x < rhs.x;
        }
    };
    vector<edge> edges;

    void add_rectangle(int xl, int yl, int xh, int yh) {
        edges.push_back({ xl, yl, yh, true });
        edges.push_back({ xh, yl, yh, false });
    }

    ll run() {
        vector<int> ys;
        for (auto& e : edges) {
            ys.push_back(e.yl);
            ys.push_back(e.yh);
        }
        sort(begin(edges), end(edges));
        sort(begin(ys), end(ys));
        ys.erase(unique(begin(ys), end(ys)), end(ys));
        segment_tree segt(ys);

        auto enc = [&](int y) {
            return distance(ys.begin(), lower_bound(ys.begin(), ys.end(), y));
        };

        int x_pre = -1e9;
        ll ans = 0;
        for (auto& e : edges) {
            ans += (ll)segt.query() * (e.x - x_pre);
            x_pre = e.x;
            segt.add(enc(e.yl), enc(e.yh)-1, e.is_left ? +1 : -1);
        }
        return ans;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    rectangle_union_area soln;
    int n; cin >> n;
    while (n--) {
        int xl, yl, xh, yh; cin >> xl >> yl >> xh >> yh;
        soln.add_rectangle(xl, yl, xh, yh);
    }
    cout << soln.run();
    return 0;
}
