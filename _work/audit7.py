# -*- coding: utf-8 -*-
import re

from docx import Document

NEW = r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx"
TPL = r"D:\Work\studywork\Object-oriented programming\lab4\lab-4 黄涛2024280357.docx"

for tag, path in (("当前", NEW), ("模板", TPL)):
    d = Document(path)
    par = d.tables[0].rows[0].cells[0].paragraphs[1]
    x = re.sub(r' xmlns:[a-zA-Z0-9]+="[^"]*"', "", par._p.xml)
    print("=====", tag, "row0 p1 =====")
    print(x[:800])
    print()
