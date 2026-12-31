#!/usr/bin/env python3
"""VERAXIS original PBR-inspired material pack. The source sheets are
original generated albedo artwork. Height and roughness are authored estimates,
not physically scanned data. Run from the game's root with Pillow and numpy."""
from pathlib import Path
import numpy as np
from PIL import Image, ImageFilter
N=512
root=Path('data')
def crop(file,i):
    im=Image.open(root/file).convert('RGB'); w,h=im.size
    x=(i%2)*w//2;y=(i//2)*h//2
    return np.asarray(im.crop((x+9,y+9,x+w//2-9,y+h//2-9)).resize((N,N),Image.Resampling.LANCZOS),dtype=np.float32)
def periodic(t):
    # Cosine blend in a narrow seam margin, leaving the interior unchanged.
    for axis in [0,1]:
        a=np.swapaxes(t,0,axis)
        for i in range(20):
            k=.5-.5*np.cos(np.pi*i/20)
            avg=(a[i]+a[-i-1])*.5
            a[i]=avg*(1-k)+a[i]*k
            a[-i-1]=avg*(1-k)+a[-i-1]*k
    return t
def blur(a,r):
    t=np.tile(np.uint8(np.clip(a,0,255)),(3,3))
    return np.asarray(Image.fromarray(t).filter(ImageFilter.GaussianBlur(r)),dtype=np.float32)[N:2*N,N:2*N]
def material(t,target,rough,strength,color=0.4):
    t=periodic(t.copy())
    lum=t@np.array([.2126,.7152,.0722],dtype=np.float32)
    # Remove broad baked lighting while preserving the sharper surface relief.
    local=blur(lum,14)
    detail=(lum+11)/(local+11)
    neutral=(.68+.32*lum/(lum.mean()+.01))*(detail**.80)
    chroma=t/(lum[...,None]+.01)
    chroma=chroma/(chroma.mean((0,1))+.001)
    a=np.array(target)[None,None,:]*neutral[...,None]*(1+color*(chroma-1))
    h=.65*blur(lum,1.0)+.35*lum
    h=(h-h.mean())/(h.std()+1.0)
    dx=(np.roll(h,1,1)-np.roll(h,-1,1))*strength
    dy=(np.roll(h,1,0)-np.roll(h,-1,0))*strength
    nz=np.sqrt(1+dx*dx+dy*dy)
    r=np.clip(rough+.045*np.clip(h,-2,2),.22,.96)
    nr=np.stack([127.5+127*dx/nz,127.5+127*dy/nz,255*r],-1)
    return np.uint8(np.clip(a,0,255)),np.uint8(np.clip(nr,0,255))
kit=[crop('material-source-v27-kit.png',i) for i in range(4)]
world=[crop('material-source-v27-world.png',i) for i in range(4)]
# Preserve independently authored skin and technical rubber layers.
oldA=np.frombuffer((root/'pbr19.rgb').read_bytes(),np.uint8).reshape(-1,N,N,3)[:12]
oldB=np.frombuffer((root/'pbr19-nr.rgb').read_bytes(),np.uint8).reshape(-1,N,N,3)[:12]
A=list(oldA);B=list(oldB)
# Extract a single intact basalt face rather than projecting masonry joints onto cliffs.
stone=Image.open(root/'material-source-v27-world.png').convert('RGB')
w,h=stone.size
rock=np.asarray(stone.crop((int(w*.815),int(h*.126),int(w*.922),int(h*.185))).resize((N,N),Image.Resampling.LANCZOS),dtype=np.float32)
spec={0:(kit[0],(104,106,108),.84,.40,.12),
 1:(kit[2],(104,112,119),.32,.34,.33),
 2:(kit[1],(104,76,54),.61,.45,.35),
 3:(rock,(97,103,104),.87,.56,.20),
 5:(world[2],(108,87,61),.92,.69,.48),
 6:(kit[3],(153,123,73),.44,.34,.62),
 8:(world[0],(70,91,79),.77,.64,.60),
 9:(kit[0],(106,43,39),.86,.44,.38),
 10:(world[1],(107,114,118),.78,.87,.25),
 11:(kit[3],(139,102,54),.39,.35,.52),
 12:(world[3],(110,85,65),.91,.73,.48)}
A.append(A[0]);B.append(B[0])
for i,s in spec.items(): A[i],B[i]=material(*s)
(root/'pbr19.rgb').write_bytes(np.stack(A).tobytes())
(root/'pbr19-nr.rgb').write_bytes(np.stack(B).tobytes())
print('V27: 13 layers, 11 updated surfaces; independent sRGB albedo and linear NR.')
