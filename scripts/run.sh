#!/bin/bash

PROGRAM="$1"
INPUT="input.txt"
if [[ $# -eq 2 ]]; then
    INPUT="$2"
fi

if [[ "$PROGRAM" == *.cpp ]]; then
    g++ -std=c++20 -Werror -Wall -O2 -I "$(dirname "$0")/.." "$PROGRAM" -o submit
    time ./submit < "$INPUT"
    rm submit
    python3 scripts/bundle.py "$PROGRAM"
elif [[ "$PROGRAM" == *.py ]]; then
    time python3 "$PROGRAM" < "$INPUT"
fi
