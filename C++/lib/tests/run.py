"""Compile and run library tests, independently for each translation unit."""
from __future__ import annotations

import argparse
import os
from pathlib import Path
import re
import subprocess
import sys
import tempfile

HERE = Path(__file__).resolve().parent
LIB = HERE.parent


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--acl", type=Path, required=True,
                        help="AC Library root containing the atcoder directory")
    parser.add_argument("--cxx", default=os.getenv("CXX", "g++"))
    parser.add_argument("tests", nargs="*", help="Optional test names without .cpp")
    args = parser.parse_args()
    acl = args.acl.resolve()
    if not (acl / "atcoder" / "convolution").is_file():
        parser.error(f"AC Library not found: {acl}")
    tests = sorted(HERE.glob("*_test.cpp"))
    if args.tests:
        selected = {name.removesuffix(".cpp") for name in args.tests}
        tests = [p for p in tests if p.stem in selected]
        if selected != {p.stem for p in tests}:
            parser.error("unknown test name")
    if not tests:
        parser.error("no tests found")
    failed = []
    with tempfile.TemporaryDirectory(prefix="algorithm-tests-") as tmp:
        tmp = Path(tmp)
        # typical_nodes.hpp is a collection of snippets. Remove the six
        # alternative top-level declarations of seg; test the actual types.
        source = (LIB / "typical_nodes.hpp").read_text(encoding="utf-8")
        types, count = re.subn(
            r"^(?:segtree|lazy_segtree|segtree_beats)<[^\n]+> seg\([^\n]*\);\s*$",
            "", source, flags=re.M,
        )
        if count != 6:
            raise RuntimeError(f"Expected six snippet declarations, found {count}")
        (tmp / "typical_nodes_generated.hpp").write_text(types, encoding="utf-8")
        for test in tests:
            print(f"=== {args.cxx}: {test.stem} ===", flush=True)
            exe = tmp / test.stem
            try:
                subprocess.run(
                    [args.cxx, "-std=c++20", "-O2", "-g", "-Wall", "-Wextra",
                     "-Wpedantic", "-fsanitize=undefined",
                     "-fno-sanitize-recover=undefined", "-I", str(acl),
                     "-I", str(tmp), str(test), "-o", str(exe)],
                    check=True, timeout=180,
                )
                subprocess.run([str(exe)], check=True, timeout=120)
            except (subprocess.CalledProcessError, subprocess.TimeoutExpired) as exc:
                failed.append(test.stem)
                print(f"FAIL: {test.stem}: {exc}", file=sys.stderr, flush=True)
    print(f"Passed {len(tests)-len(failed)}/{len(tests)} tests", flush=True)
    if failed:
        print("Failed: " + ", ".join(failed), file=sys.stderr)
    return bool(failed)


if __name__ == "__main__":
    sys.exit(main())
