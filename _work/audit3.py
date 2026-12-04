# -*- coding: utf-8 -*-
import re
from docx import Document

DOC = r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx"
d = Document(DOC)
t = d.tables[0]

for ri in (0, 1, 3):
    print(f"\n===== row{ri} =====")
    for i, p in enumerate(t.rows[ri].cells[0].paragraphs):
        sizes = sorted({r.font.size.pt for r in p.runs if r.font.size})
        bold = sorted({r.font.bold for r in p.runs}, key=str)
        print(f"{i:02d} | sz{sizes} b{bold} align={p.alignment} ls={p.paragraph_format.line_spacing} "
              f"| {p.text!r}")

print("\n===== 全文异常扫描 =====")
allp = list(d.paragraphs) + [p for row in t.rows for c in row.cells for p in c.paragraphs]
text = "\n".join(p.text for p in allp)
checks = {
    "连续空格(>=3)": [m.start() for m in re.finditer(r"   +", text)],
    "半角逗号+中文": [m.start() for m in re.finditer(r"[\u4e00-\u9fa5],", text)],
    "中文句号后无空格无所谓": [],
    "占位符[x]": [m.start() for m in re.finditer(r"\[[A-Z_]+\]", text)],
    "TODO": [m.start() for m in re.finditer(r"TODO|待补|XXX", text)],
    "孤立'一、'": [p.text[:20] for p in allp if p.text.strip().startswith(("一、", "二、", "三、"))],
}
for k, v in checks.items():
    print(f"{k}: {len(v)}", v[:3] if v else "")

print("\n段落格式统计（表格内）：")
from collections import Counter
c = Counter()
for row in t.rows:
    for p in row.cells[0].paragraphs:
        sizes = tuple(sorted({r.font.size.pt if r.font.size else "继承" for r in p.runs})) or ("空段",)
        c[(sizes, p.alignment, p.paragraph_format.line_spacing)] += 1
for k, v in c.most_common():
    print(f"  段数={v:3d} 字号={k[0]} 对齐={k[1]} 行距={k[2]}")
