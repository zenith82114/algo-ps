#pragma once
#include<algorithm>
#include<limits>
#include<vector>

// Kuhn-Munkres O(n^2 m) with slack array.
// Given n*m matrix a, returns p (size n) that
// minimizes \sum a[i][p(i)] over injective partial assignments of size min(n, m).
// If n <= m, every row is matched; otherwise p[i] = -1 for unmatched rows.
std::vector<int> hungarian(const std::vector<std::vector<long long>>& a) {
    int n = a.size();
    if (!n) return {};
    int m = a[0].size();
    if (n > m) {
        std::vector<std::vector<long long>> t(m, std::vector<long long>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) t[j][i] = a[i][j];
        std::vector<int> q = hungarian(t), p(n, -1);
        for (int j = 0; j < m; ++j) p[q[j]] = j;
        return p;
    }

    // n <= m: match every row
    // column potentials stay <= 0 (= 0 if unmatched)
    std::vector<long long> fx(n), fy(m, 0), slk(m);
    std::vector<int> mx(n, -1), my(m, -1), py(m), slkx(m);
    std::vector<char> inS(n), inT(m);

    for (int i = 0; i < n; ++i) fx[i] = *std::min_element(begin(a[i]), end(a[i]));

    for (int cnt = 0; cnt < n;) {
        std::fill(begin(py), end(py), -1);
        std::fill(begin(inS), end(inS), 0);
        std::fill(begin(inT), end(inT), 0);

        int x = -1;
        for (int i = 0; i < n; ++i) {
            if (mx[i] == -1) { x = i; break; }
        }
        inS[x] = 1;
        for (int j = 0; j < m; ++j) {
            slk[j] = a[x][j] - fx[x] - fy[j];
            slkx[j] = x;
        }

        while (true) {
            int y = -1;
            for (int j = 0; j < m; ++j) {
                if (!slk[j] && !inT[j]) { y = j; break; }
            }
            if (y < 0) {
                long long delta = std::numeric_limits<long long>::max();
                for (int j = 0; j < m; ++j) if (!inT[j]) {
                    delta = std::min(delta, slk[j]);
                }
                for (int i = 0; i < n; ++i) if (inS[i]) fx[i] += delta;
                for (int j = 0; j < m; ++j) if (inT[j]) fy[j] -= delta;
                for (int j = 0; j < m; ++j) if (!inT[j]) {
                    slk[j] -= delta;
                    if (!slk[j]) y = j;
                }
            }
            py[y] = slkx[y];

            if (my[y] == -1) {
                while (y != -1) {
                    x = py[y];
                    my[y] = x;
                    int yy = mx[x];
                    mx[x] = y;
                    y = yy;
                }
                ++cnt;
                break;
            } else {
                int z = my[y];
                inS[z] = 1, inT[y] = 1;
                for (int yy = 0; yy < m; ++yy) {
                    long long s = a[z][yy] - fx[z] - fy[yy];
                    if (slk[yy] > s) { slk[yy] = s; slkx[yy] = z; }
                }
            }
        }
    }

    return mx;
}
