"""Actual NPZ/BIN sculpt and retopology mesh CPU render with a depth buffer.
No generated or imitation image. Useful where Blender workbench EGL fails."""
import json, pathlib, struct, numpy as np, subprocess
from PIL import Image,ImageDraw,ImageFont
root=pathlib.Path(__file__).resolve().parent.parent
out=root/'SanatKaynaklari';a=np.load(out/'mesh20-source.npz')
meta=json.loads((out/'mesh20-metrics.json').read_text())
W,H=1600,1050
def unit(v):return v/np.maximum(np.linalg.norm(v,axis=-1,keepdims=True),1e-16)
eye=unit(np.array([.32,.12,-1.]));right=unit(np.cross(-eye,[0,1,0]));up=unit(np.cross(right,-eye))
key=unit(eye*.8+up*.7-right*.45);fill=unit(eye*.5+right*.8+up*.15)
verts=[];tris=[];edges=[];size=0
def add(p,n,q,l,wire=True):
    global size
    x=(p-np.array([0,.96,0]))@right;y=(p-np.array([0,.96,0]))@up;z=p@eye
    scale=440
    cx=420 if l==3 else 1180;cy=540
    col=np.array([176.,184.,192.]) if l==3 else np.array([126.,181.,180.])
    light=.25+.60*np.maximum(n@key,0)+.24*np.maximum(n@fill,0)+.09*np.maximum(n@up,0)
    rgb=col[None,:]*light[:,None]
    verts.append(np.c_[cx+x*scale,cy-y*scale,z,rgb].astype('<f4'))
    tris.append((q[:,[0,1,2,0,2,3]].reshape(-1,3)+size).astype('<u4'))
    if wire and l==0:
        edge=np.concatenate([q[:,[0,1]],q[:,[1,2]],q[:,[2,3]],q[:,[3,0]]])
        edge=np.unique(np.sort(edge,axis=1),axis=0);edges.append((edge+size).astype('<u4'))
    size+=len(p)
for l in (3,0):
    for i in range(len(meta['parts'])):
        k=f'{i}_{l}_';add(a[k+'p'],a[k+'n'],a[k+'q'],l)
    with (out/'head20.bin').open('rb') as f:
        for sz in (64,176):
            n=struct.unpack('<I',f.read(4))[0];p=np.frombuffer(f.read(n*12),dtype='<f4').reshape(sz+1,sz+1,3)
            if (sz==176)!=(l==3):continue
            du=np.gradient(p,axis=1);dv=np.gradient(p,axis=0);normal=unit(np.cross(dv,du))
            q=[]
            for j in range(sz):
                for i in range(sz):
                    b=j*(sz+1)+i;q.append([b,b+sz+1,b+sz+2,b+1])
            add(p.reshape(-1,3),normal.reshape(-1,3),np.array(q,dtype='<u4'),l)
blob=out/'render20.tmp'
V=np.concatenate(verts);T=np.concatenate(tris);E=np.concatenate(edges)
with blob.open('wb') as f:
    f.write(struct.pack('<5I',W,H,len(V),len(T),len(E)));f.write(V.tobytes());f.write(T.tobytes());f.write(E.tobytes())
exe=out/'render20.tmp.exe'
subprocess.run(['g++','-O3',str(root/'tools'/'render_mesh20.cpp'),'-o',str(exe)],check=True)
ppm=out/'render20.tmp.ppm';subprocess.run([str(exe),str(blob),str(ppm)],check=True)
im=Image.open(ppm).convert('RGB');d=ImageDraw.Draw(im)
font='/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf';bold='/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf'
def center(x,y,text,size,color,b=False):
    d.text((x,y),text,fill=color,font=ImageFont.truetype(bold if b else font,size),anchor='mt')
d.line((800,100,800,H-58),fill=(65,80,88),width=1)
center(420,22,'HIGH-POLY KAYNAK',34,(236,239,242),True);center(420,65,f"{meta['high_triangles']+176*176*2:,} üçgen  |  gövde + baş".replace(',','.'),22,(164,183,197))
center(1180,22,'QUAD RETOPOLOJİ / LOD0',32,(206,240,237),True);center(1180,65,f"{meta['lod_triangles'][0]+64*64*2:,} üçgen  |  gövde + baş kafesi".replace(',','.'),22,(164,183,197))
center(800,H-39,'Aynı bind pose · Gerçek mesh verilerinden derinlik tamponlu teknik render · Aksesuar katmanları hariç',20,(164,183,197))
im.save(root/'Goruntuler'/'v20-topology.png')
for p in (blob,exe,ppm):p.unlink(missing_ok=True)
print('PASS | CPU z-buffer source / quad cage comparison',len(V),len(T),len(E))
