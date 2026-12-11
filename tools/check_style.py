"""Check the project's C formatting, file headers and public identifiers."""
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
AREAS = ("boards", "examples", "include", "ports", "src", "tests")
FIELD = r"[a-z][a-z0-9]*(?:_[a-z0-9]+)*"
C_TOKENS = re.compile(r'''"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|/\*[\s\S]*?\*/|//[^\n]*''')


def header_guard(path):
    stem = path.stem.upper()
    parent = path.parent.name.upper()
    if path.parts[0] == "include":
        group = "" if parent == "QIMU" else parent + "_"
    elif path.parts[0] == "ports":
        group = parent + "_"
    elif path.parts[0] == "tests":
        group = "TPORT_"
    else:
        group = "EX_"
    return f"__QIMU_{group}{stem}_H__"


def source_errors(path, source):
    head = re.match(r"/\*\*(.*?)\*/", source, re.S)
    if not head:
        yield "missing Javadoc file header"
        return
    header = head[1]
    if not re.search(r"(?m)^\s*\* @file " + re.escape(path.as_posix()) + r"$", header):
        yield "@file must name this file"
    for field in ("author", "copyright", "date"):
        if not re.search(r"(?m)^\s*\* @" + field + r" \S", header):
            yield f"missing @{field} in file header"
    if not re.search(r"\n \* [^@\n]+[.]\n \* [^@\s]", header):
        yield "file header needs an automatic summary and a detail sentence"
    if path.suffix == ".h":
        guard = header_guard(path)
        if not source[head.end():].startswith(f"\n#ifndef {guard}\n#define {guard}\n"):
            yield f"expected matching include guard {guard} directly after file header"
        if not source.rstrip().endswith(f"#endif /* {guard} */"):
            yield "missing closing guard comment"
    for number, line in enumerate(source.splitlines(), 1):
        if len(line) > 120 and (len(line) > 200 or not re.search(r"\S{80,}", line)):
            yield f"line {number} exceeds the line limit"
    implementation = C_TOKENS.sub(" ", source)
    for name in re.findall(r"(?m)^static\s+(?:\w+[ \t]+)+\**(\w+)\s*\(", implementation):
        if not re.fullmatch(r"[a-z][A-Za-z0-9]*", name) or len(name) > 64:
            yield f"file-local function name: {name}"
    for token in C_TOKENS.finditer(source):
        block = token[0]
        if block.startswith("//"):
            yield "use block comments for C source"
        if block.startswith("/**") and re.search(r"[@\\](brief|details)\b", block):
            yield "use the Javadoc first sentence for the summary"


def public_errors(source):
    clean = C_TOKENS.sub(" ", source)
    clean = re.sub(r"(?m)^#.*$", "", clean)
    aggregate = re.compile(r"typedef\s+(struct|enum)\s*\{([^{}]*)\}\s*(\w+)\s*;", re.S)
    for kind, body, name in aggregate.findall(clean):
        if not re.fullmatch(r"Qimu[A-Z][A-Za-z0-9]*", name) or len(name) > 32:
            yield f"public type name: {name}"
        if kind == "enum":
            for item in body.split(","):
                name = item.split("=")[0].strip()
                if name and (not re.fullmatch(r"QIMU_[A-Z][A-Z0-9_]*", name) or len(name) > 32):
                    yield f"public enumerator: {name}"
        else:
            for field in body.split(";"):
                match = re.search(r"\(\s*\*\s*(\w+)\s*\)", field) or re.search(
                    r"(\w+)\s*(?:\[[^]]*\])?\s*$", field
                )
                if match and (not re.fullmatch(FIELD, match[1]) or len(match[1]) > 32):
                    yield f"field name: {match[1]}"
    for name in re.findall(r"\b(\w+)\s*\([^;{}]*\)\s*;", aggregate.sub("", clean)):
        if not re.fullmatch(r"qimu[A-Z][A-Za-z0-9]*", name) or len(name) > 64:
            yield f"public function name: {name}"


def main():
    sources = sorted(p for area in AREAS for p in (ROOT / area).rglob("*") if p.suffix in {".c", ".h"})
    failed = False
    for path in sources:
        rel = path.relative_to(ROOT)
        source = path.read_text(encoding="utf-8")
        errors = list(source_errors(rel, source))
        if path.suffix == ".h" and (rel.parts[0] == "include" or
                                   (rel.parts[0] == "ports" and rel.parts[1] != "host")):
            errors.extend(public_errors(source))
        for error in errors:
            print(f"{rel}: {error}", file=sys.stderr)
            failed = True
    try:
        result = subprocess.run([os.environ.get("CLANG_FORMAT", "clang-format"), "--dry-run",
                                 "--Werror", *sources], check=False)
    except FileNotFoundError:
        sys.exit("clang-format 22 required (or set CLANG_FORMAT)")
    return int(failed or result.returncode != 0)


if __name__ == "__main__":
    sys.exit(main())
