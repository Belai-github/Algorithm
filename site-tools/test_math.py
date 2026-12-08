"""Regression tests for math markup, including the generated site."""
from __future__ import annotations

import unittest
from html.parser import HTMLParser

import markdown
import yaml

from build import ROOT, LIB, BUILD, convert


class MathMarkup(HTMLParser):
    def __init__(self) -> None:
        super().__init__()
        self.inline = 0
        self.block = 0

    def handle_starttag(self, tag, attrs):
        classes = dict(attrs).get("class") or ""
        if "arithmatex" in classes.split():
            self.inline += tag == "span"
            self.block += tag == "div"


class MathTests(unittest.TestCase):
    def test_delimiters_and_code(self):
        config = yaml.safe_load((ROOT / "mkdocs.yml").read_text(encoding="utf-8"))
        extensions = []
        settings = {}
        for item in config["markdown_extensions"]:
            if isinstance(item, str):
                extensions.append(item)
            else:
                extensions.extend(item)
                settings.update(item)
        source = r"""Inline $x_i$ and \(y_i\).

$$
\sum_{i=0}^{n-1}a_i
$$

\[
\frac{a}{b}
\]

| Complexity |
| --- |
| $O(N\log N)$ |

`$not_math$`

```cpp
// $not_math$ and \(not_math\)
```
"""
        html = markdown.markdown(
            convert(source, LIB / "README.md", set()),
            extensions=extensions,
            extension_configs=settings,
        )
        parser = MathMarkup()
        parser.feed(html)
        self.assertEqual(parser.inline, 3)
        self.assertEqual(parser.block, 2)
        self.assertIn("$not_math$", html)
        self.assertIn(r"\(not_math\)", html)
        self.assertIn(r"\sum_{i=0}^{n-1}a_i", html)

    def test_published_page_markup(self):
        for name in ("CumSum2D", "FPS"):
            with self.subTest(page=name):
                path = BUILD / "site" / "docs" / name / "index.html"
                html = path.read_text(encoding="utf-8")
                parser = MathMarkup()
                parser.feed(html)
                self.assertGreaterEqual(parser.inline, 1)
                self.assertGreaterEqual(parser.block, 1)
                self.assertIn("assets/math.js", html)
                self.assertIn("mathjax@3.2.2/es5/tex-mml-chtml.js", html)


if __name__ == "__main__":
    unittest.main(verbosity=2)
