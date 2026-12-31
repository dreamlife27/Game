#!/usr/bin/env python3
"""Create original compact albedo + tangent normal/roughness array assets.
An optional generated texture contact sheet supplies the first four base surfaces.
The extra layers and all microstructure/roughness are independently authored.
"""
import sys
from pathlib import Path
import numpy as np
from PIL import Image
N=512
rng=np.random.default_rng(190019)
y,x=np.mgrid[:N,:N].astype(np.float32)/N
def noise(size):
    a=rng.uniform(0,1,(size,size)).astype(np.float32)
    # periodic 3x tile then crop center, smooth bicubic resample
    z=np.tile(a,(3,3))
    return np.asarray(Image.fromarray(z).resize((3*N,3*N),Image.Resampling.BICUBIC))[N:2*N,N:2*N].clip(0,1)
def norm(a):
    return np.clip((a-np.mean(a))/(np.std(a)+1e-6),-2.8,2.8)
def rgb(c,h,scale):
    return np.clip(np.array(c)[None,None,:]*(1+scale*h[...,None]),0,255)
def pack(a,h,rough,strength):
    dx=(np.roll(h,1,axis=1)-np.roll(h,-1,axis=1))*strength
    dy=(np.roll(h,1,axis=0)-np.roll(h,-1,axis=0))*strength
    n=np.sqrt(1+dx*dx+dy*dy)
    return np.uint8(a.clip(0,255)),np.uint8(np.stack([127.5+127*dx/n,127.5+127*dy/n,255*np.broadcast_to(rough,h.shape)],-1).clip(0,255))
# Tile-specific frequencies avoid large brush patterns. Dense weave, anodized
# plating, hide pores, concrete grit, skin pores, wet granular pavement,
# oxide-patinated brass and technical rubber.
m=norm(noise(9)); f=norm(noise(52)); g=norm(noise(216)); micro=norm(noise(512))
warp=np.cos(2*np.pi*x*112)*np.cos(2*np.pi*y*112)
weave=np.cos(2*np.pi*x*112+np.pi*np.sign(np.cos(2*np.pi*y*112))*.27)+np.cos(2*np.pi*y*112)
scr=np.maximum(0,np.sin(2*np.pi*(x*3+y*97+noise(18)*.09))-.965)*12
grain=np.cos(2*np.pi*(y*20+noise(13)*.36))*.22+g*.25
pores=(np.maximum(0,g-1.08))**1.3
specs=[
 ((77,84,89),.05*m+.08*f+.30*weave+.10*micro,.81+.040*f,.30),
 ((66,89,95),.17*m+.06*f+.07*g+scr*.14,.43+.085*f+.07*scr,.43),
 ((92,66,50),.12*m+.16*f+.31*grain+.14*g,.66+.06*f,.36),
 ((102,108,112),.12*m+.23*f+.27*g+.17*micro,.88+.045*f,.47),
 ((165,132,114),.035*m+.07*f-.20*pores+.05*micro,.61+.055*f,.16),
 ((62,67,72),.12*m+.24*f+.38*g+.17*micro,.65+.13*f-.14*(m>.6),.46),
 ((145,116,73),.12*m+.10*f+.12*g+scr*.23,.32+.12*f+.08*scr,.42),
 ((53,60,65),.08*m+.14*f+.23*np.cos(2*np.pi*y*73)*np.cos(2*np.pi*x*73)+.11*micro,.79+.04*f,.38),
 ((76,88,78),.13*m+.30*np.cos(2*np.pi*(x*59+noise(12)*.15))+.11*f,.72+.06*f,.49),
 ((92,55,49),.12*m+.09*f+.25*weave+.08*g,.82+.08*f,.32),
 ((69,74,78),.12*m+.19*f+.34*g+.13*micro,.67+.12*f,.48),
 ((121,99,59),.13*m+.10*f+.12*g+scr*.25,.36+.12*f,.42)
]
tiles={}
for sheet,src in enumerate(sys.argv[1:3]):
    im=Image.open(src).convert('RGB')
    w,h=im.size
    for k in range(4):
        x0=(k%2)*w//2;y0=(k//2)*h//2
        t=np.asarray(im.crop((x0+8,y0+8,x0+w//2-8,y0+h//2-8)).resize((N,N),Image.Resampling.LANCZOS),dtype=np.float32)
        # Bond perimeter to the opposite edge over 24 px, retain the center.
        # No discontinuities at tile borders; baked brightness is controlled.
        for i in range(24):
            z=(1-np.cos(np.pi*i/24))*.5
            a=(t[:,i]+t[:,-1-i])*.5
            t[:,i]=a*(1-z)+t[:,i]*z;t[:,-1-i]=a*(1-z)+t[:,-1-i]*z
        for i in range(24):
            z=(1-np.cos(np.pi*i/24))*.5
            a=(t[i]+t[-1-i])*.5
            t[i]=a*(1-z)+t[i]*z;t[-1-i]=a*(1-z)+t[-1-i]*z
        tiles[(0 if sheet==0 else 8)+k]=t
A=[];B=[]
for k,(c,h,r,s) in enumerate(specs):
    al=rgb(c,h,.49 if k!=4 else .24)
    if k in tiles:
        t=tiles[k]
        # Keep original texture color while normalizing average exposure.
        t=t/(t.mean(axis=(0,1))+1)*np.float32(c)
        al=.83*t+.17*al
        h=h+.21*norm(t.mean(-1))
    a,b=pack(al,h,np.clip(r,.18,.98),s)
    A.append(a);B.append(b)
Path('data/pbr19.rgb').write_bytes(np.stack(A).tobytes())
Path('data/pbr19-nr.rgb').write_bytes(np.stack(B).tobytes())
print('12 original PBR layers, 512 x 512:', 'generated color basis' if tiles else 'procedural color basis')
