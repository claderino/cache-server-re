import struct
want = '800066007800000001005e01000000000000791e156f9365000000000102030600000000000000090054006500730074004700750069006c0064006400000000000000c80000000000000003000000000000000000000600000000000000090054006500730074004700750069006c0064000700730075006d006d00610072007900'
got = '800066007800000001005e0100000000000025029965000000000102000600000000000000090054006500730074004700750069006c00640064000000000000000000000000000000c8000000000000000000000600000000000000090054006500730074004700750069006c0064000700730075006d006d00650072007900'

def parse(h):
    d = bytes.fromhex(h); off = 4
    sz, = struct.unpack_from('<I', d, off); off += 4
    cnt, = struct.unpack_from('<H', d, off); off += 2
    out = {}
    out['logId'], = struct.unpack_from('<Q', d, off); off += 8
    out['regEpoch'], = struct.unpack_from('<Q', d, off); off += 8
    out['seasonType'] = d[off]; off += 1
    out['schedule'], = struct.unpack_from('<H', d, off); off += 2
    out['guildId'], = struct.unpack_from('<Q', d, off); off += 8
    n, = struct.unpack_from('<H', d, off); off += 2
    out['guildName'] = d[off:off+n*2].decode('utf-16le'); off += n*2
    for k in ('defaultScore','primaryScore','secondaryScore'):
        out[k], = struct.unpack_from('<Q', d, off); off += 8
    out['z16'], = struct.unpack_from('<H', d, off); off += 2
    out['z8'] = d[off]; off += 1
    out['guildId2'], = struct.unpack_from('<Q', d, off); off += 8
    n, = struct.unpack_from('<H', d, off); off += 2
    out['guildName2'] = d[off:off+n*2].decode('utf-16le'); off += n*2
    n, = struct.unpack_from('<H', d, off); off += 2
    out['summary'] = d[off:off+n*2].decode('utf-16le'); off += n*2
    out['consumed'] = off
    return out

for label, h in [('WANT', want), ('GOT', got)]:
    print(label, parse(h))
