/*
 * 한국정보올림피아드, KOI 2010, 중등부 3/고등부 2. 체인점
 * JUNGOL 2302
 * QOJ 23565
 *
 * Dijkstra's, segment tree, sweep line
 * Date: 2026.11.9
 */

#include<bits/stdc++.h>
#include"library/segment_tree.hpp"
using namespace std;
using ii = pair<int, int>;
constexpr int MAXN = 1e5+4;

vector<ii> adj[MAXN];
array<int, MAXN> distA, distB, distC;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int N; cin >> N;
    int A, B, C; cin >> A >> B >> C;
    int M; cin >> M;
    while (M--) {
        int x, y, w; cin >> x >> y >> w;
        adj[x].emplace_back(y, w);
        adj[y].emplace_back(x, w);
    }

    auto dijkstra = [](int s, auto& dist) {
        dist.fill(INT32_MAX); dist[s] = 0;
        priority_queue<ii, vector<ii>, greater<>> pq; pq.emplace(0, s);
        while (!pq.empty()) {
            auto [d, x] = pq.top(); pq.pop();
            if (dist[x] < d) continue;
            for (auto [y, w] : adj[x]) if (dist[y] > dist[x] + w) {
                dist[y] = dist[x] + w;
                pq.emplace(dist[y], y);
            }
        }
    };
    dijkstra(A, distA); dijkstra(B, distB); dijkstra(C, distC);

    vector<int> ord(N); iota(ord.begin(), ord.end(), 1);
    sort(ord.begin(), ord.end(), [](int x, int y) { return distA[x] < distA[y]; });
    {
        vector<int> temp;
        for (int x = 1; x <= N; ++x) temp.push_back(distB[x]);
        sort(temp.begin(), temp.end());
        for (int x = 1; x <= N; ++x) {
            distB[x] = lower_bound(temp.begin(), temp.end(), distB[x]) - temp.begin();
        }
    }

    segment_tree<int, ranges::min, numeric_limits<int>::max> segt(N);
    vector<bool> ans(N+1);

    for (int l = 0, r = 0; l < N; l = r) {
        while (r < N && distA[ord[l]] == distA[ord[r]]) ++r;
        for (int k = l; k < r; ++k) {
            int x = ord[k];
            ans[x] = segt.prod(0, distB[x]) >= distC[x];
        }
        for (int k = l; k < r; ++k) {
            int x = ord[k];
            segt.set(distB[x], min(segt.get(distB[x]), distC[x]));
        }
    }

    int T; cin >> T;
    while (T--) {
        int q; cin >> q; cout << (ans[q]? "YES\n" : "NO\n");
    }
    return 0;
}
