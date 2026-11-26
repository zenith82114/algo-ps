/*
 * 반평면 땅따먹기 2
 * BOJ 12876
 *
 * segment tree, convex hull trick
 * Date: 2023.9.17
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;

struct line {
    ll y0, m;
    line(): y0(LLONG_MIN), m(0) {}
    line(ll y0, ll m): y0(y0), m(m) {}
    ll eval(ll x) const { return y0 + m*x; }
};

class segment_tree {
    vector<vector<line>> ar;
    int n;
public:
    segment_tree(int sz) {
        n = 1; while (n < sz) n *= 2;
        ar.resize(2*n);
    }
    void insert(int i, int j, line ln) {
        for (i |= n, j |= n; i <= j; i >>= 1, j >>= 1) {
            if ( i&1) ar[i++].push_back(ln);
            if (~j&1) ar[j--].push_back(ln);
        }
    }
    void setup() {
        auto ccw = [] (const line& a, const line& b, const line& c) {
            ll y1 = a.y0 - b.y0, y2 = b.y0 - c.y0;
            ll m1 = a.m - b.m, m2 = b.m - c.m;
            return y1*m2 <= y2*m1;
        };
        for (int i = 1; i < 2*n; ++i) {
            auto& v = ar[i];
            vector<line> nv; int sz = 0;
            sort(v.begin(), v.end(), [] (const line& a, const line& b) {
                return a.m != b.m ? a.m < b.m : a.y0 < b.y0;
            });
            for (const auto& ln : v) {
                if (sz > 0 && nv[sz-1].m == ln.m) {
                    --sz, nv.pop_back();
                }
                while (sz > 1 && ccw(nv[sz-2], nv[sz-1], ln)) {
                    --sz, nv.pop_back();
                }
                ++sz, nv.push_back(ln);
            }
            v.swap(nv);
        }
    }
    ll query(int i, ll x) {
        ll ans = LLONG_MIN;
        for (i |= n; i; i >>= 1) if (!ar[i].empty()) {
            const auto& v = ar[i];
            int l = -1, r = v.size() - 1;
            while (l+1 < r) {
                int mid = (l + r)>>1;
                (v[mid].eval(x) < v[mid+1].eval(x) ? l : r) = mid;
            }
            ans = max(ans, v[r].eval(x));
        }
        return ans;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    segment_tree segt(n+1);
    vector<line> lines(n+1);
    vector<pair<int, ll>> queries;

    for (int j = 1; j <= n; ++j) {
        int op; cin >> op;
        if (op == 1) {
            cin >> lines[j].m >> lines[j].y0;
        } else if (op == 2) {
            int i; cin >> i;
            segt.insert(i, j, lines[i]);
            lines[i].y0 = LLONG_MIN;
        } else {
            ll x; cin >> x;
            queries.emplace_back(j, x);
        }
    }
    for (int j = 1; j <= n; ++j) if (lines[j].y0 != LLONG_MIN) {
        segt.insert(j, n, lines[j]);
    }
    segt.setup();
    for (auto [i, x] : queries) {
        ll ans = segt.query(i, x);
        if (ans == LLONG_MIN) cout << "EMPTY\n";
        else cout << ans << '\n';
    }
    return 0;
}
