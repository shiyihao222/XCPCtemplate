# XCPC 代码模板速查

我的算法竞赛 / XCPC C++ 模板库，配套一个自动生成、支持语法高亮的在线速查网页。

## 在线访问

**https://shiyihao222.github.io/XCPCtemplate/**

代码推送到 `main` 分支后，GitHub Actions 会自动扫描仓库中的所有 `.cpp` 文件，生成单文件网页并部署到 GitHub Pages，无需手动运行脚本。

## 功能特性

- **三栏导航**：左栏为一级目录分组，中栏为对应 `.cpp` 文件列表，右栏显示代码。
- **两种浏览方式**：「连排」把当前目录的模板连续排列并支持点击跳转、滚动同步高亮；「单文件」一次只看一个，支持上一个 / 下一个快速翻阅。
- **全局模板搜索**：同时搜索文件名与代码内容，支持多个关键词空格组合（如 `线段树 lazy`、`并查集 路径压缩`），快捷键 `Ctrl + K` 或 `/` 聚焦，`Esc` 清空。
- **明暗主题切换**：深色 / 浅色界面主题，自动匹配同亮度高亮风格。
- **14 种代码高亮风格**：含 6 种经典浅色风格、7 种深色风格，以及从本机 `devcpp.ini` 提取的 **Dev-C++（本机配色）**；浅色风格已做文字对比度校准。
- **字号调节**：右上角 `A−` / `A+` 调整（11～24px），代码区支持 `Ctrl + 滚轮`，点数字恢复默认。
- **一键复制**：每个代码卡片右上角可复制干净源码（不含行号），长模板滚动时标题栏吸顶保持可复制。
- **偏好记忆**：主题、高亮风格、字号、浏览模式自动保存在浏览器本地；当前文件或搜索词记录在 URL 中，刷新不丢失。

## 目录分组

模板按仓库一级文件夹自动分组（根目录下零散的 `.cpp` 归入「（根目录）」）：

`00前言`、`01.STL`、`02.基础算法`、`03.数据结构`、`04.搜索与图论`、`05.数学`、`06.动态规划`、`07.贪心`、`08计算几何`、`09.杂项`、`11.进阶数据结构` 等。

## 如何更新网页

在本地目录 `D:\ACM\XCPCtemplate` 中修改、新增或删除 `.cpp` 文件后执行：

```bash
git add .
git commit -m "更新模板"
git push
```

推送完成后，GitHub Actions 会在约 20～40 秒内自动重新生成并部署，刷新在线网页即可看到最新内容。

## 本地离线生成网页（可选）

网页同样支持纯本地生成，双击打开 HTML 即可完全离线使用。

依赖：Python 3 与本机已安装的 [Pygments](https://pypi.org/project/Pygments/)。

```bash
# 安装依赖（若未安装）
pip install pygments

# 扫描当前目录生成到 output/cpp_viewer.html（默认源目录见脚本内 DEFAULT_TEMPLATE_ROOT）
python build_cpp_site.py

# 指定源目录和输出文件
python build_cpp_site.py . -o cpp_viewer_local.html
```

本地 `D:\project\cppviewer\一键生成.bat` 也可双击一键生成并打开离线网页。

## 仓库结构与文件说明

| 文件 | 说明 |
|------|------|
| 各一级目录下的 `*.cpp` | 模板源代码（支持 UTF-8 与 GBK 编码，中文注释不会乱码） |
| `build_cpp_site.py` | 扫描 `.cpp`、用 Pygments 预高亮并生成单文件 HTML 的脚本 |
| `template.html` | 网页前端模板（三栏布局、搜索、配色、交互逻辑） |
| `.github/workflows/pages.yml` | GitHub Actions 自动构建并发布 GitHub Pages 的工作流 |

说明：`.gitignore` 已排除目录内的编译产物（`.exe`）、压缩包、PDF 笔记（`cpp_pdfs/`）、快捷方式以及旧版本地 `cpp_viewer.html`，这些文件保留在本地磁盘但不推送到 GitHub。
