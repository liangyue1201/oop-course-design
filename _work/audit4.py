# -*- coding: utf-8 -*-
from docx import Document
from docx.oxml.ns import qn

NEW = r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx"
TPL = r"D:\Work\studywork\Object-oriented programming\lab4\lab-4 黄涛2024280357.docx"


def label_info(path, tag):
    d = Document(path)
    t = d.tables[0]
    print(f"--- {tag} ---")
    for ri in range(4):
        p = t.rows[ri].cells[0].paragraphs[0]
        pPr = p._p.pPr
        style = p.style.name if p.style is not None else None
        bold = [r.font.bold for r in p.runs]
        sz = sorted({r.font.size.pt for r in p.runs if r.font.size})
        print(f"row{ri} 首段 {p.text[:12]!r} style={style} bold={bold} sz={sz} "
              f"b元素={'w:b' in p._p.xml}")
    n = d.styles["Normal"]
    print("Normal:", n.font.size, "| 段前", n.paragraph_format.space_before,
          "| 段后", n.paragraph_format.space_after, "| 行距", n.paragraph_format.line_spacing)


label_info(TPL, "模板 lab4")
label_info(NEW, "当前 lab7")

d = Document(NEW)
print("\n篇幅统计")
t = d.tables[0]
every = [p for row in t.rows for p in row.cells[0].paragraphs]
chars = sum(len(p.text) for p in every)
print("段数:", len(every), "| 字符数:", chars)
code = [p for p in t.rows[2].cells[0].paragraphs]
print("过程列段数:", len(code))
