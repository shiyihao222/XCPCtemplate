#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""扫描目录中的 .cpp 文件（含二级及更深子文件夹），生成单文件本地 HTML 模板速查器。

特性：
- 左栏一级目录、中栏对应 .cpp 文件、右栏代码（连排/单文件双视图）
- Pygments 预高亮，支持 14 种高亮风格（含从本机 devcpp.ini 提取的 Dev-C++ 本机配色）
- 支持明暗主题、字号调节（A+/A- 与 Ctrl+滚轮）、一键复制干净源码、全局多关键词模板搜索
- 纯静态单文件 HTML，内嵌数据与样式，双击即可离线打开

用法：
    python build_cpp_site.py <源目录> [-o 输出HTML路径]
    # 不带源目录参数时默认扫描 D:/ACM/XCPCtemplate（若该目录存在）
"""

import argparse
import json
import os
import re
import sys
from pathlib import Path

try:
    from pygments import highlight as pyg_highlight
    from pygments.formatters import HtmlFormatter
    from pygments.lexers import CppLexer
    from pygments.styles import get_style_by_name
    from pygments.token import Token
except ImportError:
    sys.exit("缺少 Pygments 库，请先运行: pip install pygments")

SCRIPT_DIR = Path(__file__).resolve().parent
DEFAULT_TEMPLATE_ROOT = Path("D:/ACM/XCPCtemplate")
DEFAULT_OUTPUT = SCRIPT_DIR / "output" / "cpp_viewer.html"

IGNORE_DIRS = {".git", ".svn", ".hg", "node_modules", "__pycache__", ".idea", ".vscode"}
SOURCE_SUFFIXES = {".cpp"}

LIGHT_STYLES = ["devcpp", "default", "vs", "xcode", "friendly", "solarized-light", "gruvbox-light"]
DARK_STYLES = ["monokai", "github-dark", "one-dark", "dracula", "nord", "material", "solarized-dark"]

# 从本机 %APPDATA%/Dev-Cpp/devcpp.ini 提取的配色，映射到 Pygments token 类名
# ini 格式经二进制确认为: 前景色, 背景色, 粗体, 斜体, 下划线
DEVCPP_CSS = """/* devcpp */
.hl-devcpp { background: #ffffff; color: #000000 }
.hl-devcpp .n, .hl-devcpp .nf, .hl-devcpp .nb, .hl-devcpp .nv, .hl-devcpp .ne, .hl-devcpp .no, .hl-devcpp .nc { color: #000000 }
.hl-devcpp .k, .hl-devcpp .kd, .hl-devcpp .kc, .hl-devcpp .kn, .hl-devcpp .kp, .hl-devcpp .kr, .hl-devcpp .kt { color: #000000; font-weight: bold }
.hl-devcpp .o, .hl-devcpp .ow { color: #FF0000; font-weight: bold }
.hl-devcpp .p { color: #FF0000; font-weight: bold }
.hl-devcpp .cp { color: #008000 }
.hl-devcpp .cpf { color: #0000FF; font-weight: bold }
.hl-devcpp .c, .hl-devcpp .cm, .hl-devcpp .c1, .hl-devcpp .ch, .hl-devcpp .cs, .hl-devcpp .cd { color: #0078D4; font-style: italic }
.hl-devcpp .s, .hl-devcpp .s1, .hl-devcpp .s2, .hl-devcpp .sd, .hl-devcpp .se, .hl-devcpp .sh, .hl-devcpp .si, .hl-devcpp .sr, .hl-devcpp .ss, .hl-devcpp .sx { color: #0000FF; font-weight: bold }
.hl-devcpp .sc { color: #000000 }
.hl-devcpp .m, .hl-devcpp .mf, .hl-devcpp .mh, .hl-devcpp .mi, .hl-devcpp .mo, .hl-devcpp .il { color: #800080 }
.hl-devcpp .err { color: #000000 }"""


def relative_luminance(rgb):
    def channel(v):
        v = v / 255.0
        return v / 12.92 if v <= 0.03928 else ((v + 0.055) / 1.055) ** 2.4
    return 0.2126 * channel(rgb[0]) + 0.7152 * channel(rgb[1]) + 0.0722 * channel(rgb[2])


def contrast_ratio(hex1, hex2):
    l1, l2 = sorted(
        (relative_luminance(parse_hex(hex1)), relative_luminance(parse_hex(hex2))),
        reverse=True,
    )
    return (l1 + 0.05) / (l2 + 0.05)


def parse_hex(hx):
    hx = hx.lstrip("#")
    return tuple(int(hx[i:i + 2], 16) for i in (0, 2, 4))


def to_hex(rgb):
    return "#{:02x}{:02x}{:02x}".format(*(max(0, min(255, int(round(v)))) for v in rgb))


def darken_for_contrast(orig_hex, bg_hex, min_ratio=4.5):
    """保持原色相，等比向黑色加深到对比度 >= min_ratio。"""
    orig = parse_hex(orig_hex)
    lo, hi = 0.0, 1.0
    for _ in range(22):
        mid = (lo + hi) / 2
        if contrast_ratio(to_hex([v * mid for v in orig]), bg_hex) >= min_ratio:
            lo = mid
        else:
            hi = mid
    return to_hex([v * lo for v in orig])


def container_default_fg(style_name, is_light):
    st = get_style_by_name(style_name)
    m = re.findall(r"#[0-9a-fA-F]{6}", st.styles.get(Token, ""))
    fg = m[0] if m else ("#222222" if is_light else "#e8e8e8")
    if is_light and contrast_ratio(fg, st.background_color) < 4.5:
        fg = darken_for_contrast(fg, st.background_color)
    return fg


def build_hl_css():
    """生成各高亮风格的 CSS，修正浅色风格默认色/低对比度色与误报 Error 背景。"""
    parts = [DEVCPP_CSS]
    for s in LIGHT_STYLES + DARK_STYLES:
        if s == "devcpp":
            continue
        is_light = s in LIGHT_STYLES
        fg = container_default_fg(s, is_light)
        fmt = HtmlFormatter(style=s, linespans="line", cssclass="hl")
        raw_css = fmt.get_style_defs(".hl-" + s)
        lines = []
        for ln in raw_css.splitlines():
            ln = ln.strip()
            if not ln.startswith(".hl-"):
                continue
            m = re.match(r"^(\.hl-[\w-]+)\s*\{([^}]*)\}(.*)$", ln)
            if m and m.group(1) == ".hl-" + s:
                # 强制容器带默认字色：Pygments 浅色主题常只给 background，
                # 未显式配色的标识符/括号会错误继承 UI 深色主题的白色字色
                props = m.group(2).strip()
                if re.search(r"\bcolor\s*:", props):
                    props = re.sub(r"\bcolor\s*:\s*[^;]+", "color: " + fg, props)
                else:
                    props = (props.rstrip(";") + "; color: " + fg) if props else ("color: " + fg)
                ln = m.group(1) + " { " + props + " }" + m.group(3)
            # 去掉 Error 块的背景色（中文全角标点常被词法器误判为 Error）
            ln = re.sub(r"\.err\s*\{[^}]*background[^}]*\}", ".err { }", ln)
            if ln.endswith("{ }"):
                continue
            lines.append(ln)

        if is_light:
            bg_m = re.search(r"background\s*:\s*(#[0-9a-fA-F]{6})", "\n".join(lines))
            bg_hex = bg_m.group(1) if bg_m else "#ffffff"
            adjusted = []
            for ln in lines:
                if ".hll" in ln or ".err" in ln or re.match(r"^\.hl-[\w-]+\s*\{", ln):
                    adjusted.append(ln)
                    continue
                col_m = re.search(r"color\s*:\s*(#[0-9a-fA-F]{6})", ln)
                if col_m and contrast_ratio(col_m.group(1), bg_hex) < 4.5:
                    fixed = darken_for_contrast(col_m.group(1), bg_hex)
                    ln = ln[:col_m.start(1)] + fixed + ln[col_m.end(1):]
                adjusted.append(ln)
            lines = adjusted
        parts.append("/* " + s + " */\n" + "\n".join(lines))
    return "\n".join(parts)


def read_text(path):
    """按 UTF-8 / GB18030 顺序尝试解码，避免中文注释乱码。"""
    raw = path.read_bytes()
    for enc in ("utf-8-sig", "utf-8", "gb18030"):
        try:
            text = raw.decode(enc)
            break
        except UnicodeDecodeError:
            continue
    else:
        text = raw.decode("utf-8", errors="replace")
    return text.replace("\r\n", "\n").replace("\r", "\n")


def format_code_html(code, lexer, hl_fmt):
    h = pyg_highlight(code, lexer, hl_fmt)
    # Error span 还原为普通文本（防止中文笔记标点出现黑块/红框）
    h = re.sub(r'<span class="err">(.*?)</span>', r"\1", h)
    h = h.replace("<span></span>", "").replace('id="line-', 'data-line="')
    h = h.replace("</span>\n<span data-line=", "</span><span data-line=")
    return h


def collect(root):
    lexer = CppLexer()
    hl_fmt = HtmlFormatter(style="monokai", linespans="line", cssclass="hl")
    groups = {}
    skipped = 0

    for dirpath, dirnames, filenames in os.walk(root):
        dirnames[:] = sorted(d for d in dirnames if d not in IGNORE_DIRS and not d.startswith("."))
        for fn in sorted(filenames):
            if Path(fn).suffix.lower() not in SOURCE_SUFFIXES:
                continue
            p = Path(dirpath) / fn
            try:
                raw_code = read_text(p)
            except OSError as exc:
                print(f"  [跳过] {p}: {exc}", file=sys.stderr)
                skipped += 1
                continue
            code = raw_code.rstrip("\n") + "\n"
            rel = p.relative_to(root)
            group = rel.parts[0] if len(rel.parts) > 1 else ""
            disp = "/".join(rel.parts[1:]) if len(rel.parts) > 1 else rel.parts[0]
            line_count = code.rstrip("\n").count("\n") + 1 if code.strip() else 0
            groups.setdefault(group, []).append({
                "path": rel.as_posix(),
                "name": disp,
                "lines": line_count,
                "code": code,
                "html": format_code_html(code, lexer, hl_fmt),
            })

    # 一级目录按名称排序，根目录下的散装 .cpp 归入最后的“（根目录）”
    dirs = []
    for g in sorted(groups, key=lambda g: (g == "", g.casefold())):
        files = sorted(groups[g], key=lambda f: f["name"].casefold())
        dirs.append({"name": g or "（根目录）", "files": files})
    return dirs, skipped


def build(source_dir, output, template_path):
    root = Path(source_dir).expanduser().resolve()
    if not root.is_dir():
        sys.exit(f"源目录不存在: {root}")
    if not template_path.is_file():
        sys.exit(f"找不到模板文件: {template_path}")

    dirs, skipped = collect(root)
    total_files = sum(len(d["files"]) for d in dirs)
    data = {"root": str(root), "totalFiles": total_files, "dirs": dirs}

    # 内嵌到 <script type="application/json"> 中，转义 </ 防止提前闭合标签
    payload = json.dumps(data, ensure_ascii=False).replace("</", "<\\/")
    html = template_path.read_text(encoding="utf-8")
    if "__CPP_DATA__" not in html or "/*__HL_STYLES_CSS__*/" not in html:
        sys.exit("模板文件缺少 __CPP_DATA__ 或 __HL_STYLES_CSS__ 占位符，请检查 template.html")
    html = html.replace("__CPP_DATA__", payload).replace("/*__HL_STYLES_CSS__*/", build_hl_css())

    output = Path(output).expanduser().resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(html, encoding="utf-8")

    print(f"源目录: {root}")
    print(f"共 {total_files} 个 .cpp 文件，{len(dirs)} 个一级目录分组" + (f"（跳过 {skipped} 个读取失败文件）" if skipped else ""))
    print(f"已生成: {output}  ({output.stat().st_size / 1024:.0f} KB)")


def main():
    parser = argparse.ArgumentParser(description="生成按一级目录分组的本地 C++ 模板 HTML 速查器")
    parser.add_argument("source", nargs="?", help="要扫描的源目录（默认 D:/ACM/XCPCtemplate）")
    parser.add_argument("-o", "--output", help=f"输出的 HTML 路径（默认 {DEFAULT_OUTPUT}）")
    args = parser.parse_args()

    source = args.source
    if not source:
        if DEFAULT_TEMPLATE_ROOT.is_dir():
            source = str(DEFAULT_TEMPLATE_ROOT)
        else:
            parser.print_help()
            sys.exit("\n请指定要扫描的目录，例如: python build_cpp_site.py D:\\code\\cpp")

    output = args.output or str(DEFAULT_OUTPUT)
    build(source, output, SCRIPT_DIR / "template.html")


if __name__ == "__main__":
    main()
