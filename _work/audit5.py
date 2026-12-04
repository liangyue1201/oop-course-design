# -*- coding: utf-8 -*-
from docx import Document
from docx.oxml.ns import qn
from docx.shared import Cm

DOC = r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx"
d = Document(DOC)
s = d.sections[0]
print("页面 %.2f x %.2f cm" % (s.page_width.cm, s.page_height.cm))
print("边距 上%.2f 下%.2f 左%.2f 右%.2f cm" % (s.top_margin.cm, s.bottom_margin.cm,
                                              s.left_margin.cm, s.right_margin.cm))
print("正文宽 %.2f cm" % (s.page_width.cm - s.left_margin.cm - s.right_margin.cm))

tbl = d.tables[0]._tbl
tblPr = tbl.find(qn("w:tblPr"))
w = tblPr.find(qn("w:tblW"))
ind = tblPr.find(qn("w:tblInd"))
print("tblW:", w.get(qn("w:w")), w.get(qn("w:type")),
      "| tblInd:", (ind.get(qn("w:w")), ind.get(qn("w:type"))) if ind is not None else None)
tc = tbl.findall(qn("w:tr"))[2].find(qn("w:tc"))
tcMar = tc.find(qn("w:tcPr")).find(qn("w:tcMar"))
print("tcMar:", [(m.tag.split('}')[-1], m.get(qn("w:w"))) for m in tcMar] if tcMar is not None else None)
tcW = tc.find(qn("w:tcPr")).find(qn("w:tcW"))
print("tcW:", tcW.get(qn("w:w")), tcW.get(qn("w:type")))
