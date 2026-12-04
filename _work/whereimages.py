import sys, re, zipfile
p = sys.argv[1]
z = zipfile.ZipFile(p)
xml = z.read('word/document.xml').decode('utf-8')
print("doc xml len", len(xml))
for m in re.finditer(r'r:embed="([^"]+)"', xml):
    pos = m.start()
    # find enclosing cell text
    start = xml.rfind('<w:tc>', 0, pos)
    seg = xml[start:pos]
    txt = ''.join(re.findall(r'<w:t[^>]*>([^<]*)</w:t>', seg))[:80]
    print("embed", m.group(1), "at", pos, "| tc text so far:", txt)
print("--- rels ---")
print(z.read('word/_rels/document.xml.rels').decode('utf-8'))
