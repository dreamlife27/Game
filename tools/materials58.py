from pathlib import Path
import subprocess
import numpy as np
from scipy.ndimage import gaussian_filter
root=Path(__file__).resolve().parents[1]; mats=root/'SanatKaynaklari/PBR58';out=[[],[]]
for i in range(8):
    r=580 if i<4 else 627
    x=627*(i%2);y=r*((i//2)%2); end=r if y==0 else 1254
    src=mats/('cepheler.png' if i<4 else 'yuzeyler.png')
    raw=subprocess.check_output(['convert',str(src),'-crop',f'619x{end-y-8}+{x+4}+{y+4}','+repage','-resize','512x512!','-depth','8','RGB:-'])
    rgb=np.frombuffer(raw,'u1').reshape(512,512,3).copy()
    if i in (4,7):
        for axis in [0,1]:
            a=rgb.swapaxes(0,axis)
            for k in range(9):
                d=(a[-1-k].astype(float)-a[k])*(1-k/9)**2*.5
                a[k]=np.rint(a[k]+d);a[-1-k]=np.rint(a[-1-k]-d)
    l=(rgb.astype('f')/255.)@np.array([.2126,.7152,.0722],dtype='f')
    mask=gaussian_filter(l,1.3,mode='wrap')
    h=(gaussian_filter(l,.52,mode='wrap')-gaussian_filter(l,7.,mode='wrap'))
    h=np.tanh(h/max(.03,float(h.std()))*.6)
    grad=lambda axis: (np.roll(h,1,axis)-np.roll(h,-1,axis)) * [.16,.16,.34,.18,.34,.42,.26,.32][i]
    dx,dy=grad(1),-grad(0)
    n=np.sqrt(dx*dx+dy*dy+1)
    rough=np.clip([.5,.65,.54,.56,.77,.49,.85,.59][i]-.12*h-.09*(mask-.3),.16,.96)
    nr=np.rint(np.stack([dx/n*.5+.5,dy/n*.5+.5,rough],-1)*255).astype('u1')
    for j,data in enumerate((rgb,nr)):out[j].append(np.flipud(data).tobytes())
for j,name in enumerate(('pbr19.rgb','pbr19-nr.rgb')):
    path=root/'data'/name;data=path.read_bytes()
    assert len(data) in [n*512*512*3 for n in (45,53)]
    path.write_bytes(data[:45*512*512*3]+b''.join(out[j]))
