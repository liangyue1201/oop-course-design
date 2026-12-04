# -*- coding: utf-8 -*-
"""只读审查 lab7 实验报告：结构、格式、代码/输出一致性、图片信息。"""
import re
import zipfile
from pathlib import Path

from docx import Document
from docx.shared import Emu

BASE = Path(r"D:\Work\studywork\Object-oriented programming\lab7")
DOC = BASE / "实验报告" / "lab7-黄涛 2024280357.docx"


def emu_desc(emu):
    if emu is None:
        return "?"
    return "%.2fcm" % (emu / 360000.0)


def run_info(par):
    info = []
    for r in par.runs:
        f = r.font
        info.append((f.size.pt if f.size else None,
                     f.bold, f.name,
                     r._element.rPr.rFonts.get(
                         "{http://schemas.openxmlformats.org/wordprocessingml/2006/main}eastAsia")
                     if r._element.rPr is not None and r._element.rPr.rFonts is not None else None))
    sizes = sorted({i[0] for i in info if i[0]})
    bolds = sorted({i[1] for i in info})
    fonts = sorted({i[2] for i in info if i[2]})
    east = sorted({i[3] for i in info if i[3]})
    return sizes, bolds, fonts, east


doc = Document(str(DOC))

print("=== 包部件 ===")
with zipfile.ZipFile(DOC) as z:
    for i in z.infolist():
        if "media" in i.filename:
            print("  ", i.filename, i.file_size, "B")
    xml = z.read("word/document.xml").decode("utf-8")

print("pict 段:", xml.count("<w:pict"), "| drawing:", xml.count("<w:drawing"))

# 图片尺寸（VML style 里 width/height 单位 pt）
for m in re.finditer(r'<v:shape[^>]*style="([^"]*)"', xml):
    style = m.group(1)
    w = re.search(r"width:([\d.]+)pt", style)
    h = re.search(r"height:([\d.]+)pt", style)
    if w and h:
        print("图片: %.2fcm x %.2fcm" % (float(w.group(1)) / 28.3465, float(h.group(1)) / 28.3465))

print("\n=== 表格 ===")
tbl = doc.tables[0]
print("行数:", len(tbl.rows), "| 列数:", len(tbl.columns))
for ri, row in enumerate(tbl.rows):
    print(f"row{ri}: {len(row.cells[0].paragraphs)} 段")

print("\n=== 正文单元格逐段 ===")
ps = tbl.rows[2].cells[0].paragraphs
for i, par in enumerate(ps):
    sizes, bolds, fonts, east = run_info(par)
    mark = ""
    if "w:pict" in par._p.xml:
        mark = "[IMG]"
    text = par.text
    short = text if len(text) <= 60 else text[:60] + "…"
    print(f"{i:03d}{mark} | sz{sizes} b{bolds} font{fonts} east{east} "
          f"| align={par.alignment} ls={par.paragraph_format.line_spacing} "
          f"sb={par.paragraph_format.space_before} sa={par.paragraph_format.space_after} | {short!r}")

print("\n=== 代码清单一致性 ===")
texts = [(p.text or " ") for p in ps]


def check(name, src_file, start):
    src = (BASE / src_file).read_text(encoding="utf-8").rstrip("\n").split("\n")
    src = [x if x else " " for x in src]
    seg = texts[start:start + len(src)]
    ok = seg == src
    print(f"{src_file}: 段落 {start}..{start+len(src)-1} 一致={ok} 行数={len(src)}")
    if not ok:
        for k, (a, b) in enumerate(zip(seg, src)):
            if a != b:
                print("   首个差异行", k + 1, repr(a), "!=", repr(b))
                break
    return start + len(src)


idx = texts.index("1. 编写的代码")
nxt = check("basic", "lab7-basic.cpp", idx + 1)
print("   basic 之后第", nxt, "段:", repr(texts[nxt]))
nxt2 = check("improved", "lab7-improved.cpp", nxt + 1)
print("   improved 之后第", nxt2, "段:", repr(texts[nxt2]))
