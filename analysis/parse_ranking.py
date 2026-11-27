import struct
h = '800066007800000001005e01000000000000791e156f9365000000000102030600000000000000090054006500730074004700750069006c0064006400000000000000c80000000000000003000000000000000000000600000000000000090054006500730074004700750069006c0064000700730075006d006d00610072007900'
d = bytes.fromhex(h)
print('total', len(d))
off = 4  # skip len+cmd
(content_size,) = struct.unpack_from('<I', d, off); off += 4
print('content size', content_size)
print('count', struct.unpack_from('<H', d, off)[0]); off += 2
for label, fmt in [('logId','<Q'),('regEpoch','<Q')]:
    sz = struct.calcsize(fmt)
    print(label, struct.unpack_from(fmt, d, off)[0]); off += sz
print('seasonType', d[off]); off += 1
print('schedule', struct.unpack_from('<H', d, off)[0]); off += 2
print('guildId', struct.unpack_from('<Q', d, off)[0]); off += 8
(n,) = struct.unpack_from('<H', d, off); off += 2
print('guildName', d[off:off+n*2].decode('utf-16le')); off += n*2
for label in ('defaultScore','primaryScore','secondaryScore'):
    print(label, struct.unpack_from('<Q', d, off)[0]); off += 8
print('u16', struct.unpack_from('<H', d, off)[0]); off += 2
print('u8', d[off]); off += 1
print('guildId2', struct.unpack_from('<Q', d, off)[0]); off += 8
(n,) = struct.unpack_from('<H', d, off); off += 2
print('guildName2', d[off:off+n*2].decode('utf-16le')); off += n*2
(n,) = struct.unpack_from('<H', d, off); off += 2
print('summary', d[off:off+n*2].decode('utf-16le')); off += n*2
print('consumed', off, 'of', len(d))
