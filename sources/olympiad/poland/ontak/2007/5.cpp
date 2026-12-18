/*
 * POI Training Camp, ONTAK 2007
 * 5. Mapy
 * BOJ 8524
 *
 * half plane intersection
 * Date: 2026.12.18
 */

#include<bits/stdc++.h>
using namespace std;
using u16 = uint16_t;
using u32 = uint32_t;
using u64 = uint64_t;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e6;

struct rect {
    u32 key;
    u16 a, b;
    int c[4];
} rects[MAXN];

struct line { int a, b, c; };

inline int cross(const line& p, const line& q) {
    return p.a*q.b - p.b*q.a;
}

inline ll orient(const line& p, const line& q, const line& r) {
    return (ll)p.c*cross(q, r) + (ll)q.c*cross(r, p) + (ll)r.c*cross(p, q);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    for (int i = 0; i < n; ++i) {
        int x[4], y[4];
        for (int j : {0,1,2,3}) cin >> x[j] >> y[j];

        int a = 0, b = 0;
        for (int j = 0; j < 4; ++j) {
            a = x[(j+1)&3] - x[j], b = y[(j+1)&3] - y[j];
            if (a > 0 && b >= 0) break;
        }

        int lo0 = INT_MAX, hi0 = INT_MIN;
        int lo1 = INT_MAX, hi1 = INT_MIN;
        for (int j = 0; j < 4; ++j) {
            int p = a*x[j] + b*y[j];
            int q = -b*x[j] + a*y[j];
            lo0 = min(lo0, p);
            hi0 = max(hi0, p);
            lo1 = min(lo1, q);
            hi1 = max(hi1, q);
        }

        auto& r = rects[i];
        r.key = ((u64)b << 29)/(a + b); // monotonic over [0, pi/4)
        r.a = a;
        r.b = b;
        r.c[0] = hi0;
        r.c[1] = hi1;
        r.c[2] = -lo0;
        r.c[3] = -lo1;
    }
    sort(rects, rects + n, [](const rect& r, const rect& s) {
        return r.key < s.key;
    });

    deque<line> q;
    for (int k = 0; k < 4; ++k) {
        for (int i = 0; i < n;) {
            int best = i, j = i+1;
            while (j < n && rects[j].key == rects[i].key) {
                if ((ll)rects[j].c[k] * rects[best].a <
                    (ll)rects[best].c[k] * rects[j].a) {
                    best = j;
                }
                ++j;
            }
            i = j;

            line l = [](const rect& r, int k) -> line {
                int a = r.a, b = r.b;
                switch (k) {
                    case 0:  return { a,  b, r.c[0]};
                    case 1:  return {-b,  a, r.c[1]};
                    case 2:  return {-a, -b, r.c[2]};
                    default: return { b, -a, r.c[3]};
                }
            }(rects[best], k);

            while (q.size() > 1 && orient(q[q.size()-2], q.back(), l) <= 0) {
                q.pop_back();
            }
            q.push_back(l);
        }
    }

    while (q.size() > 2) {
        if (orient(q[q.size()-2], q.back(), q[0]) <= 0) q.pop_back();
        else if (orient(q.back(), q[0], q[1]) <= 0) q.pop_front();
        else break;
    }
    cout << q.size();
    return 0;
}
