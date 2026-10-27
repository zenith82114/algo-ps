#pragma once
#include<algorithm>
#include<cassert>
#include<utility>
#include<vector>

template <class T>
struct matrix {
    int n, m;
    std::vector<std::vector<T>> a;

    matrix(int n, int m) : n(n), m(m), a(n, std::vector<T>(m, 0)) {}
    matrix(const matrix<T>& A) = default;

    std::vector<T>& operator[](int i) { return a[i]; }
    const std::vector<T>& operator[](int i) const { return a[i]; }

    constexpr matrix<T> operator*(const matrix<T>& in) const {
        assert(m == in.n);
        int l = in.m;
        matrix<T> out(n, l);

        for (int i = 0; i < n; ++i) {
            for (int k = 0; k < m; ++k) {
                for (int j = 0; j < l; ++j) out[i][j] += a[i][k] * in[k][j];
            }
        }
        return out;
    }

    matrix<T> transpose() const {
        matrix<T> aT(m, n);

        for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j) aT[j][i] = a[i][j];
        return aT;
    }
};

// Reduces to reduced row echelon form in-place and returns the pivots' product times the sign of row operations.
// O(n^2 m).
template <class T>
T gauss_jordan(matrix<T>& A) {
    const int n = A.n, m = A.m;
    T coeff = 1;

    for (int x = 0, y = 0; x < n && y < m; ++y) {
        int p = x;
        while (p < n && A[p][y] == 0) ++p;
        if (p == n) continue;
        if (x < p) std::swap(A[x], A[p]), coeff = -coeff;

        for (int i = x+1; i < n; ++i) {
            T f = A[i][y] / A[x][y];
            A[i][y] = 0;
            for (int j = y+1; j < m; ++j) A[i][j] -= f * A[x][j];
        }
        ++x;
    }

    std::vector<int> pivots;
    for (int i = 0, j = 0; i < n; ++i) {
        while (j < m && A[i][j] == 0) ++j;
        if (j == m) break;
        pivots.push_back(j);
    }
    int rank = pivots.size();

    for (int t = rank-1; t >= 0; --t) {
        int p = pivots[t];
        coeff *= A[t][p];
        for (int j = m-1; j >= p; --j) A[t][j] /= A[t][p];

        for (int i = t-1; i >= 0; --i) if (A[i][p] != 0) {
            for (int j = m-1; j >= p; --j) A[i][j] -= A[i][p] * A[t][j];
        }
    }

    return coeff;
}

template <class T>
T mat_det(const matrix<T>& A) {
    assert(A.n == A.m);
    matrix<T> a(A);
    T coeff = gauss_jordan(a);
    for (int i = 0; i < A.n; ++i) if (a[i][i] == 0) return 0;
    return coeff;
}

template <class T>
int mat_rank(const matrix<T>& A) {
    matrix<T> a(A);
    if (a.n > a.m) a = a.transpose();
    gauss_jordan(a);

    int rank = 0;
    for (int i = 0, j = 0; i < a.n; ++i) {
        while (j < a.m && a[i][j] == 0) ++j;
        if (j == a.m) break;
        ++rank;
    }
    return rank;
}

// Solves the linear system `Ax = b, A:(n,m), B:(n,)`.
// `first` is any solution (empty if none);
// `second` is a basis of the solution space as `matrix<T>(m,r)`, where `r = m - rank(A)` (empty if no or unique solution).
template <class T>
std::pair<std::vector<T>, matrix<T>> solve_linear_system(const matrix<T>& A, const std::vector<T>& b) {
    assert(A.n == (int)b.size());
    const int n = A.n, m = A.m;

    matrix<T> M(A);
    ++M.m;
    for (int i = 0; i < n; ++i) M[i].push_back(b[i]);
    gauss_jordan(M);

    std::vector<int> pivots;
    for (int i = 0, j = 0; i < n; ++i) {
        while (j <= m && M[i][j] == 0) ++j;
        if (j > m) break;
        if (j == m) return {{}, matrix<T>(0, 0)};
        pivots.push_back(j);
    }
    int rank = pivots.size();

    std::vector<T> x(m, 0);
    for (int i = 0; i < rank; ++i) x[pivots[i]] = M[i][m];

    if (rank == m) return {x, matrix<T>(0, 0)};

    std::vector<bool> is_pivot(m, false);
    for (int p : pivots) is_pivot[p] = true;

    matrix<T> basis(m, m - rank);
    for (int f = 0, k = 0; f < m; ++f) {
        if (is_pivot[f]) continue;
        basis[f][k] = 1;
        for (int i = 0; i < rank; ++i) basis[pivots[i]][k] = -M[i][f];
        ++k;
    }
    return {x, basis};
}

// Returns the inverse of A, or `matrix<T>(0, 0)` if singular.
template <class T>
matrix<T> mat_inv(const matrix<T>& A) {
    assert(A.n == A.m);
    int n = A.n;

    matrix<T> M(n, 2*n);
    for (int i = 0; i < n; ++i) {
        std::copy(A[i].begin(), A[i].end(), M[i].begin());
        M[i][n + i] = 1;
    }
    gauss_jordan(M);

    matrix<T> A_inv(n, n);
    for (int i = 0; i < n; ++i) {
        if (M[i][i] == 0) return matrix<T>(0, 0);
        std::copy(M[i].begin() + n, M[i].end(), A_inv[i].begin());
    }
    return A_inv;
}
