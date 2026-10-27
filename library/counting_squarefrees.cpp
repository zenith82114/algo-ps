#include<bits/stdc++.h>
#include"library/number_theory.hpp"
using namespace std;
using ll = long long;
using ii = pair<int, int>;

// Returns the number of square-free integers not greater than n.
// Pawlewicz's \tilde{O}(N^{2/5}).
ll count_squarefree(ll n) {
    if (n <= 0) return 0;

    const ll I = max(1LL, ll(floor(pow(n, 0.2))));
    const ll xI = isqrt(n / I);
    auto mu = mobius_function(xI);
    auto M(mu);
    partial_sum(M.begin(), M.end(), M.begin());

    ll ans = 0;
    for (ll d = 1; d <= xI; ++d) ans += mu[d] * (n / (d*d));

    vector<ll> Mx(I);

    for (int i = I - 1; i >= 1; --i) {
        ll xi = isqrt(n / i);
        Mx[i] = 1;

        for (auto [val, len] : enumerate_quotients(xi)) {
            if (val == xi) continue;
            ll d = xi / val;
            Mx[i] -= len * (val <= xI ? M[val] : Mx[i * d*d]);
        }
        ans += Mx[i];
    }
    ans -= (I - 1) * M[xI];

    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll n; cin >> n;
    cout << count_squarefree(n);
    return 0;
}
