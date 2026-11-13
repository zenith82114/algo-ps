#include<bits/stdc++.h>
#include"library/fenwick_tree.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct sqrt_decomposition {
    int n, B;
    vector<int> d, lz;

    sqrt_decomposition(int n)
        : n(n), B(max(1, (int)sqrt(n))), d(n), lz((n+B-1)/B) {};

    void increment_suffix(int i) {
        int b = i/B;
        for (int j = i; j < min(n, (b+1)*B); ++j) ++d[j];
        for (int j = b+1; j < (int)lz.size(); ++j) ++lz[j];
    }

    int get(int i) const { return d[i] + lz[i/B]; }
};

struct query { int id, l, r; };
struct event { int id, l, r, sgn; bool less; };

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<int> a(n); for (int& x : a) cin >> x;
    vector<query> que(q);
    for (int i = 0; i < q; ++i) {
        que[i].id = i;
        cin >> que[i].l >> que[i].r;
    }

    int m;
    {
        vector<int> as(a);
        sort(as.begin(), as.end());
        as.erase(unique(as.begin(), as.end()), as.end());
        for (int& x : a) x = lower_bound(as.begin(), as.end(), x) - as.begin();
        m = as.size();
    }

    vector<int> plt(n+1), pgt(n+1);
    {
        fenwick_tree<int> fw(m);
        for (int i = 0; i < n; ++i) {
            plt[i+1] = plt[i] + fw.sum(a[i]-1);
            pgt[i+1] = pgt[i] + i - fw.sum(a[i]);
            fw.add(a[i], 1);
        }
    }

    const int B = max(1, (int)sqrt(n));
    sort(que.begin(), que.end(), [B](const query& x, const query& y) {
        if (x.l/B != y.l/B) return x.l < y.l;
        return ((x.l/B) & 1) ? (x.r > y.r) : (x.r < y.r);
    });

    vector<ll> dt(q);
    {
        vector<vector<event>> evt(n+1);
        int L = 0, R = 0;
        for (const auto& [id, l, r] : que) {
            if (l < L) {
                evt[R].push_back({id, l, L, +1, true});
                dt[id] -= plt[L] - plt[l];
                L = l;
            }
            if (R < r) {
                evt[L].push_back({id, R, r, -1, false});
                dt[id] += pgt[r] - pgt[R];
                R = r;
            }
            if (L < l) {
                evt[R].push_back({id, L, l, -1, true});
                dt[id] += plt[l] - plt[L];
                L = l;
            }
            if (r < R) {
                evt[L].push_back({id, r, R, +1, false});
                dt[id] -= pgt[R] - pgt[r];
                R = r;
            }
        }

        sqrt_decomposition sd(m+1);
        for (int i = 0; i <= n; ++i) {
            for (const auto& e : evt[i]) {
                ll s = 0;
                if (e.less) {
                    for (int j = e.l; j < e.r; ++j) s += sd.get(a[j]);
                } else {
                    for (int j = e.l; j < e.r; ++j) s += i - sd.get(a[j]+1);
                }
                dt[e.id] += e.sgn * s;
            }
            sd.increment_suffix(a[i]+1);
        }
    }

    ll cnt = 0;
    vector<ll> ans(q);
    for (const auto& [id, l, r] : que) ans[id] = (cnt += dt[id]);
    for (ll x : ans) cout << x << '\n';

    return 0;
}
