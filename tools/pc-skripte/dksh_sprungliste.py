import sys,struct,os
OPS=(('BRA',0xfff0,0xe240),('SSY',0xfff0,0xe290),('SYNC',0xfff8,0xf0f8),('EXIT',0xfff0,0xe300),('PBK',0xfff0,0xe2a0),('BRK',0xfff0,0xe340),('KIL',0xfff0,0xe330))
def scan(p):
    b=open(p,'rb').read()
    magic,hs,cs,codesz,po,np=struct.unpack_from('<6I',b,0)
    out=[]
    base=hs+0x30   # sphs etc: try both alignments
    code=b[cs:cs+codesz]
    best=None
    for start in (0x30,0x50,0x80,0x100,0x10,0x20):
        r=[]
        for o in range(start,len(code)-7,8):
            if (o-start)%32==0: continue
            w=struct.unpack_from('<Q',code,o)[0]; t=w>>48
            for n,m,v in OPS:
                if t&m==v: r.append((n,hex(o),(w>>16)&15))
        if any(x[0]=='EXIT' for x in r) and (best is None or len(r)>len(best[1])): best=(start,r)
    return best
if __name__=='__main__':
  for p in sys.argv[1:]: print(os.path.basename(p),scan(p))
