/*
 * MIT Programming Contest Team Contest 1 2008
 * 편집 거리 (Hard)
 * BOJ 17161
 *
 * Hirschberg's
 * Date: 2026.2.27
 */

#include<bits/stdc++.h>
using namespace std;
constexpr int MAXN = 17004;

int fw[2][MAXN], bw[2][MAXN];

void dnc(const string_view s, const string_view t) {
    if (s.empty()) {
        for (char c : t) cout << "a " << c << '\n';
        return;
    }
    if (t.empty()) {
        for (char c : s) cout << "d " << c << '\n';
        return;
    }
    if (s.size() == 1u) {
        size_t f = t.find(s[0]);
        if (f != string_view::npos) {
            for (char c : t.substr(0, f)) cout << "a " << c << '\n';
            cout << "c " << s[0] << '\n';
            for (char c : t.substr(f + 1)) cout << "a " << c << '\n';
        } else {
            cout << "m " << t[0] << '\n';
            for (char c : t.substr(1)) cout << "a " << c << '\n';
        }
        return;
    }

    int n = s.size(), m = t.size();

    for (int j = 0; j <= m; ++j) fw[1][j] = j;
    for (int i = 0; i < n/2; ++i) {
        int now = i&1, pre = ~i&1;
        fw[now][0] = fw[pre][0] + 1;
        for (int j = 1; j <= m; ++j) {
            fw[now][j] = min({
                fw[pre][j] + 1, fw[now][j - 1] + 1, fw[pre][j - 1] + (s[i] != t[j - 1])});
        }
    }

    for (int j = 0; j <= m; ++j) bw[n&1][j] = m - j;
    for (int i = n - 1; i >= n/2; --i) {
        int now = i&1, pre = ~i&1;
        bw[now][m] = bw[pre][m] + 1;
        for (int j = m - 1; j >= 0; --j) {
            bw[now][j] = min({
                bw[pre][j] + 1, bw[now][j + 1] + 1, bw[pre][j + 1] + (s[i] != t[j])});
        }
    }

    const auto& fw_last = fw[~(n/2)&1];
    const auto& bw_last = bw[(n/2)&1];

    int best = fw_last[0] + bw_last[0], best_j = 0;
    for (int j = 1; j <= m; ++j) {
        if (best > fw_last[j] + bw_last[j]) {
            best = fw_last[j] + bw_last[j], best_j = j;
        }
    }
    dnc(s.substr(0, n/2), t.substr(0, best_j));
    dnc(s.substr(n/2),    t.substr(best_j));
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    string s, t; cin >> s >> t;
    dnc(s, t);
    return 0;
}
