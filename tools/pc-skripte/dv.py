import numpy as np,sys
from PIL import Image
f=sys.argv[1]; w,h=np.fromfile(f,'<u4',2); a=np.fromfile(f,'<f4',offset=8).reshape(h,w,-1)[:720,:1280,0]
print(np.percentile(a,[0,1,5,25,50,75,95,100]))
r=a.argsort(axis=None).argsort().reshape(a.shape); Image.fromarray((r*255//r.max()).astype('u1')).save('/tmp/p/x.png')
