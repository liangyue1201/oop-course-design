# -*- coding: utf-8 -*-
import re
import zipfile

from docx import Document
from docx.oxml.ns import qn

P = r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx"
d = Document(P)
t = d.tables[0]._tbl
for i, tr in enumerate(t.findall(qn("w:tr"))):
    trPr = tr.find(qn("w:trPr"))
    flags = [c.tag.split("}")[-1] for c in trPr] if trPr is not None else []
    trH = trPr.find(qn("w:trHeight")) if trPr is not None else None
    print("row", i, "trPr:", flags, "| trHeight:",
          (trH.get(qn("w:val")), trH.get(qn("w:hRule"))) if trH is not None else None)

with zipfile.ZipFile(P) as z:
    x = z.read("word/document.xml").decode("utf-8")
    names = z.namelist()

print("explicit page breaks:", len(re.findall(r'w:type="page"', x)))
print("sectPr:", x.count("<w:sectPr"))
print("header/footer parts:", [n for n in names if "header" in n or "footer" in n])
