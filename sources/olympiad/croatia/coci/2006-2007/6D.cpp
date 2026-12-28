/*
 * Croatian Open Competition in Informatics, COCI 2006/2007, Contest #6
 * D. KAMEN
 * BOJ 3025
 *
 * stack
 * Date: 2026.12.28
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

char a[30000][30];
stack<int> s[30];

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int R, C; cin >> R >> C;
    for (int r = 0; r < R; ++r)
    for (int c = 0; c < C; ++c) cin >> a[r][c];

    int n; cin >> n;
    while (n--) {
        int c; cin >> c; --c;
        auto& sc = s[c];
        while (!sc.empty() && a[sc.size()-1][sc.top()] != '.') sc.pop();
        if (sc.empty()) sc.push(c);
        while (true) {
            int r = sc.size()-1;
            int x = sc.top();
            if (r+1 == R || a[r+1][x] == 'X') break;
            if (a[r+1][x] == '.') sc.push(x);
            else {
                if (x > 0 && a[r][x-1] == '.' && a[r+1][x-1] == '.') sc.push(x-1);
                else
                if (x+1 < C && a[r][x+1] == '.' && a[r+1][x+1] == '.') sc.push(x+1);
                else break;
            }
        }
        int r = sc.size()-1;
        int x = sc.top();
        a[r][x] = 'O';
        sc.pop();
    }

    for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) cout << a[r][c];
        cout << '\n';
    }
    return 0;
}
