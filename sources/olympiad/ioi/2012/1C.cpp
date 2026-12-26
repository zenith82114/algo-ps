/*
 * International Olympiad in Informatics, IOI 2012, Day 1
 * C. Crayfish Scrivener
 * BOJ 5812
 *
 * sparse table
 * Date: 2026.12.26
 */

#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;
constexpr int MAXN = 1e6+4, MAXLOGN = 20;

vector<char> chr;
vector<int> dep, state;
int up[MAXN][MAXLOGN];

void Init() {
    chr.push_back(0);
    dep.push_back(0);
    state.push_back(0);
}

void TypeLetter(char L) {
    int px = state.back();
    int x = chr.size();
    chr.push_back(L);
    dep.push_back(dep[px]+1);
    state.push_back(x);
    up[x][0] = px;
    for (int k = 1; k < MAXLOGN; ++k) {
        up[x][k] = up[up[x][k-1]][k-1];
    }
}

void UndoCommands(int U) {
    state.push_back(state[state.size()-1 - U]);
}

char GetLetter(int P) {
    int x = state.back();
    int d = dep[x] - (P+1);
    for (int k = 0; k < MAXLOGN; ++k) {
        if ((d>>k)&1) x = up[x][k];
    }
    return chr[x];
}

int main() {
    cin.tie(0)->sync_with_stdio(0);

    Init();
    int n; cin >> n;
    while (n--) {
        char op; cin >> op;
        if (op == 'T') {
            char L; cin >> L; TypeLetter(L);
        } else if (op == 'U') {
            int U; cin >> U; UndoCommands(U);
        } else {
            int P; cin >> P; cout << GetLetter(P) << '\n';
        }
    }

    return 0;
}
