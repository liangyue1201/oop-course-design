import sys, zipfile
from docx import Document
from docx.oxml.ns import qn

p = sys.argv[1]
z = zipfile.ZipFile(p)
print("PARTS:", [n for n in z.namelist() if not n.startswith('word/theme')])

d = Document(p)
t = d.tables[0]
for ri in (0, 2):
    print(f"===== TABLE ROW {ri}")
    for ci, para in enumerate(t.rows[ri].cells[0].paragraphs[:14]):
        pf = para.paragraph_format
        ppr = para._p.pPr
        numpr = None
        if ppr is not None and ppr.numPr is not None:
            numpr = (ppr.numPr.numId.val if ppr.numPr.numId is not None else None,
                     ppr.numPr.ilvl.val if ppr.numPr.ilvl is not None else None)
        print(f"  p{ci} align={para.alignment} ls={pf.line_spacing} rule={pf.line_spacing_rule} before={pf.space_before} after={pf.space_after} ind={pf.first_line_indent} left={pf.left_indent} numPr={numpr}")
        for r in para.runs:
            rpr = r._element.rPr
            ea = rpr.rFonts.get(qn('w:eastAsia')) if (rpr is not None and rpr.rFonts is not None) else None
            asc = rpr.rFonts.get(qn('w:ascii')) if (rpr is not None and rpr.rFonts is not None) else None
            print(f"     run sz={r.font.size.pt if r.font.size else None} ascii={asc!r} ea={ea!r} b={r.font.bold} :: {r.text!r}")
