/*
 * JOI 2016/2017 Spring Camp Day 2
 * C. Railway Trip
 * QOJ 365
 *
 * tree DP, LCA
 * Date: 2026.9.16
 */

#include<bits/stdc++.h>
using namespace std;
using i64 = int64_t;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4, MAXLGK = 17;

struct mat { int _00, _01, _10, _11; };

static mat minplus_mm(const mat& A, const mat& B) {
    return {
        min(A._00 + B._00, A._01 + B._10),
        min(A._00 + B._01, A._01 + B._11),
        min(A._10 + B._00, A._11 + B._10),
        min(A._10 + B._01, A._11 + B._11)
    };
}

void minplus_mv(const mat& A, array<int, 2>& b) {
    int nb0 = min(A._00 + b[0], A._01 + b[1]);
    int nb1 = min(A._10 + b[0], A._11 + b[1]);
    b[0] = nb0, b[1] = nb1;
}

array<int, 2*MAXN> L, par, dep, root, chpos, chcnt, leaf;
int up[MAXLGK][2*MAXN];
mat T[MAXLGK][2*MAXN];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, k, q; cin >> n >> k >> q;
    for (int i = 1; i <= n; ++i) cin >> L[i];

    vector<ii> edg;
    vector<int> st;

    for (int i = 1; i <= n; ++i) {
        while (!st.empty() && L[st.back()] < L[i]) st.pop_back();
        if (!st.empty()) edg.emplace_back(st.back(), i);
        st.push_back(i);
    }
    st.clear();
    for (int i = n; i >= 1; --i) {
        while (!st.empty() && L[st.back()] < L[i]) st.pop_back();
        if (!st.empty()) edg.emplace_back(i, st.back());
        st.push_back(i);
    }

    sort(begin(edg), end(edg), [](const ii& e1, const ii& e2) {
        if (e1.first != e2.first) return e1.first < e2.first;
        return e1.second > e2.second;
    });
    edg.erase(unique(begin(edg), end(edg)), end(edg));
    int m = edg.size();

    par.fill(-1);
    dep.fill(0);
    root.fill(-1);
    chpos.fill(-1);
    chcnt.fill(0);
    int roots = 0;

    st.clear();
    for (int x = 0; x < m; ++x) {
        while (!st.empty() && edg[st.back()].second < edg[x].second) st.pop_back();

        if (st.empty()) root[x] = roots++;
        else {
            int p = st.back();
            par[x] = p;
            chpos[x] = chcnt[p]++;
            dep[x] = dep[p] +1;
            root[x] = root[p];
        }

        if (edg[x].first +1 == edg[x].second) leaf[edg[x].first] = x;
        st.push_back(x);
    }

    int lgk = 1; while ((1<<lgk) <= k) ++lgk;

    for (int x = 0; x < m; ++x) if (par[x] != -1) {
        int j = chpos[x];
        int d = chcnt[par[x]];

        up[0][x] = par[x];
        T[0][x] = mat{
            j,   d-j,
            j+1, d-j-1
        };
    }
    for (int s = 1; s < lgk; ++s) {
        fill(begin(up[s]), end(up[s]), -1);

        for (int x = 0; x < m; ++x) {
            int y = up[s-1][x];
            if (y == -1 || up[s-1][y] == -1) continue;

            up[s][x] = up[s-1][y];
            T[s][x] = minplus_mm(T[s-1][y], T[s-1][x]);
        }
    }

    auto lca = [&](int x, int y) {
        if (dep[x] < dep[y]) swap(x, y);
        int h = dep[x] - dep[y];
        for (int s = 0; s < lgk; ++s) if ((h>>s)&1) x = up[s][x];
        if (x == y) return x;

        for (int s = lgk-1; s >= 0; --s) {
            if (up[s][x] != -1 && up[s][x] != up[s][y]) {
                x = up[s][x]; y = up[s][y];
            }
        }
        return par[x];
    };

    auto lift = [&](int x, int t, array<int, 2>& d) {
        for (int s = 0; s < lgk; ++s) if ((t>>s)&1) {
            minplus_mv(T[s][x], d);
            x = up[s][x];
        }
        return x;
    };

    while (q--) {
        int a, b; cin >> a >> b;
        if (a == b) { cout << "0\n"; continue; }
        if (a > b) swap(a, b);
        int x = leaf[a], y = leaf[b-1];
        if (x == y) { cout << "0\n"; continue; }

        array<int, 2> dx {0, 1}, dy {1, 0};
        i64 ans = INT64_MAX;

        if (root[x] == root[y]) {
            int z = lca(x, y);
            x = lift(x, dep[x] - dep[z] - 1, dx);
            y = lift(y, dep[y] - dep[z] - 1, dy);

            for (int e : {0,1}) for (int f : {0,1}) {
                int h = abs(chpos[x] + e - chpos[y] - f);
                ans = min(ans, (i64)dx[e] + dy[f] + min(h, chcnt[z]+1 - h));
            }
        }
        else {
            x = lift(x, dep[x], dx);
            y = lift(y, dep[y], dy);

            for (int e : {0,1}) for (int f : {0,1}) {
                int h = abs(root[x] + e - root[y] - f);
                ans = min(ans, (i64)dx[e] + dy[f] + h);
            }
        }

        cout << (ans-1) << '\n';
    }

    return 0;
}
