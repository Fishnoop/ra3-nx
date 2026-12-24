python3 -I - "$@" <<'P'
import glob,sys
from PIL import Image
n=int(sys.argv[1]) if len(sys.argv)>1 else 1
f=sorted(glob.glob('/tmp/fr/*.ppm'))[:-1]; k=len(f)
if n==1: Image.open(f[-1]).convert('RGB').save('/tmp/p/x.png'); print(f[-1])
else:
    f=f[-n:]; m=Image.new('RGB',(1280,360*((n+1)//2)))
    for i,p in enumerate(f): m.paste(Image.open(p).convert('RGB').resize((640,360)),(i%2*640,i//2*360))
    m.save('/tmp/p/x.png'); print(f)
P
