#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct segment_tree_beats {
    static constexpr ll inf = LLONG_MAX;
    struct S {
        ll sum, max1, max2, min1, min2;
        int len, maxc, minc;
        S(ll v = 0) :
            sum(v), max1(v), max2(-inf), min1(v), min2(+inf),
            len(1), maxc(1), minc(1) {}
    };
    static S op(const S& l, const S& r) {
        if (!l.len) return r;
        if (!r.len) return l;
        S s;
        s.sum = l.sum + r.sum;
        s.max1 = max(l.max1, r.max1);
        s.max2 = max(l.max2, r.max2);
        if (l.max1 < r.max1) s.max2 = max(s.max2, l.max1);
        if (r.max1 < l.max1) s.max2 = max(s.max2, r.max1);
        s.min1 = min(l.min1, r.min1);
        s.min2 = min(l.min2, r.min2);
        if (l.min1 > r.min1) s.min2 = min(s.min2, l.min1);
        if (r.min1 > l.min1) s.min2 = min(s.min2, r.min1);
        s.len = l.len + r.len;
        s.maxc = (l.max1 < r.max1 ? 0 : l.maxc) + (r.max1 < l.max1 ? 0 : r.maxc);
        s.minc = (l.min1 > r.min1 ? 0 : l.minc) + (r.min1 > l.min1 ? 0 : r.minc);
        return s;
    };
    static S e() {
        S s(0);
        s.len = s.maxc = s.minc = 0;
        s.max1 = -inf;
        s.min1 = +inf;
        return s;
    }
    S Map(ll f, S s) {
        if (!s.len) return s;
        s.sum += f * s.len;
        s.max1 += f;
        if (s.max2 != -inf) s.max2 += f;
        s.min1 += f;
        if (s.min2 != +inf) s.min2 += f;
        return s;
    }
    // Compose = `+`
    // Id = 0

    int N;
    vector<S> d;
    vector<ll> lz;

    void update(int i) { d[i] = op(d[2*i], d[2*i + 1]); }

    void apply_set_min(int i, ll x) {
        auto& s = d[i];
        if (!s.len || x >= s.max1) return;
        // assumes x > s.max2
        s.sum -= (s.max1 - x) * s.maxc;
        if (s.min1 == s.max1) s.min1 = x;
        else if (s.min2 == s.max1) s.min2 = x;
        s.max1 = x;
    }
    void apply_set_max(int i, ll x) {
        auto& s = d[i];
        if (!s.len || x <= s.min1) return;
        // assumes x < s.min2
        s.sum += (x - s.min1) * s.minc;
        if (s.max1 == s.min1) s.max1 = x;
        else if (s.max2 == s.min1) s.max2 = x;
        s.min1 = x;
    }
    void apply_add(int i, ll f) {
        d[i] = Map(f, d[i]);
        if (i < N) lz[i] += f;
    }

    void push(int i) {
        apply_add(2*i,     lz[i]);
        apply_add(2*i + 1, lz[i]);
        lz[i] = 0;
        for (int j : {2*i, 2*i + 1}) {
            if (d[j].max1 > d[i].max1) apply_set_min(j, d[i].max1);
            if (d[j].min1 < d[i].min1) apply_set_max(j, d[i].min1);
        }
    }

    segment_tree_beats(const vector<ll>& a) {
        int n = a.size();
        N = 1; while (N < n) N *= 2;
        d.assign(2*N, e());
        copy(a.begin(), a.end(), d.begin() + N);
        for (int i = N-1; i >= 1; --i) update(i);
        lz.assign(N, 0);
    }

    void set_min(int l, int r, ll x) { set_min(l, r, x, 1, 0, N); }
    void set_min(int ql, int qr, ll x, int i, int l, int r) {
        if (qr <= l || r <= ql || d[i].max1 <= x) return;
        if (ql <= l && r <= qr && d[i].max2 < x) { apply_set_min(i, x); return; }

        int m = (l + r)/2;
        push(i);
        set_min(ql, qr, x, 2*i,     l, m);
        set_min(ql, qr, x, 2*i + 1, m, r);
        update(i);
    }

    void set_max(int l, int r, ll x) { set_max(l, r, x, 1, 0, N); }
    void set_max(int ql, int qr, ll x, int i, int l, int r) {
        if (qr <= l || r <= ql || d[i].min1 >= x) return;
        if (ql <= l && r <= qr && d[i].min2 > x) { apply_set_max(i, x); return; }

        int m = (l + r)/2;
        push(i);
        set_max(ql, qr, x, 2*i,     l, m);
        set_max(ql, qr, x, 2*i + 1, m, r);
        update(i);
    }

    void add(int l, int r, ll x) { add(l, r, x, 1, 0, N); }
    void add(int ql, int qr, ll x, int i, int l, int r) {
        if (qr <= l || r <= ql) return;
        if (ql <= l && r <= qr) { apply_add(i, x); return; }

        int m = (l + r)/2;
        push(i);
        add(ql, qr, x, 2*i,     l, m);
        add(ql, qr, x, 2*i + 1, m, r);
        update(i);
    }

    ll get_sum(int l, int r) { return get_sum(l, r, 1, 0, N); }
    ll get_sum(int ql, int qr, int i, int l, int r) {
        if (qr <= l || r <= ql) return 0;
        if (ql <= l && r <= qr) return d[i].sum;

        int m = (l + r)/2;
        push(i);
        return get_sum(ql, qr, 2*i, l, m) + get_sum(ql, qr, 2*i + 1, m, r);
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<ll> a(n); for (ll& x : a) cin >> x;
    segment_tree_beats segt(a);
    while (q--) {
        int t, l, r; cin >> t >> l >> r;
        switch (t) {
            case 0: {
                ll b; cin >> b;
                segt.set_min(l, r, b);
                break;
            }
            case 1: {
                ll b; cin >> b;
                segt.set_max(l, r, b);
                break;
            }
            case 2: {
                ll b; cin >> b;
                segt.add(l, r, b);
                break;
            }
            case 3: {
                cout << segt.get_sum(l, r) << '\n';
                break;
            }
            default: break;
        }
    }

    return 0;
}
