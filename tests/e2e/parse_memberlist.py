import struct, sys

b = bytes.fromhex(sys.argv[1])
o = 4
size = struct.unpack_from('<I', b, o)[0]; o += 4
gid = struct.unpack_from('<Q', b, o)[0]; o += 8
count = struct.unpack_from('<H', b, o)[0]; o += 2
print('size', size, 'guild', gid, 'count', count)
for i in range(count):
    pcid = struct.unpack_from('<Q', b, o)[0]; o += 8
    grade = b[o]; o += 1
    world, race, job = struct.unpack_from('<HHH', b, o); o += 6
    n = struct.unpack_from('<H', b, o)[0]; o += 2
    name = b[o:o + n * 2].decode('utf-16-le', 'replace'); o += n * 2
    level = struct.unpack_from('<H', b, o)[0]; o += 2
    spare = b[o]; o += 1
    idx = struct.unpack_from('<H', b, o)[0]; o += 2
    print(f'{i:2d} pcid={pcid} grade={grade} world={world} race={race} job={job} name={name!r} level={level} spare={spare} idx={idx}')
print('end', o, 'len', len(b))
