import glob,sys,os
from PIL import Image,ImageDraw
fs=sorted(glob.glob('/tmp/dd/at*'),key=os.path.getmtime); n=os.path.basename(fs[-1]).split('-')[0]
fs=[f for f in sorted(glob.glob('/tmp/dd/'+n+'-*')) if 'target' in f or 'resolve' in f]
W=5;m=Image.new('RGB',(W*320,((len(fs)+W-1)//W)*200))
d=ImageDraw.Draw(m)
for i,f in enumerate(fs):
    im=Image.open(f).convert('RGB');print(os.path.basename(f),im.size,im.getextrema()); im.thumbnail((318,180)); m.paste(im,(i%W*320,i//W*200+14)); d.text((i%W*320,i//W*200),os.path.basename(f)[7:45],fill=(255,255,0))
m.save('/tmp/p/x.png')
