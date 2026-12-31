"""Original periodic six-material library: layered wear and physical relief."""
from pathlib import Path
import numpy as np
from scipy.ndimage import gaussian_filter
from PIL import Image
root=Path(__file__).resolve().parents[1]
out=root/'SanatKaynaklari/PBR69';out.mkdir(exist_ok=True)
N=512;y,x=np.mgrid[0:N,0:N]/N
rng=np.random.default_rng(6918)
def noise(s):
 a=gaussian_filter(rng.normal(size=(N,N)),s,mode='wrap');return a/(a.std()+1e-9)
def sm(a,b,v):
 t=np.clip((v-a)/(b-a),0,1);return t*t*(3-2*t)
def edge(v,n):
 q=(v*n)%1;return np.minimum(q,1-q)
def tint(b,m,c):return np.array(b)+m[...,None]*np.array(c)
g=noise(.65);m=noise(3);b=noise(19)
s=gaussian_filter(rng.normal(size=(N,N)),(23,.65),mode='wrap');s/=s.std()
seam=np.minimum(edge(x,2),edge(y,2));plate=sm(.008,.026,seam)
edgewear=(1-sm(.026,.075,seam))*sm(-.2,1.2,m+.5*s)
scratch=sm(1.1,2.4,s)*sm(-.4,.9,b)
bolt=np.exp(-((edge(x+.035,2)/.025)**2+(edge(y+.04,2)/.031)**2)*3)
tiles=[('painted_alloy', tint([99,121,130],b,[10,11,13])+g[...,None]*2+edgewear[...,None]*[83,58,29]+scratch[...,None]*[38,36,31]+bolt[...,None]*[55,56,51]-(1-plate)[...,None]*48,.10*plate+.023*bolt+.004*m-.008*scratch,.49+.08*b-.21*edgewear)]
# molded polymer case: shallow injection grooves, label inset, small stippling
panel=sm(.018,.042,np.minimum(edge(x,2),edge(y,3)))
stipple=(np.sin(x*2*np.pi*128)*np.sin(y*2*np.pi*128)+1)*.5
tiles.append(('molded_polymer',tint([132,143,150],b,[12,11,10])+panel[...,None]*14+stipple[...,None]*4+g[...,None]*3,.06*panel+.007*stipple+.003*m,.72+.08*b-.07*panel))
# Glass: irregular dust/oily streaks, subdued dark reflective coating.
smear=sm(.15,1.5,.8*b+.3*s)
tiles.append(('smoke_glazing',tint([55,76,89],b,[5,7,8])+smear[...,None]*[23,21,19]+g[...,None]*1.1,.002*m+.007*smear,.18+.17*smear+.023*m))
# Mineral-fibre facade, sealed joints, drips, fine mineral aggregate.
joint=sm(.014,.037,np.minimum(edge(x,2),edge(y,2)))
drip=sm(.2,1.8,s)*sm(-.3,1.1,b)
tiles.append(('mineral_cladding',tint([105,109,111],b,[15,15,14])+g[...,None]*5+joint[...,None]*[25,25,24]-drip[...,None]*[23,21,17],.075*joint+.009*m+.003*g,.80+.06*b))
# Coarse ripstop cloth with over-under twill, seams and random fibre wear.
a=2*np.pi;warp=np.sin(a*(x*75+y*2));weft=np.sin(a*(y*82-x*2))
weave=(warp*weft*.4+warp*.32+weft*.28)
rip=(1-sm(.016,.055,np.minimum(edge(x,9),edge(y,9))))*.45
tiles.append(('ripstop_techcloth',tint([154,157,157],b,[13,13,12])+weave[...,None]*16+rip[...,None]*12+g[...,None]*4,.008*weave+.014*rip+.003*m,.79+.05*b+.04*weave))
# Skin microvariation: original neutral tile, no facial image or baked lighting.
pore=sm(.65,2.10,-g);fleck=sm(.9,2.4,m)
tiles.append(('skin_micro',tint([183,168,158],b,[6,5,5])-pore[...,None]*[11,9,8]+fleck[...,None]*[7,5,4],-.005*pore+.0015*m,.61+.035*b+.055*pore))
packed=[[],[]]
for name,c,h,r in tiles:
 c=np.uint8(np.clip(c,0,255));nx=-(np.roll(h,-1,1)-np.roll(h,1,1))*4.5;ny=(np.roll(h,-1,0)-np.roll(h,1,0))*4.5
 l=np.sqrt(1+nx*nx+ny*ny);normal=np.uint8(np.clip(np.stack([nx/l,ny/l,1/l],-1)*127.5+127.5,0,255));rough=np.uint8(np.clip(r,.12,.95)*255)
 for label,img in [('BaseColor',c),('Normal',normal),('Roughness',rough),('Height',np.uint8(np.clip(.4+h*4,0,1)*255))]:Image.fromarray(img).save(out/f'{name}_{label}.png')
 packed[0].append(np.flipud(c).tobytes());packed[1].append(np.flipud(np.stack([normal[:,:,0],normal[:,:,1],rough],-1)).tobytes())
for i,name in enumerate(('pbr19.rgb','pbr19-nr.rgb')):
 p=root/'data'/name;old=p.read_bytes();assert len(old) in (57*N*N*3,63*N*N*3);p.write_bytes(old[:57*N*N*3]+b''.join(packed[i]))
print('63 layers; six original basecolor, normal, roughness, height sets')
