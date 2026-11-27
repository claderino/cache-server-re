import socket,struct,sys,hashlib

port = int(sys.argv[1]); pcid = int(sys.argv[2]); out = sys.argv[3]
def frame(c,p):
    b = struct.pack('<H',c)+p
    return struct.pack('<H',len(b)+2)+b
s = socket.create_connection(('127.0.0.1',port),2)
s.sendall(frame(25,struct.pack('<QQQQ',2,pcid,0,0)))
s.settimeout(3)
data=b''
try:
    while True:
        r=s.recv(65536)
        if not r: break
        data+=r
except Exception: pass
open(out,'wb').write(data)
print('TOTAL',len(data),'SHA',hashlib.md5(data).hexdigest())
