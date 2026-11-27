import struct, sys

b = bytes.fromhex(open(sys.argv[1]).read().strip())
o = 8  # after len/cmd/size
guild = struct.unpack_from('<Q', b, o)[0]; o += 8
ncraft = struct.unpack_from('<H', b, o)[0]; o += 2
print('guild', guild, 'crafts', ncraft)
for ci in range(ncraft):
    cid = struct.unpack_from('<Q', b, o)[0]; o += 8
    state, scale, ctype = b[o], b[o+1], b[o+2]; o += 3
    recipe = struct.unpack_from('<H', b, o)[0]; o += 2
    w1 = struct.unpack_from('<H', b, o)[0]; o += 2
    designated = b[o]; o += 1
    recipient = struct.unpack_from('<H', b, o)[0]; o += 2
    print(f' craft id={cid} state={state} scale={scale} type={ctype} recipe={recipe} w1={w1} designated={designated} recipient={recipient}')
    print('  res8', b[o:o+8].hex()); o += 8
    times = struct.unpack_from('<IIII', b, o); o += 16
    print('  times', [hex(t) for t in times])
    print('  vals', struct.unpack_from('<HHH', b, o)); o += 6
    w2 = struct.unpack_from('<H', b, o)[0]; o += 2
    print('  val32', hex(struct.unpack_from('<I', b, o)[0])); o += 4
    print('  w2', w2)
    nassent = struct.unpack_from('<H', b, o)[0]; o += 2
    print('  assent count', nassent)
    for ai in range(nassent):
        union = b[o]; o += 1
        pcid = struct.unpack_from('<Q', b, o)[0]; o += 8
        n = struct.unpack_from('<H', b, o)[0]; o += 2
        name = b[o:o+n*2].decode('utf-16-le', 'replace'); o += n*2
        print(f'   assent union={union} pcid={pcid} name={name!r}')
    print('  post-assent at', o, b[o:o+24].hex())
print('end', o, 'len', len(b), 'rem', b[o:].hex())
