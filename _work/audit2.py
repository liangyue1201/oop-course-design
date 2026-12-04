# -*- coding: utf-8 -*-
import re
from docx import Document

DOC = r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx"
d = Document(DOC)
ps = d.tables[0].rows[2].cells[0].paragraphs
full = "\n".join(p.text for p in ps)
print("总段数:", len(ps), "| 总字数:", len(full.replace("\n", "")))
for kw in ["实验结论", "改进后的代码", "运行结果与比较", "对象数量", "对照项", "委托构造", "结论"]:
    print(f"{kw} -> 出现 {full.count(kw)} 次, 段落 {[i for i, p in enumerate(ps) if kw in p.text][:8]}")

print("\n--- 140..152 ---")
for i in range(140, 153):
    print(f"{i:03d} | {ps[i].text!r}")

print("\n--- 段落 245..248 全文 ---")
for i in range(245, len(ps)):
    print(f"\n{i:03d} >>> {ps[i].text!r}")

print("\n--- 246 的 XML（去命名空间声明）---")
x = ps[246]._p.xml
x = re.sub(r' xmlns:[a-zA-Z0-9]+="[^"]*"', "", x)
print(x[:3000])
