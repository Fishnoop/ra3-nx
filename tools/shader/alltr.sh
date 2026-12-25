# Alle Shader übersetzen und den Test- (host/) und Switch-Ordner (romfs/shaders) füllen.
cd ~/w/ra3sh; export PATH=/opt/devkitpro/tools/bin:$PATH XENOS_EXACT_MULS=1
T="python3 -I tools/xenos2glsl.py"
$T --all named --out-dir glsl --check 2>&1 | grep -v "^OK" &
$T --all ps_n --out-dir glsl_ps --check 2>&1 | grep -v "^OK" &
XENOS_GENERIC_FETCH=1 $T --all vs_g --out-dir glsl_g --check 2>&1 | grep -v "^OK" &
wait
# Vertex-Shader ohne datenabhaengige Verzweigungen (sonst fehlen auf der Konsole Kacheln an den Felsen)
for v in glsl/*.vert.glsl glsl_g/*.vert.glsl; do
  python3 -I tools/flach.py $v /tmp/flach.glsl && { cmp -s /tmp/flach.glsl $v || { cp /tmp/flach.glsl $v; uam -s vert -o $v.dksh $v || echo FEHLER $v; }; }
done
python3 -I - <<'P'
import glob,json,os,shutil
S='/root/w/ra3sh/'; H=S+'host/'; R=S+'romfs/shaders/'
shutil.rmtree(R,ignore_errors=True); os.makedirs(R)
for d in ('glsl','glsl_ps'):
    for p in glob.glob(S+d+'/*.glsl')+glob.glob(S+d+'/*.pull'):
        shutil.copy(p,H)
        if p.endswith('.pull'): shutil.copy(p,R)
        elif os.path.exists(p+'.dksh'): shutil.copy(p+'.dksh',R+os.path.basename(p)[:-5]+'.dksh')
n=0
for j in glob.glob(S+'glsl_g/*.vert.json'):
    s=os.path.basename(j)[:-10]; v=S+'glsl_g/%s.vert.glsl'%s; g=S+'glsl_g/%s.geom.glsl'%s
    if not os.path.exists(v+'.dksh'): continue
    shutil.copy(v+'.dksh',R+s+'.gvert.dksh'); shutil.copy(v,H+s+'.gvert.glsl')
    if os.path.exists(g+'.dksh'): shutil.copy(g+'.dksh',R+s+'.ggeom.dksh')
    if os.path.exists(g): shutil.copy(g,H+s+'.ggeom.glsl')
    m=bytes(v for a in json.load(open(j))['attributes'] for v in (a['reg'],a['mask']))
    for d in (R,H): open(d+s+'.gmap','wb').write(m)
    n+=1
print('generisch',n,'romfs',len(os.listdir(R)))
P
G=~/w/xbox360-nx/ra3_nvk/src/gpu/shaders
sed 's/^#version 460$/#version 460\n#define FXAA/' $G/present.frag > host/present_fxaa.frag.glsl; cp $G/present.frag host/present.frag.glsl; cp $G/menu.frag host/menu.frag.glsl
for s in present.vert present.frag resolve.frag menu.frag; do uam -s ${s#*.} -o romfs/shaders/$s.dksh $G/$s || echo FEHLER $s; done
uam -s frag -o romfs/shaders/present_fxaa.frag.dksh host/present_fxaa.frag.glsl || echo FEHLER fxaa
# Pixel-Shader: einfache Produkte (endlich.py) und die kurze Fassung ohne Alphatest (schnell.py)
printf '#version 460\nvoid main() {}\n' > host/empty.frag.glsl; uam -s frag -o romfs/shaders/empty.frag.dksh host/empty.frag.glsl || echo FEHLER empty
for p in host/shader_????????????????.frag.glsl; do
  b=$(basename $p .frag.glsl)
  grep -q 'float frcp(' $p || { python3 -I tools/endlich.py $p /tmp/endlich.glsl && cp /tmp/endlich.glsl $p; }
  python3 -I tools/schnell.py $p host/$b.fast.frag.glsl || continue
  uam -s frag -o romfs/shaders/$b.frag.dksh $p && uam -s frag -o romfs/shaders/$b.fast.frag.dksh host/$b.fast.frag.glsl || echo FEHLER $b
done
# Eckpunkt-Shader: ebenfalls einfache Produkte
for p in host/shader_????????????????.vert.glsl host/shader_????????????????.gvert.glsl; do
  d=romfs/shaders/$(basename $p .glsl).dksh; [ -f $d ] || continue
  grep -q 'float frcp(' $p || { python3 -I tools/endlich.py $p /tmp/endlich.glsl && cp /tmp/endlich.glsl $p; }
  uam -s vert -o $d $p || echo FEHLER $p
done
python3 -I tools/takt.py romfs/shaders/*.dksh
du -sh romfs
