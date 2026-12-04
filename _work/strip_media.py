# -*- coding: utf-8 -*-
"""去掉模板残留的图片部件与对应关系，保证包内没有孤立资源。"""
import re
import shutil
import zipfile
from pathlib import Path

p = Path(r"D:\Work\studywork\Object-oriented programming\lab7\实验报告\lab7-黄涛 2024280357.docx")
tmp = p.with_suffix(".tmp.docx")

with zipfile.ZipFile(p) as zin:
    items = [(i, zin.read(i.filename)) for i in zin.infolist()]

rels_name = "word/_rels/document.xml.rels"
kept = []
dropped = []
for info, data in items:
    if info.filename.startswith("word/media/"):
        dropped.append(info.filename)
        continue
    if info.filename == rels_name:
        text = data.decode("utf-8")
        text = re.sub(r'<Relationship [^>]*Target="media/[^"]*"\s*/>', "", text)
        data = text.encode("utf-8")
    kept.append((info, data))

with zipfile.ZipFile(tmp, "w", zipfile.ZIP_DEFLATED) as zout:
    for info, data in kept:
        zi = zipfile.ZipInfo(info.filename, date_time=info.date_time)
        zi.compress_type = zipfile.ZIP_DEFLATED
        zi.external_attr = info.external_attr
        zout.writestr(zi, data)

shutil.move(str(tmp), str(p))
print("dropped:", dropped)
print("size: %.1f KB" % (p.stat().st_size / 1024))
