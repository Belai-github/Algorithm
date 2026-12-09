# ドキュメントサイトの保守

仕様の原本は `C++/lib/README.md`、`C++/lib/API.md`、`C++/lib/docs/` 以下の Markdown、`C++/lib/template/README.md` です。HTMLを直接編集する必要はありません。左側のナビゲーションはライブラリ索引の分類とリンクから生成されます。

## ローカルビルド

リポジトリのルートで Python 3.12 を使います。

```sh
python -m venv .venv
source .venv/bin/activate
python -m pip install -r site-tools/requirements.txt
python site-tools/build.py
python site-tools/build.py --serve
```

ビルド結果は `.site-build/site/` に出力されます。元のMarkdownを編集した場合は再度ビルドしてください。プレビューのために生成されるファイルもコミットしません。

## 自動公開

GitHub Pages の Source を GitHub Actions に設定します。main のライブラリ・サイト設定の変更で `docs-deploy.yml` が起動します。Markdownの相対リンクとアンカーはビルド時に検査され、問題があれば公開前に失敗します。C++の実装・テストへの相対リンクはGitHub上のファイルへ変換されます。外部サイトの応答は検査対象外です。

公開先: https://belai-github.github.io/Algorithm/

仕様書の改稿は [執筆規則](DOCUMENTATION_STYLE.md) に従います。

## 数式とスタイル

仕様書の数式は Arithmatex で処理し、MathJax でブラウザに表示します。インラインは `$...$` または `\(...\)`、ブロックは `$$...$$` または `\[...\]` を使えます。GitHub上の表示との互換性を考慮し、原則としてドル記法を使用します。コードブロックとインラインコードは数式変換の対象外です。

スタイルは `site-tools/assets/extra.css` にまとめています。MathJax 本体はバージョンを固定した CDN から読み込みます。

ビルド後に `python site-tools/test_math.py` を実行すると、数式の4種類の記法、コード内のリテラル、生成HTMLの数式マーカーを検査できます。

ライブラリ一覧は `C++/lib/README.md`、関数・型・マクロの索引は `C++/lib/API.md` です。サイトのナビゲーションはこの分類と掲載順に連動します。API名を追加・変更するときは索引も更新します。

公開前に `python site-tools/test_index.py` で生成HTMLのAPIリンクと見出しを検査します。`python site-tools/test_examples.py` はACLに依存しない9本の小規模ライブラリの使用例を C++20 でコンパイル・実行します。どちらも公開ワークフローに組み込んでいます。
