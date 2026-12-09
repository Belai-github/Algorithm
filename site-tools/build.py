"""Build Pages from the library's original Markdown files; no generated files are tracked."""
from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
import unicodedata
from pathlib import Path
from urllib.parse import quote, unquote, urlsplit

import yaml

ROOT = Path(__file__).resolve().parents[1]
LIB = ROOT / "C++" / "lib"
TOOLS = ROOT / "site-tools"
BUILD = ROOT / ".site-build"
DOCS = BUILD / "docs"
SOURCE_URL = "https://github.com/Belai-github/Algorithm/blob/main/"
LINK = re.compile(r"\]\((?P<url>[^()\s]+)(?P<tail>(?:\s+[^)]*)?)\)")
HEADING = re.compile(r"^(#{1,6})[ \t]+(.+?)\s*$")
FENCE = re.compile(r"^[ ]{0,3}(\x60{3,}|~{3,})")


def slug(title: str) -> str:
    """GitHub-style Unicode heading IDs, including repeated spaces."""
    title = re.sub(r"<[^>]+>", "", title).strip().lower()
    return "".join(
        "-" if c == " " else c
        for c in title
        if c in " _-" or unicodedata.category(c)[0] in "LMN"
    )


def convert(markdown: str, source: Path, pages: set[Path]) -> str:
    """Add explicit heading IDs and rewrite links to non-document source files."""
    used: set[str] = set()
    fence: str | None = None
    output: list[str] = []

    def replace_link(match: re.Match[str]) -> str:
        raw = match["url"]
        url = urlsplit(raw)
        if url.scheme or url.netloc or not url.path or url.path.startswith("/"):
            return match[0]
        target = (source.parent / unquote(url.path)).resolve()
        if target in pages:
            return match[0]
        if not target.is_relative_to(ROOT):
            raise ValueError(f"{source.relative_to(ROOT)}: link outside repository: {raw}")
        if not target.exists():
            raise ValueError(f"{source.relative_to(ROOT)}: missing link target: {raw}")
        kind = "tree" if target.is_dir() else "blob"
        base = SOURCE_URL.replace("/blob/", f"/{kind}/")
        href = base + quote(target.relative_to(ROOT).as_posix(), safe="/")
        if url.query:
            href += "?" + url.query
        if url.fragment:
            href += "#" + url.fragment
        return "](" + href + match["tail"] + ")"

    for line in markdown.splitlines():
        marker = FENCE.match(line)
        if marker:
            run = marker[1]
            if fence is None:
                fence = run
            elif run[0] == fence[0] and len(run) >= len(fence) and not line[marker.end():].strip():
                fence = None
            output.append(line)
            continue
        if fence is not None:
            output.append(line)
            continue
        heading = HEADING.match(line)
        if heading:
            title = re.sub(r"[ \t]+#+$", "", heading[2])
            base = slug(title)
            if not base:
                base = "section"
            ident = base
            i = 0
            while ident in used:
                i += 1
                ident = f"{base}-{i}"
            used.add(ident)
            line = f"{heading[1]} {title} {{#{ident}}}"
        # Ignore inline-code spans: C++ syntax may contain Markdown-like text.
        parts = re.split(r"(\x60+[^\x60]*\x60+)", line)
        for i in range(0, len(parts), 2):
            parts[i] = LINK.sub(replace_link, parts[i])
        output.append("".join(parts))
    return "\n".join(output) + "\n"


def navigation(index: str, pages: set[Path]) -> list:
    """Derive groups and page order from the existing library index."""
    nav: list = [{"ホーム": "README.md"}, {"API索引": "API.md"}]
    added = {LIB / "README.md", LIB / "API.md"}
    if LIB / "API.md" not in pages:
        raise FileNotFoundError(LIB / "API.md")
    group: str | None = None
    children: list = []

    def finish_group() -> None:
        if group and children:
            nav.append({group: children.copy()})
            children.clear()

    for line in index.splitlines():
        if line.startswith("## "):
            finish_group()
            group = line[3:].strip()
        for match in re.finditer(r"\[([^\]]+)\]\(([^)\s]+)\)", line):
            raw = urlsplit(match[2])
            if raw.scheme or raw.netloc or not raw.path:
                continue
            target = (LIB / unquote(raw.path)).resolve()
            if target in pages and target not in added:
                # A library landing page may link to its own reference subpages.
                subdir = target.parent / target.stem.lower()
                subpages = []
                for entry in re.finditer(r"\[([^\]]+)\]\(([^)\s]+)\)", target.read_text(encoding="utf-8")):
                    href = urlsplit(entry[2])
                    if href.scheme or href.netloc or not href.path:
                        continue
                    child = (target.parent / unquote(href.path)).resolve()
                    if child in pages and child.is_relative_to(subdir) and child not in added:
                        subpages.append({entry[1]: child.relative_to(LIB).as_posix()})
                        added.add(child)
                path = target.relative_to(LIB).as_posix()
                item = [{"概要": path}, *subpages] if subpages else path
                children.append({match[1]: item})
                added.add(target)
    finish_group()
    extra = sorted(pages - added)
    if extra:
        nav.append({"その他": [{p.stem: p.relative_to(LIB).as_posix()} for p in extra]})
    return nav


def prepare() -> Path:
    pages = set(LIB.rglob("*.md"))
    index = LIB / "README.md"
    if index not in pages:
        raise FileNotFoundError(index)
    if DOCS.exists():
        shutil.rmtree(DOCS)
    DOCS.mkdir(parents=True)
    for source in sorted(pages):
        dest = DOCS / source.relative_to(LIB)
        dest.parent.mkdir(parents=True, exist_ok=True)
        dest.write_text(convert(source.read_text(encoding="utf-8"), source, pages), encoding="utf-8")
    shutil.copytree(TOOLS / "assets", DOCS / "assets", dirs_exist_ok=True)
    config = yaml.safe_load((ROOT / "mkdocs.yml").read_text(encoding="utf-8"))
    config["docs_dir"] = str(DOCS)
    config["site_dir"] = str(BUILD / "site")
    config["nav"] = navigation(index.read_text(encoding="utf-8"), pages)
    generated = BUILD / "mkdocs.yml"
    generated.write_text(yaml.safe_dump(config, allow_unicode=True, sort_keys=False), encoding="utf-8")
    print(f"Prepared {len(pages)} Markdown pages", flush=True)
    return generated


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--prepare-only", action="store_true")
    parser.add_argument("--serve", action="store_true")
    args = parser.parse_args()
    config = prepare()
    if not args.prepare_only:
        command = "serve" if args.serve else "build"
        subprocess.run([sys.executable, "-m", "mkdocs", command, "-f", str(config)], cwd=ROOT, check=True)


if __name__ == "__main__":
    main()
