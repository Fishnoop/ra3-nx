import re,collections,subprocess,sys
L=sys.argv[1]  # rex_perfil.log
ELF=sys.argv[2]; lo,hi=float(sys.argv[3]),float(sys.argv[4])
fps=0;n=0;th=None;C=collections.defaultdict(collections.Counter);W=collections.Counter();N=collections.Counter();nm={};nw=0;cpu=collections.Counter()
for l in open(L,errors='replace'):
    m=re.match(r'==== .*juego ([\d.]+) fps',l)
    if m: fps=float(m[1]); nw+=lo<=fps<=hi; continue
    if not lo<=fps<=hi: continue
    m=re.match(r'-- hilo (\d+) "([^"]*)": CPU ([\d.]+)',l)
    if m: th=m[1]; nm[th]=m[2]; cpu[th]+=float(m[3]); continue
    m=re.match(r'\s+(\d+) muestras, (\d+)% esp',l)
    if m: n=int(m[1]); W[th]+=n*int(m[2])/100; N[th]+=n; continue
    m=re.match(r'\s+([\d.]+)%\s+pc imagen\+(0x[0-9a-f]+)',l)
    if m: C[th][m[2]]+=float(m[1])*n/100
for t,_ in cpu.most_common(5):
    c=C[t]; ad=list(c); r=subprocess.run(['/opt/devkitpro/devkitA64/bin/aarch64-none-elf-addr2line','-Cfe',ELF]+ad,capture_output=True,text=True).stdout.splitlines()[::2]
    f=collections.Counter()
    for a,s in zip(ad,r): f[s[:70]]+=c[a]
    tot=sum(f.values()); print('==',t,nm[t],'CPU %.0f%%'%(cpu[t]/nw),'samples',N[t],'kernelwait %.0f'%W[t],'listed %.0f'%tot)
    for s,v in f.most_common(int(sys.argv[5])): print('  %5.1f%% %s'%(100*v/N[t],s))
