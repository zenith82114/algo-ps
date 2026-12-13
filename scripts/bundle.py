"""Inline local #include "..." headers into a single submittable source file.

Usage: python3 scripts/bundle.py solve.cpp [-o submit.cpp] [--keep-comments]
                                            [--keep-unused | --by-name]

Quoted includes are resolved relative to the including file, then the repo root.
Those found in neither place (e.g. a judge's grader header) are kept as they are;
the g++ checks below see an empty file in their place.
Each header is inlined at most once; `#pragma once` lines are dropped.
System includes (<...>) are kept once each; standard headers are dropped
after <bits/stdc++.h>, which already covers them.
Top-level declarations from headers (functions, structs, variables, ...) whose
names are never referenced from the source, directly or through other kept
declarations, are dropped unless --keep-unused is given. Header functions that
are referenced by name but never called (e.g. other overloads of a used function)
are then found by compiling with g++ and dropped too, unless --by-name is given.
If that compile fails, only the by-name removal is applied.
Repeated global `using`/`typedef` declarations are kept only once.
Comments are stripped with the C++ preprocessor (g++) unless --keep-comments is given.
"""
import argparse
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"')
SYSTEM_INCLUDE = re.compile(r'^\s*#\s*include\s*<([^>]+)>')
PRAGMA_ONCE = re.compile(r'^\s*#\s*pragma\s+once\b')
BITS_STDCXX = 'bits/stdc++.h'


def resolve(name: str, base: Path):
    for cand in (base / name, ROOT / name):
        if cand.is_file():
            return cand.resolve()
    return None


def is_standard(header: str) -> bool:
    # Standard C++ headers (<vector>, <cmath>, ...) have no directory and no extension.
    # Others, e.g. <ext/pb_ds/assoc_container.hpp>, are not covered by <bits/stdc++.h>.
    return '/' not in header and '.' not in header


def expand(path: Path, is_main: bool, seen: set, seen_system: set, out: list,
           missing: set) -> None:
    # Appends (is_main, line) pairs, so lines from headers can be pruned later.
    # Quoted includes that cannot be found are kept once each and added to `missing`.
    for line in path.read_text().splitlines():
        if PRAGMA_ONCE.match(line):
            continue
        m = SYSTEM_INCLUDE.match(line)
        if m:
            header = m.group(1).strip()
            if header in seen_system or (BITS_STDCXX in seen_system and is_standard(header)):
                continue
            seen_system.add(header)
            out.append((is_main, line))
            continue
        m = INCLUDE.match(line)
        if not m:
            out.append((is_main, line))
            continue
        name = m.group(1)
        header = resolve(name, path.parent)
        if header is None:
            if name not in missing:
                missing.add(name)
                print(f'bundle: "{name}" not found locally; keeping its #include',
                      file=sys.stderr)
                out.append((is_main, line))
            continue
        if header not in seen:
            seen.add(header)
            expand(header, False, seen, seen_system, out, missing)


# ---- Pruning unused header declarations ----

TOKEN = re.compile(r'''
    (?P<ws>\s+)
  | (?P<comment>//[^\n]*|/\*.*?\*/)
  | (?P<string>(?:u8|[uUL])?R"(?P<delim>[^()\\\s]{0,16})\(.*?\)(?P=delim)"
             |(?:u8|[uUL])?"(?:\\.|[^"\\\n])*"
             |(?:u8|[uUL])?'(?:\\.|[^'\\\n])*')
  | (?P<number>\.?\d(?:[eEpP][+-]|['\w.])*)
  | (?P<ident>[A-Za-z_]\w*)
  | (?P<punct>::|.)
''', re.S | re.X)
IDENT = re.compile(r'[A-Za-z_]\w*')
DIRECTIVE = re.compile(r'#(?:[^\n\\]|\\.)*', re.S)  # to end of line, with continuations
SPECIFIERS = {'inline', 'static', 'constexpr', 'consteval', 'constinit', 'extern',
              'const', 'volatile', 'thread_local', 'mutable', '__extension__'}
NOT_NAMES = {'decltype', 'alignas', 'sizeof', '__attribute__', 'operator', 'return'}


def tokenize(text: str) -> list:
    # Returns (kind, text, start, end) tokens, skipping whitespace and comments.
    # A preprocessor directive becomes a single 'directive' token.
    toks, pos = [], 0
    while pos < len(text):
        if text[pos] == '#' and text[text.rfind('\n', 0, pos) + 1:pos].strip() == '':
            m = DIRECTIVE.match(text, pos)
            toks.append(('directive', m.group(), pos, m.end()))
            pos = m.end()
            continue
        m = TOKEN.match(text, pos)
        if m.lastgroup not in ('ws', 'comment'):
            toks.append((m.lastgroup, m.group(), pos, m.end()))
        pos = m.end()
    return toks


def identifiers(toks) -> set:
    ids = set()
    for kind, s, _, _ in toks:
        if kind == 'ident':
            ids.add(s)
        elif kind == 'directive':
            ids.update(IDENT.findall(s))
    return ids


class Node:
    """A top-level declaration (leaf) or a namespace block (with children)."""

    def __init__(self, lo: int, hi: int):
        self.lo, self.hi = lo, hi       # token range [lo, hi)
        self.start = self.end = 0       # character span, including leading comments
        self.names = None               # declared names; None means always keep
        self.children = None            # for namespaces
        self.body = None                # for namespaces: (open brace, close brace) token indices
        self.fn_tok = None              # for function definitions: token after the template header
        self.is_inline = False
        self.kept = False


def skip_template_header(ts: list):
    # Strips leading `template <...>` clauses. Returns None for `template <>` (specializations).
    while len(ts) >= 2 and ts[0] == 'template' and ts[1] == '<':
        if len(ts) >= 3 and ts[2] == '>':
            return None
        depth = paren = 0
        for j in range(1, len(ts)):
            if ts[j] in '([':
                paren += 1
            elif ts[j] in ')]':
                paren -= 1
            elif paren == 0 and ts[j] == '<':
                depth += 1
            elif paren == 0 and ts[j] == '>':
                depth -= 1
                if depth == 0:
                    ts = ts[j+1:]
                    break
        else:
            return None
    return ts


def head_of(ts: list) -> list:
    # Tokens before the first top-level `{` or `;`.
    depth = 0
    for j, t in enumerate(ts):
        if t in '([':
            depth += 1
        elif t in ')]':
            depth -= 1
        elif depth == 0 and t in ('{', ';'):
            return ts[:j]
    return ts


def name_before(ts: list, j: int):
    # The name declared by the identifier just before index j, or the outermost
    # qualifier for out-of-line definitions like `Foo::bar` or `Foo::~Foo`.
    j -= 1
    if j < 0 or not IDENT.fullmatch(ts[j]) or ts[j] in NOT_NAMES:
        return None
    if j >= 1 and ts[j-1] == '~':
        j -= 1
    while j >= 2 and ts[j-1] == '::':
        j -= 2
        if ts[j] == '>':  # Foo<T>::bar
            depth = 0
            while j >= 0:
                depth += (ts[j] == '>') - (ts[j] == '<')
                if depth == 0:
                    break
                j -= 1
            j -= 1
        if j < 0 or not IDENT.fullmatch(ts[j]):
            return None
    return ts[j]


def split_top_level(ts: list, sep: str) -> list:
    parts, cur, depth = [], [], 0
    for t in ts:
        if t in '([{':
            depth += 1
        elif t in ')]}':
            depth -= 1
        if depth == 0 and t == sep:
            parts.append(cur)
            cur = []
        else:
            cur.append(t)
    parts.append(cur)
    return parts


def declared_names(ts: list):
    # Names declared by a top-level declaration, or None if it must always be kept.
    # Class template specializations (`template <> struct Foo<int>`, `struct Foo<T*>`)
    # declare the name of their primary template, so they are kept along with it.
    explicit = False
    while ts[:3] == ['template', '<', '>']:
        ts = ts[3:]
        explicit = True
    ts = skip_template_header(ts)
    if not ts:
        return None
    head = head_of(ts)
    if 'operator' in head:  # used through operator syntax, not by name
        return None
    while head and head[0] in SPECIFIERS:
        head = head[1:]
    if not head:
        return None
    first = head[0]
    if explicit and first not in ('struct', 'class', 'union'):
        return None  # explicit function or variable specializations
    if first == 'typedef':
        name = name_before(ts, len(ts) - 1) if ts[-1] == ';' else None
        return {name} if name else None
    if first in ('struct', 'class', 'union', 'enum'):
        rest = head[1:]
        names = set()
        if first == 'enum':
            if rest and rest[0] in ('class', 'struct'):
                rest = rest[1:]
            else:
                # Enumerators of an unscoped enum are names in the enclosing scope.
                body = ts[ts.index('{') + 1:] if '{' in ts else []
                if '}' in body:
                    body = body[:body.index('}')]
                for part in split_top_level(body, ','):
                    if part and IDENT.fullmatch(part[0]):
                        names.add(part[0])
                if not rest or rest[0] == ':':  # anonymous
                    return names or None
        if rest and IDENT.fullmatch(rest[0]) and (len(rest) == 1 or rest[1] in (':', 'final')):
            return names | {rest[0]}
        if first != 'enum' and len(rest) >= 2 and IDENT.fullmatch(rest[0]) and rest[1] == '<':
            return {rest[0]}  # specialization
        return None  # anonymous, qualified (e.g. std::hash<...>) or unusual
    if first == 'using':
        if len(head) >= 3 and IDENT.fullmatch(head[1]) and head[2] == '=':
            return {head[1]}
        return None
    if not IDENT.fullmatch(first) and first != '::':
        return None

    # Function: the name before the first top-level `(`, if no `=` comes first.
    depth = 0
    for j, t in enumerate(head):
        if depth == 0 and t == '=':
            break
        if depth == 0 and t == '(':
            name = name_before(head, j)
            return {name} if name else None
        if t in '([{':
            depth += 1
        elif t in ')]}':
            depth -= 1

    # Variables: one name per comma-separated declarator.
    names = set()
    for part in split_top_level(ts[:-1] if ts[-1] == ';' else ts, ','):
        cut = next((j for j, t in enumerate(part) if t in ('=', '[', '{', '(')), len(part))
        name = name_before(part, cut)
        if name is None:
            return None
        names.add(name)
    return names or None


def function_start(ts: list):
    # For a function definition, the index of the token after its template header.
    # None for anything else, and for constexpr functions, whose compile-time uses leave no code.
    if not ts or ts[-1] != '}':
        return None
    rest = skip_template_header(ts)
    if not rest:
        return None
    head = head_of(rest)
    if not head or head[0] in ('struct', 'class', 'union', 'enum', 'typedef', 'using',
                               'namespace', 'extern'):
        return None
    if 'constexpr' in head or 'consteval' in head:
        return None
    depth = 0
    for t in head:
        if depth == 0 and t == '=':
            return None
        if depth == 0 and t == '(':
            return len(ts) - len(rest)
        if t in '([{':
            depth += 1
        elif t in ')]}':
            depth -= 1
    return None


def needs_semicolon(head: list) -> bool:
    # Whether a declaration continues past its closing brace up to a `;`.
    while head[:3] == ['template', '<', '>']:
        head = head[3:]
    ts = skip_template_header(head) or head
    while ts and ts[0] in SPECIFIERS | {'typedef'}:
        ts = ts[1:]
    if ts and ts[0] in ('struct', 'class', 'union', 'enum'):
        return True
    depth = 0
    for t in ts:
        if t in '([':
            depth += 1
        elif t in ')]':
            depth -= 1
        elif depth == 0 and t == '=':
            return True
    return False


def parse(text: str, toks: list, lo: int, hi: int) -> list:
    # Splits tokens [lo, hi) into top-level declarations.
    nodes = []
    i = lo
    while i < hi:
        node = Node(i, hi)
        if toks[i][0] == 'directive':
            node.hi = i + 1
            nodes.append(node)
            i += 1
            continue

        depth, brace = 0, None
        j = i
        while j < hi:
            kind, t = toks[j][0], toks[j][1]
            j += 1
            if kind != 'punct':
                continue
            if t in '([{':
                if t == '{' and depth == 0 and brace is None:
                    brace = j - 1
                depth += 1
            elif t in ')]}':
                depth -= 1
                if t == '}' and depth == 0 and brace is not None:
                    head = [x[1] for x in toks[i:brace]]
                    if not needs_semicolon(head):
                        break
            elif t == ';' and depth == 0:
                break
        node.hi = j

        ts = [x[1] for x in toks[i:j]]
        head = head_of(ts)
        if head[:1] == ['inline']:
            head = head[1:]
        if head[:1] == ['namespace'] and brace is not None and toks[j-1][1] == '}':
            if 'std' not in head:  # specializations in std are used implicitly
                node.body = (brace, j - 1)
                node.children = parse(text, toks, brace + 1, j - 1)
        else:
            node.names = declared_names(ts)
            k = function_start(ts)
            if node.names and k is not None:
                node.fn_tok = i + k
                node.is_inline = 'inline' in head_of(ts)
        nodes.append(node)
        i = j

    # Character spans: each node takes the comments before it and the rest of its last line.
    prev = toks[lo - 1][3] if lo > 0 else 0
    for node in nodes:
        node.start = prev
        end = toks[node.hi - 1][3]
        nl = text.find('\n', end)
        nxt = toks[node.hi][2] if node.hi < len(toks) else len(text)
        node.end = nl + 1 if nl != -1 and nl < nxt else end
        prev = node.end
    return nodes


def leaves(nodes: list):
    for node in nodes:
        if node.children is None:
            yield node
        else:
            yield from leaves(node.children)


def render(text: str, nodes: list, toks: list, start: int, end: int, probe: dict) -> str:
    # Renders the kept nodes; text in [start, end) outside every node is kept as is.
    # Functions in `probe` are made inline and put under `#line 1 "<label>"`, so the
    # debug line table of the compiled probe shows whether g++ emitted code for them.
    out, pos = [], start
    for node in nodes:
        out.append(text[pos:node.start])
        pos = node.end
        if node.children is None:
            if not node.kept:
                continue
            if node in probe:
                at = toks[node.fn_tok][2]
                out.append(f'\n#line 1 "{probe[node]}"\n')
                out.append(text[node.start:at])
                out.append('' if node.is_inline else 'inline ')
                out.append(text[at:node.end])
                out.append('\n#line 1 "bundle_rest"\n')
            else:
                out.append(text[node.start:node.end])
        elif any(n.kept for n in leaves(node.children)):
            open_end = toks[node.body[0]][3]
            close_start = toks[node.body[1]][2]
            out.append(text[node.start:open_end])
            out.append(render(text, node.children, toks, open_end, close_start, probe))
            out.append(text[close_start:node.end])
    out.append(text[pos:end])
    return ''.join(out)


def compile_cpp(text: str, flags: list, tmp: Path, missing: set):
    # Compiles text with g++. Returns whether it succeeded, or None if g++ is missing.
    # Headers in `missing` are replaced by empty files next to the source.
    src = tmp / 'bundle_probe.cpp'
    src.write_text(text)
    for name in missing:
        stub = tmp / name
        if tmp.resolve() in stub.resolve().parents:
            stub.parent.mkdir(parents=True, exist_ok=True)
            stub.touch()
    try:
        result = subprocess.run(['g++', '-std=gnu++20', '-w', *flags, str(src)],
                                capture_output=True, text=True)
    except FileNotFoundError:
        return None
    return result.returncode == 0


def emitted_files(text: str, tmp: Path, missing: set):
    # File names in the debug line table of the compiled text, i.e. those that got code.
    # None if it does not compile or the tools are missing.
    obj = tmp / 'bundle_probe.o'
    if not compile_cpp(text, ['-O0', '-g', '-c', '-o', str(obj)], tmp, missing):
        return None
    try:
        result = subprocess.run(['objdump', '--dwarf=decodedline', str(obj)],
                                capture_output=True, text=True, check=True)
    except (FileNotFoundError, subprocess.CalledProcessError):
        return None
    return {line.split()[0] for line in result.stdout.splitlines() if line.strip()}


def prune(lines: list, use_compiler: bool, missing: set) -> str:
    # Groups lines into consecutive runs from the main file or from headers,
    # drops unreferenced header declarations, and joins the result.
    segments = []
    for is_main, line in lines:
        if segments and segments[-1][0] == is_main:
            segments[-1][1].append(line)
        else:
            segments.append((is_main, [line]))

    parsed, decls, roots = [], [], set()
    for is_main, seg in segments:
        text = '\n'.join(seg) + '\n'
        toks = tokenize(text)
        if is_main:
            roots |= identifiers(toks)
            parsed.append((text, None, None))
            continue
        nodes = parse(text, toks, 0, len(toks))
        parsed.append((text, toks, nodes))
        for node in leaves(nodes):
            ids = identifiers(toks[node.lo:node.hi])
            if node.names is None:
                node.kept = True
                roots |= ids
            else:
                decls.append((node, ids))

    def select(excluded: set) -> None:
        # Keep declarations reachable by name from the source, until nothing changes.
        used = set(roots)
        for node, _ in decls:
            node.kept = False
        changed = True
        while changed:
            changed = False
            for node, ids in decls:
                if not node.kept and node not in excluded and node.names & used:
                    node.kept = True
                    used |= ids
                    changed = True

    def emit(probe: dict = {}) -> str:
        return ''.join(text if nodes is None else render(text, nodes, toks, 0, len(text), probe)
                       for text, toks, nodes in parsed)

    select(set())
    if not use_compiler:
        return emit()

    # Names cannot tell overloads apart (or a member from a free function of the same
    # name), so ask g++: at -O0 it emits code only for the inline functions and template
    # instantiations that are actually used. Drop the kept functions that got none.
    candidates = [node for node, _ in decls if node.kept and node.fn_tok is not None]
    if not candidates:
        return emit()
    labels = {node: f'bundle_fn_{k}' for k, node in enumerate(candidates)}
    by_name = emit()
    with tempfile.TemporaryDirectory() as tmp:
        files = emitted_files(emit(labels), Path(tmp), missing)
        if files is None:
            print('bundle: could not compile with g++ and objdump; '
                  'removed unused code by name only', file=sys.stderr)
            return by_name
        dead = {node for node in candidates if labels[node] not in files}
        if not dead:
            return by_name
        select(dead)
        text = emit()
        if not compile_cpp(text, ['-fsyntax-only'], Path(tmp), missing):
            print('bundle: code pruned with g++ does not compile; '
                  'removed unused code by name only', file=sys.stderr)
            return by_name
    return text


def dedupe_aliases(text: str) -> str:
    # Drops repeated global `using ...;` and `typedef ...;` declarations, e.g. a
    # `using ll = long long;` in both a header and the source. The first one is kept.
    toks = tokenize(text)
    seen, cuts = set(), []
    depth, i = 0, 0
    while i < len(toks):
        t = toks[i][1]
        if depth == 0 and toks[i][0] == 'ident' and t in ('using', 'typedef') \
                and (i == 0 or toks[i-1][1] in (';', '}') or toks[i-1][0] == 'directive'):
            j = i
            while j < len(toks) and toks[j][1] not in (';', '{', '}'):
                j += 1
            if j < len(toks) and toks[j][1] == ';':
                key = tuple(x[1] for x in toks[i:j+1])
                if key in seen:
                    cuts.append((toks[i][2], toks[j][3]))
                seen.add(key)
                i = j + 1
                continue
        if toks[i][0] == 'punct':
            depth += (t == '{') - (t == '}')
        i += 1

    out, pos = [], 0
    for start, end in cuts:
        out.append(text[pos:start])
        pos = end
    out.append(text[pos:])
    return ''.join(out)


def strip_comments(text: str) -> str:
    # -fpreprocessed: remove comments only, without expanding includes or macros.
    # -dD: keep #define lines. -P: no linemarkers.
    try:
        result = subprocess.run(
            ['g++', '-x', 'c++', '-fpreprocessed', '-dD', '-E', '-P', '-'],
            input=text, capture_output=True, text=True, check=True)
    except FileNotFoundError:
        sys.exit('bundle: g++ not found (use --keep-comments to skip comment stripping)')
    except subprocess.CalledProcessError as e:
        sys.exit(f'bundle: g++ failed to strip comments:\n{e.stderr}')
    return result.stdout


def tidy(text: str) -> str:
    # Remove trailing whitespace and collapse runs of blank lines left by removed lines.
    lines = [line.rstrip() for line in text.splitlines()]
    out = []
    for line in lines:
        if line or (out and out[-1]):
            out.append(line)
    while out and not out[-1]:
        out.pop()
    return '\n'.join(out) + '\n'


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument('source', type=Path)
    parser.add_argument('-o', '--output', type=Path, default='submit.cpp')
    parser.add_argument('--keep-comments', action='store_true')
    unused = parser.add_mutually_exclusive_group()
    unused.add_argument('--keep-unused', action='store_true')
    unused.add_argument('--by-name', action='store_true')
    args = parser.parse_args()

    lines, missing = [], set()
    expand(args.source.resolve(), True, set(), set(), lines, missing)
    if args.keep_unused:
        text = '\n'.join(line for _, line in lines) + '\n'
    else:
        text = prune(lines, use_compiler=not args.by_name, missing=missing)
    text = dedupe_aliases(text)
    if not args.keep_comments:
        text = strip_comments(text)
    text = tidy(text)
    if args.output:
        args.output.write_text(text)
    else:
        sys.stdout.write(text)


if __name__ == '__main__':
    main()
