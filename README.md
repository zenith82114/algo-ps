
# algo-ps

C++ and Python solutions for algorithmic programming problems

## Environment

- Ubuntu 24.04.5 LTS
- gcc 13.3.0 with `-std=gnu++20`
- Python 3.14.4

## Organization

### `library`

Reusable algorithm routines and helpers in C++. Some are chosen from and tested at [Library Checker](https://judge.yosupo.jp/).


### `scripts`

```sh
# initialize to skeleton code
bash scripts/init.sh file.[cpp/py]

# compile, run with `input` (default: `input.txt`), and emit a bundled `submit.cpp`
bash scripts/run.sh file.cpp [input]

# run with `input` (default: `input.txt`)
bash scripts/run.sh file.py [input]
```

### `sources`

Similar structure to [QOJ Contest Category](https://qoj.ac/category).

Each solution has been verified on at least one of these online judges:
- [QOJ](https://qoj.ac/)
- [JUNGOL](https://jungol.co.kr/)
- [Baekjoon Online Judge (BOJ)](https://www.acmicpc.net/) (~~read-only as of 2026 Apr 28~~ re-opened 2026 Nov 20)
