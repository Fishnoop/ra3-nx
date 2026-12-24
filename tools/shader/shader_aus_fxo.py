import glob,struct,os,sys
sys.path.insert(0,'/root/w/ref/legobatman-recomp/tools/scripts')
from vs_generic_key import generic_key
S='/root/w/ra3sh/'
def fnv(b):
    h=1469598103934665603
    for c in b: h=((h^c)*1099511628211)&0xFFFFFFFFFFFFFFFF
    return h
os.makedirs(S+'be_ps',exist_ok=True); os.makedirs(S+'be_vs',exist_ok=True)
ps={};vs={}
for p in sorted(glob.glob(S+'fxo/*.fxo')):
    b=open(p,'rb').read(); n=os.path.basename(p)[:-4]
    for magic in (b'\x10\x2a\x11\x00',b'\x10\x2a\x11\x01'):
        i=b.find(magic)
        while i>=0:
            _,virt,phys,_,_,_,so=struct.unpack('>7I',b[i:i+28])
            if so and so<virt and virt<0x8000 and i+virt+phys<=len(b):
                off,sz=struct.unpack('>2I',b[i+so:i+so+8]); u=b[i+virt+off:i+virt+off+sz]
                if len(u)==sz and sz%4==0 and sz:
                    if magic[3]==0: ps.setdefault(fnv(u),(u,[]))[1].append(n)
                    else: vs.setdefault(fnv(u),(u,[]))[1].append(n)
                else: print('Größe?',n,hex(i),off,sz)
            else: print('Kopf?',n,hex(i),virt,phys,so)
            i=b.find(magic,i+4)
print('PS',len(ps),'VS',len(vs))
for d,k,e in ((ps,'be_ps','frag'),(vs,'be_vs','vert')):
    for h,(u,_) in d.items(): open(f'{S}{k}/shader_{h:016X}.ucode.be.{e}','wb').write(u)
keys={}
for h,(u,n) in vs.items():
    k,f=generic_key(struct.unpack('>%dI'%(len(u)//4),u)); keys.setdefault(k,[]).append((h,n[0]))
print('Schlüssel',len(keys))
miss=0
for p in sorted(glob.glob(S+'named/*.ucode.bin.vert')):
    d=open(p,'rb').read(); k,f=generic_key(struct.unpack('<%dI'%(len(d)//4),d))
    if k not in keys: miss+=1; print('kein Schlüssel',p[-30:-15],len(d),f)
kp={p.split('shader_')[1][:16] for p in glob.glob(S+'named/*.bin.frag')}
print('bekannte PS in fxo',len([h for h in kp if int(h,16) in ps]),'von',len(kp),'; VS ohne Schlüssel',miss)
