/*
 * UCPC 2021 Qualifier
 * J. UCPC 만들기
 * QOJ 18494
 *
 * DSU on tree (Sack)
 * Date: 2026.10.29
 */

#include<bits/stdc++.h>
#include"library/geometry.hpp"
using namespace std;
using i64 = int64_t;
const int MAXN = 2e5 + 4;

string str;
vector<int> tree[MAXN];
int par[MAXN], sz[MAXN];
vec2<int> psum[MAXN];

vec2<int> char_to_vec(char c) {
    return c == 'U' ? vec2(1, 2)
        : c == 'C' ? vec2(0, -1)
        : vec2(-1, 0);
}

void prep(int px, int x) {
    par[x] = px;
    sz[x] = 1;
    psum[x] = psum[px] + char_to_vec(str[x]);

    for (int y : tree[x]) if (y != px) {
        prep(x, y); sz[x] += sz[y];
    }
}

map<vec2<int>, int> mp;
i64 ans = 0;

void update_ans(int x, const vec2<int>& t) {
    if (auto f = mp.find(t - psum[x]); f != end(mp)) ans += f->second;
    for (int y : tree[x]) if (y != par[x]) update_ans(y, t);
}

void add_mp(int x, int delta) {
    mp[psum[x]] += delta;
    if (mp[psum[x]] == 0) mp.erase(psum[x]);
    for (int y : tree[x]) if (y != par[x]) add_mp(y, delta);
}

void solve(int x, bool heavy = false) {
    int hy = 0; // sz[0] = 0
    for (int y : tree[x]) if (y != par[x] && sz[hy] < sz[y]) hy = y;

    for (int y : tree[x]) if (y != par[x] && y != hy) solve(y, false);
    if (hy) solve(hy, true);

    vec2<int> t = psum[x] + psum[x] - char_to_vec(str[x]);
    if (auto f = mp.find(t - psum[x]); f != end(mp)) ans += f->second;

    mp[psum[x]] += 1;
    for (int y : tree[x]) if (y != par[x] && y != hy) update_ans(y, t), add_mp(y, +1);
    if (!heavy) add_mp(x, -1);
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    cin >> str; str.insert(begin(str), 0);
    for (int i = 1; i < n; ++i) {
        int x, y; cin >> x >> y;
        tree[x].push_back(y);
        tree[y].push_back(x);
    }

    prep(0, 1);
    solve(1);
    cout << ans;
    return 0;
}
