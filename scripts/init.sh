#!/bin/bash

CODE_CPP="#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    return 0;
}"

CODE_PY="def main() -> None:
    import sys
    rd = lambda: sys.stdin.readline().rstrip()


if __name__ == \"__main__\":
    main()"

SOURCE="$1"

if [[ "$SOURCE" == *.cpp ]]; then
    echo "$CODE_CPP" > "$SOURCE"
elif [[ "$SOURCE" == *.py ]]; then
    echo "$CODE_PY" > "$SOURCE"
fi
