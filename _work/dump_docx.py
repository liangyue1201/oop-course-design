import sys, docx
p = sys.argv[1]
d = docx.Document(p)
for i, para in enumerate(d.paragraphs):
    t = para.text.rstrip()
    if t.strip():
        print(f"[{i}][{para.style.name}] {t}")
print("=== TABLES:", len(d.tables))
for ti, tb in enumerate(d.tables):
    print(f"-- table {ti} {len(tb.rows)}x{len(tb.columns)}")
    for r in tb.rows:
        print(" | ".join(c.text.strip().replace("\n", " / ") for c in r.cells))
