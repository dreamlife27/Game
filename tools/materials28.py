#!/usr/bin/env python3
"""Build V28 array from eight original generated albedos; normal/roughness
are material-specific estimates. Retain V27 base 13 layers byte-for-byte.
The originals are packaged so this can run offline with Pillow and numpy.
Run from project root. Repeated runs are deterministic."""
from pathlib import Path
import numpy as np
from PIL import Image, ImageFilter
P=Path('data');N=512
def tile(path,i):
    im=Image.open(P/path).convert('RGB');w,h=im.size
    x=(i%2)*w//2;y=(i//2)*h//2
    a=np.array(im.crop((x+8,y+8,x+w//2-8,y+h//2-8)).resize((N,N),Image.Resampling.LANCZOS),dtype=np.float32)
    for axis in (0,1):
        t=np.swapaxes(a,0,axis)
        for j in range(15):
            f=.5-.5*np.cos(j/15*np.pi)
            m=(t[j]+t[-1-j])*.5
            t[j]=m*(1-f)+t[j]*f;t[-1-j]=m*(1-f)+t[-1-j]*f
    return a
def blur(a,r):
    t=np.tile(np.uint8(np.clip(a,0,255)),(3,3))
    return np.asarray(Image.fromarray(t).filter(ImageFilter.GaussianBlur(r)),dtype=np.float32)[N:2*N,N:2*N]
def material(a,target,rough,strength):
    l=a@np.array([.2126,.7152,.0722],np.float32)
    # Preserve functional marks, reduce low-frequency lighting baked into art.
    level=blur(l,18)
    a=a*(target/(l.mean()+.01))*((l.mean()+22)/(level+22))[...,None]**.22
    height=.62*blur(l,1.1)+.38*l
    height=(height-height.mean())/(height.std()+1)
    dx=(np.roll(height,1,1)-np.roll(height,-1,1))*strength
    dy=(np.roll(height,1,0)-np.roll(height,-1,0))*strength
    z=np.sqrt(1+dx*dx+dy*dy)
    rr=np.clip(rough-.045*np.clip(height,-2,2),.22,.97)
    nr=np.stack([127.5+127*dx/z,127.5+127*dy/z,rr*255],-1)
    return np.uint8(a.clip(0,255)),np.uint8(nr.clip(0,255))
spec=[(124,.42,.72),(104,.49,.66),(103,.82,.48),(115,.52,.45),(126,.87,.77),(112,.47,.82),(104,.78,.59),(88,.29,.30)]
A=[];B=[]
for i,(target,rough,strength) in enumerate(spec):
    source='material-source-v28-kit.png' if i<4 else 'material-source-v28-city.png'
    a,b=material(tile(source,i%4),target,rough,strength);A.append(a);B.append(b)
for name,new in [('pbr19.rgb',A),('pbr19-nr.rgb',B)]:
    orig=(P/name).read_bytes()
    assert len(orig) in (13*N*N*3,21*N*N*3)
    (P/name).write_bytes(orig[:13*N*N*3]+np.stack(new).tobytes())
print('V28: 21 independent material array layers, eight appended. 512x512.')
