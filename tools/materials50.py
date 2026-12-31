"""Prepare four original image-generated material swatches for engine UVs.
No game assets. Approximate height/roughness from diffuse microcontrast,
not measured scans. Periodic edge blending for repeating game materials."""
from pathlib import Path
from PIL import Image
import numpy as np
from scipy.ndimage import gaussian_filter
root=Path(__file__).resolve().parents[1];out=root/'SanatKaynaklari'/'PBR50';N=512
im=Image.open(out/'source-original.png').convert('RGB');W,H=im.size
rng=np.random.default_rng(5001)
maps=[[],[]]
def edgeblend(a):
    # Fade only the outer 14 pixels into the opposite edge average.
    a=a.copy();n=14
    for axis in (0,1):
        a=np.swapaxes(a,axis,0)
        for i in range(n):
            t=(1-i/n)**2*.5
            x=a[i].copy();y=a[-i-1].copy()
            a[i]=x*(1-t)+y*t;a[-i-1]=y*(1-t)+x*t
        a=np.swapaxes(a,axis,0)
    return a
spec=[('41-ten',(0,0),.72,.49,.72),('42-teknik-orgu',(1,0),.62,.76,1.95),('43-bakir-patina',(0,1),.65,.46,1.55),('44-seramik',(1,1),.81,.34,.58)]
for name,(x,y),target,rough,amplitude in spec:
    tile=im.crop((x*W//2+5,y*H//2+5,(x+1)*W//2-5,(y+1)*H//2-5)).resize((N,N),Image.Resampling.LANCZOS)
    rgb=np.asarray(tile,dtype=np.float32)/255
    lum=rgb@np.array([.2126,.7152,.0722],np.float32)
    # Retain weave/pores/scratches, remove slow illumination variation.
    broad=gaussian_filter(lum,45,mode='wrap')
    rel=lum/(broad+.035)
    rel/=np.mean(rel)
    # Material tint is controlled by the game's palette, not fixed black source.
    color=(target*rel[...,None]**.72)*np.clip((rgb/(lum[...,None]+.003))**.24,.86,1.14)
    if name.startswith("43"): color=.70*rgb/(broad[...,None]+.08)*.72
    color=edgeblend(np.clip(color,.025,.98))
    micro=gaussian_filter(lum,.42,mode='wrap')-gaussian_filter(lum,6,mode='wrap')
    micro/=max(np.std(micro),.008)
    height=edgeblend(np.tanh(micro*.55))
    dx=(np.roll(height,-1,1)-np.roll(height,1,1))*amplitude*.18
    dy=(np.roll(height,-1,0)-np.roll(height,1,0))*amplitude*.18
    length=np.sqrt(1+dx*dx+dy*dy)
    nr=np.stack([.5-.5*dx/length,.5+.5*dy/length,np.clip(rough-.045*height,.21,.91)],-1)
    col=np.uint8(np.clip(color,0,1)*255+.5);nr=np.uint8(np.clip(nr,0,1)*255+.5)
    # Source images top-down, OpenGL image rows bottom-up.
    Image.fromarray(col).save(out/(name+'-basecolor.png'));Image.fromarray(nr).save(out/(name+'-normalrough.png'))
    Image.fromarray(np.uint8((height*.5+.5)*255)).save(out/(name+'-height.png'))
    xy=nr[:,:,:2].astype(np.float32)/127.5-1
    nz=np.sqrt(np.maximum(0,1-(xy**2).sum(axis=-1)))
    Image.fromarray(np.uint8(np.dstack([nr[:,:,:2],(nz*.5+.5)*255]))).save(out/(name+'-normal.png'))
    Image.fromarray(nr[:,:,2]).save(out/(name+'-roughness.png'))
    maps[0].append(np.flipud(col).tobytes());maps[1].append(np.flipud(nr).tobytes())
    print(name,'mean',col.mean(axis=(0,1)).round(2),'normal std',nr[:,:,:2].std().round(2))
for filename,layers in zip(('pbr19.rgb','pbr19-nr.rgb'),maps):
    p=root/'data'/filename;old=p.read_bytes();assert len(old)>=41*N*N*3
    p.write_bytes(old[:41*N*N*3]+b''.join(layers))
print('45 layers, new source-backed albedo + derived height and normal/roughness')
