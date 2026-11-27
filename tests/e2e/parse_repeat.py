"""Parse a packet payload against a BloodLib repeat format string."""
import struct, sys

HEX = sys.argv[1]
FMT = sys.argv[2]
b = bytes.fromhex(HEX)
o = int(sys.argv[3]) if len(sys.argv) > 3 else 4
WIDTH = {'c': 1, 'h': 2, 'C': 2, 'i': 4, 'q': 8, 'Q': 8, 'I': 4, 'E': 2, 'u': 2}

def block_end(fmt, start):
    nest = 1
    i = start
    while i < len(fmt):
        if fmt[i] == 'C':
            nest += 1
        elif fmt[i] == ';':
            nest -= 1
            if nest == 0:
                return i
        i += 1
    return len(fmt)

def parse(fmt, depth=0):
    global o
    out = []
    i = 0
    while i < len(fmt):
        ch = fmt[i]
        if ch == ';':
            i += 1
            continue
        if ch == 'C':
            cnt = int.from_bytes(b[o:o + 2], 'little')
            start = o
            o += 2
            end = block_end(fmt, i + 1)
            sub = fmt[i + 1:end]
            out.append(('C', cnt))
            for _ in range(cnt):
                out.append(('ITEM', parse(sub, depth + 1)))
            i = end + 1
            continue
        if ch == 's':
            ln = struct.unpack_from('<h', b, o)[0]
            st = o
            o += 2
            s = b[o:o + ln * 2].decode('utf-16-le', 'replace')
            o += ln * 2
            out.append(('s', s))
            i += 1
            continue
        n = WIDTH.get(ch)
        if n is None:
            raise ValueError('unknown format char ' + ch)
        v = int.from_bytes(b[o:o + n], 'little')
        if len(sys.argv) > 4:
            print(f'{o:4d} {ch}={v}')
        out.append((ch, v, o))
        o += n
        i += 1
    return out

def dump(items, ind=0):
    for item in items:
        if item[0] == 'ITEM':
            print(' ' * ind + 'ITEM:')
            dump(item[1], ind + 2)
        else:
            print(' ' * ind + ' '.join(str(x) for x in item))

r = parse(FMT)
dump(r)
print('end', o, 'len', len(b), 'remaining', b[o:].hex())
