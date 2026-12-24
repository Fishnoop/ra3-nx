import re,collections
F=collections.defaultdict(list)
for l in open('/tmp/p/out.txt',errors='replace'):
    m=re.search(r'\[geo\] f(\d+) VS (\w+) PS (\w+) prim (\d+) n=(\d+) mask (\w) z (\S+) ib (\w+):(.)(.*)',l)
    if m: F[int(m[1])].append(m.groups()[1:])
fs=sorted(F)[-3:]
for f in fs:
  C=collections.Counter((d[7],''.join(re.findall(r':([a-z])/',d[8]))) for d in F[f]); print(f,len(F[f]),dict(C))
C=collections.Counter(); ex={}
for d in F[fs[-1]]:
    st=''.join(re.findall(r':([a-z])/',d[8]))
    if d[7] in 'ncd' or re.search('[ncd]',st): k=(d[0],d[1],d[4],d[5],d[7],st); C[k]+=1; ex[k]=(d[3],d[6],d[8])
for k,v in C.most_common(40): print(v,k,ex[k])
