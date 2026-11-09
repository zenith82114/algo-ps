/*
 * Polish Olympiad in Informatics, POI 2010/2011, Stage 3 Day 2
 * A. Meteors
 * QOJ 320
 *
 * parallel binary search, segment tree
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N, M; cin >> N >> M;

    vector<int> sbase(N+1, 0), sid(M);
    {
        vector<vector<int>> own(N);
        for (int j = 0; j < M; ++j) {
            int i; cin >> i;
            own[--i].push_back(j);
        }
        for (int i = 0; i < N; ++i) {
            sbase[i+1] = sbase[i] + own[i].size();
            copy(own[i].begin(), own[i].end(), sid.begin() + sbase[i]);
        }
    }

    vector<int> P(N); for (int& p : P) cin >> p;

    int K; cin >> K;
    struct query { int l, r, a; };
    vector<query> Q(K);
    for (auto& [l, r, a] : Q) { cin >> l >> r >> a; --l; }

    vector<int> lo(N, -1), hi(N, K);

    for (int iter = 1; iter <= K; iter <<= 1) {
        vector<int> qbase(K+1, 0), qid(N);
        for (int i = 0; i < N; ++i) if (lo[i] +1 < hi[i]) ++qbase[(lo[i] + hi[i])>>1];
        partial_sum(qbase.begin(), qbase.end(), qbase.begin());
        for (int i = 0; i < N; ++i) if (lo[i] +1 < hi[i]) qid[--qbase[(lo[i] + hi[i])>>1]] = i;

        dual_segment_tree<ll, ll, plus{}, plus{}, integral_constant<ll, 0>{}> segt(M+1, 0);

        for (int k = 0; k < K; ++k) {
            const auto& [l, r, a] = Q[k];
            if (l < r) segt.apply(l, r, a);
            else       segt.apply(l, M, a), segt.apply(0, r, a);

            for (int t = qbase[k]; t < qbase[k+1]; ++t) {
                int i = qid[t];
                ll ans = 0;
                for (int u = sbase[i]; u < sbase[i+1]; ++u) {
                    ans = min(ans + segt.get(sid[u]), (ll)1e9+1);
                }
                (ans < P[i] ? lo : hi)[i] = k;
            }
        }
    }

    for (int k : hi) if (k < K) cout << k+1 << '\n'; else cout << "NIE\n";

    return 0;
}
