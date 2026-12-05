/*
 * USA Computing Olympiad, USACO February 2015 Contest, Gold
 * 3. Fencing the Herd
 * BOJ 10746
 *
 * DnC, convex hull
 * Date: 2026.12.4
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct action {
    int id;         // -1: point add, otherwise: line query
    vec2<int> v;
};

struct sorted_data {
    vector<vec2<int>> P;    // lexicographic
    vector<action> Q;       // polar angle (-pi, pi]
};

vector<vec2<int>> convex_hull_sorted(const vector<vec2<int>>& P) {
    int n = P.size();
    if (n < 3) return P;

    vector<vec2<int>> H;
    auto add = [&](vec2<int> p, size_t floor) {
        while (H.size() > floor && cross(H[H.size()-2], H.back(), p) <= 0) {
            H.pop_back();
        }
        H.push_back(p);
    };
    for (int i = 0; i < n; ++i) add(P[i], 1);
    for (int i = n-2, lower = H.size(); i >= 0; --i) add(P[i], lower);
    H.pop_back();
    return H;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, q; cin >> n >> q;
    vector<action> act;
    while (n--) {
        vec2<int> v; cin >> v;
        act.emplace_back(-1, v);
    }
    vector<ll> c(q);
    vector<int> qid;
    for (int i = 0; i < q; ++i) {
        int op; cin >> op;
        vec2<int> v; cin >> v;
        if (op == 1) act.emplace_back(-1, v);
        else {
            act.emplace_back(i, v);
            act.emplace_back(i + q, -v);
            cin >> c[i];
            qid.push_back(i);
        }
    }

    vector<ll> ans(2*q, LLONG_MIN);

    auto dnc = [&](auto&& self, int l, int r) -> sorted_data {
        if (l+1 == r) {
            if (act[l].id == -1) return {{act[l].v}, {}};
            else return {{}, {act[l]}};
        }

        int m = (l + r)/2;
        sorted_data A = self(self, l, m);
        sorted_data B = self(self, m, r);

        if (!A.P.empty() && !B.Q.empty()) {
            auto H = convex_hull_sorted(A.P);
            size_t k = H.size();

            if (k <= 2) {
                for (size_t j = 0; j < B.Q.size(); ++j) for (auto& p : H) {
                    ans[B.Q[j].id] = max(ans[B.Q[j].id], p.dot(B.Q[j].v));
                }
            } else {
                auto f = [&](size_t i, size_t j) { return H[i%k].dot(B.Q[j].v); };

                size_t i = 0;
                for (size_t t = 1; t < k; ++t) {
                    if (f(i, 0) < f(t, 0)) i = t;
                }
                for (size_t j = 0; j < B.Q.size(); ++j) {
                    while (f(i, j) <= f(i+1, j)) ++i;   // need `<=` to escape double minima
                    ans[B.Q[j].id] = max(ans[B.Q[j].id], f(i, j));
                }
            }
        }

        sorted_data R;
        R.P.resize(A.P.size() + B.P.size());
        merge(A.P.begin(), A.P.end(), B.P.begin(), B.P.end(), R.P.begin());
        R.Q.resize(A.Q.size() + B.Q.size());
        merge(A.Q.begin(), A.Q.end(), B.Q.begin(), B.Q.end(), R.Q.begin(),
            [](const action& a, const action& b) { return arg_cmp(a.v, b.v) < 0; });
        return R;
    };
    dnc(dnc, 0, act.size());

    for (int i : qid) {
        cout << (ans[i] < c[i] || ans[i + q] < -c[i] ? "YES\n" : "NO\n");
    }
    return 0;
}
