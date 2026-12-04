import sys, struct

def read_cfb(path):
    data = open(path, 'rb').read()
    assert data[:8] == bytes.fromhex('D0CF11E0A1B11AE1'), 'not CFB'
    ssz = 1 << struct.unpack_from('<H', data, 0x1E)[0]
    mssz = 1 << struct.unpack_from('<H', data, 0x20)[0]
    num_fat = struct.unpack_from('<I', data, 0x2C)[0]
    dir_start = struct.unpack_from('<I', data, 0x30)[0]
    mini_cut = struct.unpack_from('<I', data, 0x38)[0]
    minifat_start = struct.unpack_from('<I', data, 0x3C)[0]
    num_minifat = struct.unpack_from('<I', data, 0x40)[0]
    difat_start = struct.unpack_from('<I', data, 0x44)[0]
    num_difat = struct.unpack_from('<I', data, 0x48)[0]

    def sector(sid):
        off = (sid + 1) * ssz
        return data[off:off + ssz]

    difat = list(struct.unpack_from('<109I', data, 0x4C))
    sid = difat_start
    for _ in range(num_difat):
        blk = sector(sid)
        vals = struct.unpack_from('<%dI' % (ssz // 4), blk, 0)
        difat.extend(vals[:-1])
        sid = vals[-1]
    difat = [x for x in difat if x < 0xFFFFFFFA][:num_fat]

    fat = []
    for s in difat:
        fat.extend(struct.unpack_from('<%dI' % (ssz // 4), sector(s), 0))

    def chain(start):
        out = []
        s = start
        while s < 0xFFFFFFFA:
            out.append(s)
            s = fat[s]
        return out

    def read_chain(start, size=None):
        buf = b''.join(sector(s) for s in chain(start))
        return buf[:size] if size is not None else buf

    dirbuf = read_chain(dir_start)
    entries = []
    for i in range(len(dirbuf) // 128):
        e = dirbuf[i * 128:(i + 1) * 128]
        name_len = struct.unpack_from('<H', e, 0x40)[0]
        name = e[:max(0, name_len - 2)].decode('utf-16-le', 'replace')
        etype = e[0x42]
        start = struct.unpack_from('<I', e, 0x74)[0]
        size = struct.unpack_from('<Q', e, 0x78)[0]
        entries.append({'name': name, 'type': etype, 'start': start, 'size': size})
    root = next(e for e in entries if e['type'] == 5)
    ministream = read_chain(root['start'])

    minifat = []
    if num_minifat:
        mb = read_chain(minifat_start)
        minifat = list(struct.unpack_from('<%dI' % (len(mb) // 4), mb, 0))

    def read_mini(start, size):
        out = b''
        s = start
        while s < 0xFFFFFFFA:
            out += ministream[s * mssz:(s + 1) * mssz]
            s = minifat[s]
        return out[:size]

    streams = {}
    for e in entries:
        if e['type'] == 2:
            if e['size'] < mini_cut:
                streams[e['name']] = read_mini(e['start'], e['size'])
            else:
                streams[e['name']] = read_chain(e['start'], e['size'])
    return streams

def word_text(path):
    st = read_cfb(path)
    wd = st['WordDocument']
    fib_base = wd
    flags = struct.unpack_from('<H', fib_base, 0x0A)[0]
    table_name = '1Table' if (flags & 0x0200) else '0Table'
    tbl = st.get(table_name) or st.get('1Table') or st.get('0Table')
    fcClx, lcbClx = struct.unpack_from('<II', fib_base, 0x01A2)
    clx = tbl[fcClx:fcClx + lcbClx]
    # walk CLX
    i = 0
    pcdt = None
    while i < len(clx):
        clxt = clx[i]
        if clxt == 1:
            cb = struct.unpack_from('<H', clx, i + 1)[0]
            i += 3 + cb
        elif clxt == 2:
            lcb = struct.unpack_from('<I', clx, i + 1)[0]
            pcdt = clx[i + 5:i + 5 + lcb]
            break
        else:
            break
    if pcdt is None:
        return ''
    n = (len(pcdt) - 4) // 12
    cps = struct.unpack_from('<%dI' % (n + 1), pcdt, 0)
    pieces = []
    for k in range(n):
        off = 4 * (n + 1) + k * 8
        fc = struct.unpack_from('<I', pcdt, off + 2)[0]
        compressed = bool(fc & 0x40000000)
        fc = fc & 0x3FFFFFFF
        if compressed:
            fc //= 2
        pieces.append((cps[k], cps[k + 1], fc, compressed))
    out = []
    for cp_s, cp_e, fc, comp in pieces:
        cnt = cp_e - cp_s
        if comp:
            raw = wd[fc:fc + cnt]
            out.append(raw.decode('cp1252', 'replace'))
        else:
            raw = wd[fc:fc + cnt * 2]
            out.append(raw.decode('utf-16-le', 'replace'))
    return ''.join(out)

if __name__ == '__main__':
    t = word_text(sys.argv[1])
    t = t.replace('\x07', '\t|\t').replace('\x0b', '\n').replace('\x0c', '\n[PAGEBREAK]\n')
    lines = t.split('\r')
    for idx, line in enumerate(lines):
        print(f'{idx:03d}| {line}')
