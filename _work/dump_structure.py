import sys
from docx import Document
from docx.shared import Cm
from docx.oxml.ns import qn

p = sys.argv[1]
d = Document(p)
body = d.element.body
print("SECTIONS:", len(d.sections))
for s in d.sections:
    print("  page", s.page_width.cm if s.page_width else None, "x", s.page_height.cm if s.page_height else None,
          "margins T/B/L/R", [round(x.cm,2) if x else None for x in (s.top_margin, s.bottom_margin, s.left_margin, s.right_margin)])
    print("  footer linked:", s.footer.is_linked_to_previous, "| text:", repr(" / ".join(pp.text for pp in s.footer.paragraphs)))

def dump_para(i, para, prefix=""):
    al = para.alignment
    pf = para.paragraph_format
    info = f"{prefix}P{i:03d} style={para.style.name!r} align={al} ind={pf.first_line_indent} ls={pf.line_spacing} before={pf.space_before} after={pf.space_after} outline={para._p.pPr.outlineLvl.val if para._p.pPr is not None and para._p.pPr.outlineLvl is not None else None}"
    print(info)
    for r in para.runs:
        f = r.font
        rpr = r._element.rPr
        ea = None
        if rpr is not None and rpr.rFonts is not None:
            ea = rpr.rFonts.get(qn('w:eastAsia'))
        print(f"     run sz={f.size.pt if f.size else None} name={f.name!r} ea={ea!r} b={f.bold} :: {r.text!r}")

ti = 0
for el in body.iterchildren():
    tag = el.tag.split('}')[1]
    if tag == 'p':
        from docx.text.paragraph import Paragraph
        dump_para(0, Paragraph(el, d))
    elif tag == 'tbl':
        from docx.table import Table
        t = Table(el, d)
        print(f"== TABLE {ti} rows={len(t.rows)} cols={len(t.columns)} style={t.style.name if t.style else None}")
        for ri, row in enumerate(t.rows):
            cells = []
            seen = set()
            for c in row.cells:
                if id(c._tc) in seen:
                    continue
                seen.add(id(c._tc))
                cells.append(c)
            print(f"   row {ri}: {len(cells)} uniq cells; gridspan={[ (c._tc.tcPr.gridSpan.val if c._tc.tcPr is not None and c._tc.tcPr.gridSpan is not None else 1) for c in cells]}")
            for c in cells:
                txt = c.text.replace("\n", " ⏎ ")
                print(f"      cell(w={round(c.width.cm,2) if c.width else None}) :: {txt[:200]!r}")
        ti += 1

