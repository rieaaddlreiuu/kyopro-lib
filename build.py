"""snippets/*.cpp から public/index.html を作る。

コードを足すとき：snippets/ に「番号-id.cpp」を置いて `python build.py` を実行する。
並びはファイル名の順。ファイルの先頭に、次の行を書く（この行はページのコードには出ない）。

  //@ name: 表示する名前
  //@ group: 一覧の見出し
  //@ src: 元のファイル（あれば）
  //@ desc: 何をするものか
  //@ need: 先に必要なコードの id（あれば）
  //@ note: 使うときの注意（あれば。何行でも）
  //@ changed: 元のコードから変えたところ（あれば）
  //@ use: 使い方の例（1行ずつ、何行でも）
"""
import html
import pathlib
import re

ROOT = pathlib.Path(__file__).parent
KEYWORDS = set("""auto bool break char class const constexpr continue default do double else explicit false
for friend if inline int long namespace noexcept operator private public return size_t static static_assert
static_cast string struct template this throw true typedef typename unsigned using void while ll i128""".split())
TOKEN = re.compile(r"""(?P<c>//[^\n]*|/\*.*?\*/)|(?P<s>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')|(?P<p>^\#\w+)|(?P<w>[A-Za-z_]\w*)""",
                   re.S | re.M)
e = html.escape


def load(path):
    meta, body = {}, []
    for line in path.read_text(encoding="utf-8").splitlines():
        m = re.match(r"//@ (\w+): ?(.*)", line)
        if m:
            meta.setdefault(m[1], []).append(m[2])
        else:
            body.append(line)
    one = lambda k: meta.get(k, [""])[0]
    return dict(id=path.stem.split("-", 1)[1], name=one("name"), group=one("group"), src=one("src"), desc=one("desc"),
                need=meta.get("need", []), note=meta.get("note", []), changed=meta.get("changed", []),
                use="\n".join(meta.get("use", [])), code="\n".join(body).strip("\n"))


def paint(code):
    out, pos = [], 0
    for m in TOKEN.finditer(code):
        out.append(e(code[pos:m.start()], quote=False))
        text, pos = e(m[0], quote=False), m.end()
        if m.lastgroup == "c":
            text = f"<i>{text}</i>"
        elif m.lastgroup == "p" or m.lastgroup == "w" and m[0] in KEYWORDS:
            text = f"<b>{text}</b>"
        out.append(text)
    return "".join(out) + e(code[pos:], quote=False)


def section(s, by_id):
    need = " ".join(s["need"])
    buttons = '<button class="btn primary" type="button" data-copy="one">コピー</button>'
    if need:
        names = "と ".join(by_id[n]["name"] for n in s["need"])
        buttons += f'<button class="btn" type="button" data-copy="all">{e(names)} ごとコピー</button>'
    text = f'<p>{e(s["desc"])}</p>'
    text += "".join(f"<p>{e(n)}</p>" for n in s["note"])
    text += "".join(f'<p class="sub">元のコードから変えたところ：{e(c)}</p>' for c in s["changed"])
    use = f'<h3>使い方</h3>\n<pre>{paint(s["use"])}</pre>' if s["use"] else ""
    about = f'{s["code"].count(chr(10)) + 1}行' + (f'　{e(s["src"])}' if s["src"] else "")
    return f"""<section id="{s['id']}" data-need="{need}">
<header><h2>{e(s['name'])}</h2><div class="btns">{buttons}</div></header>
<div class="text">{text}</div>
{use}
<h3>コード<span>{about}</span></h3>
<pre><code>{paint(s['code'])}</code></pre>
</section>"""


def main():
    items = [load(p) for p in sorted((ROOT / "snippets").glob("*.cpp"))]
    by_id = {s["id"]: s for s in items}
    nav = []
    for g in dict.fromkeys(s["group"] for s in items):
        links = "".join(f'<li><a href="#{s["id"]}">{e(s["name"])}</a></li>' for s in items if s["group"] == g)
        nav.append(f"<h2>{e(g)}</h2><ul>{links}</ul>")
    page = (ROOT / "template.html").read_text(encoding="utf-8")
    page = page.replace("{{NAV}}", "\n".join(nav)).replace("{{MAIN}}", "\n".join(section(s, by_id) for s in items))
    (ROOT / "public" / "index.html").write_text(page, encoding="utf-8", newline="\n")
    print(f"public/index.html を作りました（{len(items)}個）")


if __name__ == "__main__":
    main()
