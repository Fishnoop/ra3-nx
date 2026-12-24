import glob,os,numpy as np
last=None
for f in sorted(glob.glob('/tmp/st/*-pre*')):
    a=np.fromfile(f,'<f4',offset=8)[:1280*720]; 
    if last is not None:
        ch=a!=last; n=ch.mean()
        if n>0.0005: print(os.path.basename(f)[6:-6],'%.3f'%n,'z %.4f..%.4f'%(a[ch].min(),a[ch].max()))
    last=a
