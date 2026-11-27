/*
 * 다항식과 쿼리
 * BOJ 14882
 *
 * DnC
 * Date: 2023.2.1
 */

#include<bits/stdc++.h>
#include"library/modint.hpp"
using namespace std;

constexpr int MOD = 786433;
using mint = modint<MOD>;

vector<mint> dnc(const vector<mint>& A, mint g, int r) {
    if (A.size() == 1) {
        return vector<mint>(r+1, A[0]);
    }
    if (r == 1) {
        mint b(0);
        for (mint a : A) b += a;
        return { 0, b };
    }

    vector<mint> Ae, Ao;
    for (size_t i = 0; i < A.size(); i += 2) Ae.push_back(A[i]);
    vector<mint> Be = dnc(Ae, g*g, r/2);
    for (size_t i = 1; i < A.size(); i += 2) Ao.push_back(A[i]);
    vector<mint> Bo = dnc(Ao, g*g, r/2);

    vector<mint> B(r+1);
    mint h(1);
    for (int i = 1; i <= r/2; ++i) {
        h *= g;
        B[i] = Be[i] + h * Bo[i];
    }
    for (int i = 1; i <= r/2; ++i) {
        h *= g;
        B[i + (r/2)] = Be[i] + h * Bo[i];
    }
    return B;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vector<mint> A(n+1);
    for (mint& a : A) cin >> a;

    const mint w(11);
    vector<mint> B = dnc(A, w, MOD-1);

    vector<int> dlog(MOD);
    mint x(1);
    for (int i = 1; i < MOD; ++i) {
        x *= w;
        dlog[x.val] = i;
    }

    int K; cin >> K;
    while (K--) {
        int x; cin >> x;
        cout << (x ? B[dlog[x]] : A[0]) << '\n';
    }

    return 0;
}
