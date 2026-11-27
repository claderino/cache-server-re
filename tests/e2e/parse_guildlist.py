import struct, sys

b = open(sys.argv[1], 'rb').read()
o = 4
payload_size = struct.unpack_from('<I', b, o)[0]; o += 4
n = struct.unpack_from('<H', b, o)[0]; o += 2
print('payload', payload_size, 'guilds', n)

def rd(tag):
    global o
    width = {'c': 1, 'h': 2, 'C': 2, 'i': 4, 'q': 8}[tag]
    v = int.from_bytes(b[o:o + width], 'little')
    o += width
    return v

for g in range(n):
    print('--- guild', g, 'offset', o)
    seq = []
    for idx, tag in enumerate('qccsqqqcqcqcqsiiiiqh'):
        if tag == 's':
            l = struct.unpack_from('<h', b, o)[0]; o += 2
            s = b[o:o + l * 2].decode('utf-16-le', 'replace'); o += l * 2
            seq.append(f'{idx}:s="{s}"')
        else:
            v = rd(tag)
            seq.append(f'{idx}:{tag}={v}')
    print(' ', ' '.join(seq))
    nbank = rd('C')
    print('  bank count', nbank)
    for _ in range(nbank):
        print('   bank', rd('i'), rd('h'), rd('q'))
    print('  h', rd('h'))

nextra = rd('C')
print('extra count', nextra, 'end', o, 'filelen', len(b), 'rem', b[o:].hex())
