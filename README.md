# 競プロ ライブラリ

**https://kyopro-lib.iise2xqyz.com**

競技プログラミングで使い回している C++（C++20）の class や関数を、ボタンでコピーできるページです。コピーすると、先頭に出典の URL がコメントで入ります。

`public/index.html` は、`snippets/` のコードと `template.html` から `build.py` で作っています。直接は直しません。

## コードを足す

1. `snippets/` に `番号-id.cpp` を置く。先頭に `//@ name:` などの行を書く（書き方は `build.py` の先頭）
2. `python build.py` を実行する
3. commit して `main` に push すると、Cloudflare Workers に自動でデプロイされる
