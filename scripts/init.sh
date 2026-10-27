#!/bin/bash

CODE_CPP="#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using ii = pair<int, int>;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    return 0;
}"
echo "$CODE_CPP" > solve.cpp

CODE_PY="def main() -> None:
    import sys
    rd = lambda: sys.stdin.readline().rstrip()


if __name__ == \"__main__\":
    main()"
echo "$CODE_PY" > solve.py
