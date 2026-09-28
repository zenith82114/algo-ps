/*
 * Asia-Pacific Informatics Olympiad, APIO 2010
 * C. Signaling
 * QOJ 393
 *
 * rotating sweep line
 * Date: 2026.9.28
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;

struct vec2 {
    i64 x, y;

    vec2 operator-(const vec2& v) const {
        return { x - v.x, y - v.y };
    }
    int half() const {
        return (y > 0 || (y == 0 && x > 0)) ? 1 : 0;
    }
};
i64 cross(const vec2& v, const vec2& w) {
    return v.x*w.y - v.y*w.x;
}

i64 ch2(i64 n) { return n*(n-1)/2; }
i64 ch3(i64 n) { return n*(n-1)*(n-2)/6; }

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<vec2> p(n);
    for (auto& [x, y] : p) cin >> x >> y;
    i64 cnt = 0;

    for (int c = 0; c < n; ++c) {
        vector<vec2> v; v.reserve(n-1);
        for (int i = 0; i < n; ++i) if (i != c) v.push_back(p[i] - p[c]);

        sort(begin(v), end(v), [](const vec2& v, const vec2& w) {
            if (v.half() != w.half()) return v.half() < w.half();
            return cross(v, w) > 0;
        });

        for (int i = 0, j = 1; i < n-1; ++i) {
            j = max(j, i+1);
            while (j < i + n-1 && cross(v[i], v[j%(n-1)]) > 0) ++j;
            cnt += ch2(j - i -1);
        }
    }

    cnt = n*ch3(n-1) - cnt;
    double ans = (double)(n+3)/2. - (double)cnt/ch3(n);
    cout << ans;
    return 0;
}
