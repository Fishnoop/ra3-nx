import re,collections,subprocess,sys
L=sys.argv[1]  # rex_perfil.log
th=None;n=0;C=collections.defaultdict(collections.Counter);mode=0;fps=0
for l in open(L,errors='replace'):
    m=re.match(r'==== .*juego ([\d.]+) fps',l)
    if m: fps=float(m[1]); continue
    m=re.match(r'-- hilo (\d+) "([^"]*)',l)
    if m: th=m[1]; continue
    m=re.match(r'\s+(\d+) muestras',l)
    if m: n=int(m[1]); continue
    m=re.match(r'\s+([\d.]+)%\s+pc imagen\+(0x[0-9a-f]+)',l)
    if m and fps<13: C[th][m[2]]+=float(m[1])*n/100
for t in sys.argv[2:]:
    c=C[t]; ad=list(c); r=subprocess.run(['/opt/devkitpro/devkitA64/bin/aarch64-none-elf-addr2line','-Cfe','/root/w/nro/ra3-090.elf']+ad,capture_output=True,text=True).stdout.splitlines()[::2]
    f=collections.Counter()
    for a,s in zip(ad,r): f[s[:80]]+=c[a]
    tot=sum(f.values()); print('==',t,round(tot))
    for s,v in f.most_common(28): print('%6.1f %5.1f%% %s'%(v,100*v/tot,s))
