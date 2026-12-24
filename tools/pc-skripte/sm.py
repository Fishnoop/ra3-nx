import sys,mmap,struct
p=sys.argv[1]
with open(p,'rb') as h:
    m=mmap.mmap(h.fileno(),0,access=mmap.ACCESS_READ)
    r=[]
    for pat in (b'\x10\x2a\x11\x00',b'\x10\x2a\x11\x01',b'\x00\x11\x2a\x10',b'\x01\x11\x2a\x10'):
        n=0;i=m.find(pat)
        while i>=0: n+=1;i=m.find(pat,i+4)
        r.append(n)
    print(p,r,m[:4])
    if m[:3]==b'BIG':
        cnt=struct.unpack('>I',m[8:12])[0]; o=16; L=[]
        for _ in range(cnt):
            a,s=struct.unpack('>II',m[o:o+8]); e=m.find(b'\0',o+8); L.append((m[o+8:e].decode('latin1'),a,s)); o=e+1
        print(cnt); 
        for x in L:
            if 'shader' in x[0].lower() or '.fx' in x[0].lower(): print(x)
        for x in sorted(L,key=lambda x:-x[2])[:12]: print('  big',x)
