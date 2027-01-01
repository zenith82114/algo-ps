/*
 * UCPC 2021 Qualifier
 * I. 흔한 타일 색칠 문제
 * BOJ 22359
 *
 * recursion
 * Date: 2027.1.1
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

char a[1024][1024];

void go(int x, int y, int n, int p, int q) {
    if (n == 2) {
        char c = ((x/2 + y/2)%2 ? 'b' : 'a');
        for (int i : {x, x+1}) for (int j : {y, y+1}) {
            if (!a[i][j]) a[i][j] = c;
        }
        return;
    }

    int m = n/2;
    bool UL = p < x+m && q < y+m;
    bool UR = p < x+m && y+m <= q;
    bool DL = x+m <= p && q < y+m;
    bool DR = x+m <= p && y+m <= q;

    if (!UL) a[x+m-1][y+m-1] = 'c';
    if (!UR) a[x+m-1][y+m  ] = 'c';
    if (!DL) a[x+m  ][y+m-1] = 'c';
    if (!DR) a[x+m  ][y+m  ] = 'c';

    go(x,   y,   m, UL ? p : x+m-1, UL ? q : y+m-1);
    go(x,   y+m, m, UR ? p : x+m-1, UR ? q : y+m  );
    go(x+m, y,   m, DL ? p : x+m,   DL ? q : y+m-1);
    go(x+m, y+m, m, DR ? p : x+m,   DR ? q : y+m  );
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int tc, k; cin >> tc >> k;
    int n = 1<<k;
    while (tc--) {
        int p, q; cin >> p >> q;
        memset(a, 0, sizeof a);
        a[--p][--q] = '@';
        go(0, 0, n, p, q);

        for (int x = 0; x < n; ++x) {
            for (int y = 0; y < n; ++y) cout << a[x][y];
            cout << '\n';
        }
    }

    return 0;
}
