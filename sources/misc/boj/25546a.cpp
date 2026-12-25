/*
 * 2022 POSTECH Programming Contest
 * D. 가채점
 * BOJ 25546
 *
 * Aho-Corasick, binary search
 * Date: 2026.12.25
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

struct aho_corasick {
    vector<array<int, 26>> nxt;
    vector<int> chr, par, slink, end, ord;

    aho_corasick() { add_node(-1); }

    void add_pattern(const string& t) {
        int x = 0;
        for (char ch : t) {
            int c = ch - 'A';
            if (nxt[x][c] == -1) {
                int y = nxt[x][c] = add_node(c);
                par[y] = x;
            }
            x = nxt[x][c];
        }
        end.push_back(x);
    }

    void build() {
        queue<int> q;
        for (int y : nxt[0]) if (y != -1) {
            slink[y] = 0;
            q.push(y);
        }
        while (!q.empty()) {
            int x = q.front(); q.pop();
            ord.push_back(x);
            for (int y : nxt[x]) if (y != -1) q.push(y);
            int u = par[x];
            while (u != 0 && slink[x] == -1) {
                u = slink[u];
                slink[x] = nxt[u][chr[x]];
            }
            if (slink[x] == -1) slink[x] = 0;
        }
    }

    vector<int> count_patterns(const string& s) {
        vector<int> cnt(nxt.size());
        int x = 0;
        for (char ch : s) {
            int c = ch - 'A';
            while (x != 0 && nxt[x][c] == -1) x = slink[x];
            if (nxt[x][c] != -1) x = nxt[x][c];
            ++cnt[x];
        }
        for (int u : views::reverse(ord)) cnt[slink[u]] += cnt[u];

        int m = end.size();
        vector<int> pcnt(m);
        for (int i = 0; i < m; ++i) pcnt[i] = cnt[end[i]];
        return pcnt;
    }

private:
    int add_node(int c) {
        nxt.emplace_back(); nxt.back().fill(-1);
        chr.push_back(c);
        par.push_back(-1);
        slink.push_back(-1);
        return nxt.size()-1;
    }
};

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n, m; ll A; cin >> n >> m >> A;
    string s; cin >> s;
    vector<int> B(m);
    vector<string> t(m);
    for (int i = 0; i < m; ++i) {
        int l; cin >> l >> B[i] >> t[i];
    }

    aho_corasick ac;
    for (const auto& ti : t) ac.add_pattern(ti);
    ac.build();

    auto decide = [&](int k) {
        auto C = ac.count_patterns(s.substr(0, k));
        for (int i = 0; i < m; ++i) {
            if ((ll)C[i] * B[i] >= A) return true;
        }
        return false;
    };

    if (!decide(n)) cout << "Fail";
    else {
        int lo = 0, hi = n;
        while (lo+1 < hi) {
            int mid = (lo + hi)/2;
            (decide(mid) ? hi : lo) = mid;
        }
        cout << hi;
    }
    return 0;
}
