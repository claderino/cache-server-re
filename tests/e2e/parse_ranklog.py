import struct, sys

b = bytes.fromhex(open(sys.argv[1]).read().strip())
o = 4
size = struct.unpack_from('<I', b, o)[0]; o += 4
count = struct.unpack_from('<H', b, o)[0]; o += 2
print('size', size, 'count', count)
for i in range(count):
    vals = []
    for tag in 'qqchq':
        if tag == 'c':
            vals.append(('c', b[o])); o += 1
        elif tag == 'h':
            vals.append(('h', struct.unpack_from('<H', b, o)[0])); o += 2
        else:
            vals.append((tag, struct.unpack_from('<Q', b, o)[0])); o += 8
    print(' entry', i, vals)
    n = struct.unpack_from('<h', b, o)[0]; o += 2
    s1 = b[o:o+n*2].decode('utf-16-le', 'replace'); o += n*2
    print('  s1', repr(s1))
    for tag in 'qqq':
        print('  ', tag, struct.unpack_from('<Q', b, o)[0]); o += 8
    print('  h', struct.unpack_from('<H', b, o)[0]); o += 2
    print('  c', b[o]); o += 1
    print('  q', struct.unpack_from('<Q', b, o)[0]); o += 8
    for k in range(2):
        n = struct.unpack_from('<h', b, o)[0]; o += 2
        s = b[o:o+n*2].decode('utf-16-le', 'replace'); o += n*2
        print('  s%d' % k, repr(s))
print('end', o, 'len', len(b), 'rem', b[o:].hex())
