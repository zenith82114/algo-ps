/*
 * Balkan Olympiad in Informatics, BOI 2011 Day 1
 * A. 2circles
 * QOJ 286
 *
 * binary search, half plane intersection, convex hull
 * Date: 2026.9.20
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr int MAXN = 5e4+4;
constexpr double EPS = 1e-9;

struct point {
    double x, y;

    point(double x, double y): x(x), y(y) {}

    double dist(const point& p) const {
        return hypot(x - p.x, y - p.y);
    }
};

struct line {
    double a, b, c;

    line(double a, double b, double c): a(a), b(b), c(c) {}

    bool inside(const point& p) const {
        return a*p.x + b*p.y + c > -EPS;
    }

    point intersection(const line& l) const {
        double d = a*l.b - b*l.a;
        assert(abs(d) >= EPS);
        return point((b*l.c - c*l.b) / d, (c*l.a - a*l.c) / d);
    }

    bool incompatible(const line& l) {
        // i.e., anti-parallel and no overlap
        if (abs(a*l.b - b*l.a) > EPS || a*l.a + b*l.b > 0) return false;
        return (-c/hypot(a,b)) > (l.c/hypot(l.a,l.b)) + EPS;
    }
};

int n;
array<int, MAXN> x, y;

bool decide(double r) {
    deque<point> p;
    deque<line> q;

    for (int i = 0; i < n; ++i) {
        int j = (i+1 < n ? i+1 : 0);
        double dx = x[j] - x[i], dy = y[j] - y[i];
        line l(-dy, dx, dy*x[i] - dx*y[i] - r*hypot(dx,dy));

        // assuming three consecutive vertices are never collinear
        // parallel handling omitted

        while (!p.empty() && !l.inside(p.back())) p.pop_back(), q.pop_back();
        while (!p.empty() && !l.inside(p.front())) p.pop_front(), q.pop_front();

        // anti-parallel handling
        if (!q.empty()) {
            if (q.back().incompatible(l)) return false;
            else p.push_back(q.back().intersection(l));
        }

        q.push_back(l);
    }
    while (q.size() >= 3u && !q.front().inside(q[q.size()-2].intersection(q.back()))) {
        p.pop_back(), q.pop_back();
    }
    while (q.size() >= 3u && !q.back().inside(q[0].intersection(q[1]))) {
        p.pop_front(), q.pop_front();
    }

    int m = q.size();
    if (m < 3) return false;

    p.push_back(q.back().intersection(q.front()));

    auto nxt = [m](int i) { return (i+1 < m ? i+1 : 0); };

    double diam = 0.;
    for (int i = 0, j = 1; i < m; ++i) {
        while (p[i].dist(p[j]) < p[i].dist(p[nxt(j)])) j = nxt(j);
        diam = max(diam, p[i].dist(p[j]));
    }
    return diam >= 2*r;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    cin >> n;
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];

    double lo = 0., hi = 3e7;
    while (lo + 1e-4 < hi) {
        double mid = (lo+hi)/2;
        (decide(mid) ? lo : hi) = mid;
    }
    cout << fixed << setprecision(3) << lo;
    return 0;
}
