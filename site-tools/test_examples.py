"""Compile and run the standalone examples of small, ACL-independent references."""
from __future__ import annotations

import os
from pathlib import Path
import re
import subprocess
import tempfile
import unittest

from build import LIB


LIBRARIES = (
    "Euclid", "HilbertOrder", "Sieve_of_Eratosthenes",
    "SmallestPrimeFactor", "compress", "divisors", "isqrt",
    "mod_pow", "prime_factors",
)


class Examples(unittest.TestCase):
    def test_small_library_examples(self):
        compiler = os.environ.get("CXX", "g++")
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            for name in LIBRARIES:
                with self.subTest(library=name):
                    doc = (LIB / "docs" / f"{name}.md").read_text(encoding="utf-8")
                    include = re.search(r"^## インクルード\n\n\x60{3}cpp\n(.*?)\n\x60{3}$",
                                        doc, re.M | re.S)
                    example = re.search(r"^## 使用例\n\n\x60{3}cpp\n(.*?)\n\x60{3}$",
                                        doc, re.M | re.S)
                    self.assertIsNotNone(include)
                    self.assertIsNotNone(example)
                    source = tmp / f"{name}.cpp"
                    exe = tmp / "example"
                    source.write_text(
                        "#include <cassert>\n" + include[1] +
                        "\nint main() {\n" + example[1] + "\n}\n",
                        encoding="utf-8",
                    )
                    subprocess.run([compiler, "-std=c++20", "-O2", "-I", str(LIB),
                                    str(source), "-o", str(exe)], check=True)
                    subprocess.run([str(exe)], check=True, timeout=10)
                    print(f"Passed: {name}", flush=True)


if __name__ == "__main__":
    unittest.main(verbosity=2)
