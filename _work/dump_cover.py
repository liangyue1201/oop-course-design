import sys
from docx import Document

d = Document(sys.argv[1])
for pi, p in enumerate(d.paragraphs[:12]):
    print(f"P{pi}: {p.text!r}")
    for ri, r in enumerate(p.runs):
        print(f"   r{ri}: {r.text!r}")
