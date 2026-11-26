import socket, struct, sys, time
port = int(sys.argv[1])
def frame(cmd, payload):
    body = struct.pack('<H', cmd)+payload
    return struct.pack('<H', len(body)+2)+body
def u16(v): return struct.pack('<H',v)
def u32(v): return struct.pack('<I',v)
def recv(s):
    s.settimeout(2)
    try:
        h=s.recv(2)
        if len(h)<2: return None
        n=struct.unpack('<H',h)[0]
        d=b''
        while len(d)<n-2:
            d+=s.recv(n-2-len(d))
        return struct.unpack('<H',d[:2])[0], d[2:]
    except Exception as e:
        return 'ERR '+str(e)

variants = {
 'chars': u16(109)+u32(10)+u16(10100)+u16(6)+'garena'.encode('utf-16le'),
 'bytes': u16(109)+u32(10)+u16(10100)+u16(12)+'garena'.encode('utf-16le'),
 'ascii': u16(109)+u32(10)+u16(10100)+u16(6)+b'garena',
 'noextra': u16(109)+u32(10)+u16(10100)+u16(6)+'garena'.encode('utf-16le'),
}
for name,payload in variants.items():
    s=socket.create_connection(('127.0.0.1',port),3)
    s.sendall(frame(1,payload))
    print(name, recv(s))
    s.close()
