"""Check that the API index reaches the documented sections in generated HTML."""
from __future__ import annotations

from html.parser import HTMLParser
from pathlib import Path
import re
import unittest
from urllib.parse import unquote, urlsplit

from build import BUILD, LIB, navigation


class Page(HTMLParser):
    def __init__(self, path: Path):
        super().__init__()
        self.ids: set[str] = set()
        self.links: list[str] = []
        self.in_article = False
        self.feed(path.read_text(encoding="utf-8"))

    def handle_starttag(self, tag, attrs):
        attrs = dict(attrs)
        if attrs.get("id"):
            self.ids.add(attrs["id"])
        if tag == "article":
            self.in_article = True
        if self.in_article and tag == "a" and attrs.get("href"):
            self.links.append(attrs["href"])

    def handle_endtag(self, tag):
        if tag == "article":
            self.in_article = False


class IndexTests(unittest.TestCase):
    def test_index_covers_library_pages(self):
        index = LIB / "API.md"
        source = index.read_text(encoding="utf-8")
        targets = {
            (index.parent / unquote(urlsplit(link).path)).resolve()
            for link in re.findall(r"\]\(([^)\s]+)\)", source)
            if urlsplit(link).fragment and urlsplit(link).path
        }
        expected = set((LIB / "docs").glob("*.md"))
        # Graph's individual API sections live in its own subdirectory.
        expected.remove(LIB / "docs" / "Graph.md")
        expected.add(LIB / "docs" / "graph" / "construction.md")
        expected.add(LIB / "template" / "README.md")
        self.assertFalse(expected - targets, sorted(expected - targets))

        nav = navigation((LIB / "README.md").read_text(encoding="utf-8"),
                         set(LIB.rglob("*.md")))
        self.assertEqual(nav[:2], [{"ホーム": "README.md"}, {"API索引": "API.md"}])
        self.assertNotIn("その他", [next(iter(item)) for item in nav])

    def test_rendered_links_and_anchors(self):
        site = BUILD / "site"
        index = site / "API" / "index.html"
        page = Page(index)
        expected_count = sum(
            bool(urlsplit(link).fragment and urlsplit(link).path)
            for link in re.findall(r"\]\(([^)\s]+)\)",
                                   (LIB / "API.md").read_text(encoding="utf-8"))
        )
        links = []
        for href in page.links:
            url = urlsplit(href)
            if url.scheme or url.netloc or not url.path or not url.fragment:
                continue
            target = (index.parent / unquote(url.path)).resolve()
            if target.is_dir():
                target /= "index.html"
            if target.is_relative_to(site.resolve()):
                links.append((target, unquote(url.fragment)))
        self.assertEqual(len(links), expected_count)
        cache = {}
        for target, fragment in set(links):
            with self.subTest(page=target.relative_to(site), anchor=fragment):
                self.assertTrue(target.is_file())
                if target not in cache:
                    cache[target] = Page(target).ids
                self.assertIn(fragment, cache[target])
        print(f"Verified {len(links)} API links to {len(cache)} pages", flush=True)


if __name__ == "__main__":
    unittest.main(verbosity=2)
