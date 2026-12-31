"""Original procedural PBR surface library. Geometry-derived height, linear roughness,
sRGB base colour. Periodic sampling makes all four materials tileable."""
from pathlib import Path
import numpy as np
from scipy.ndimage import gaussian_filter
from PIL import Image
root=Path(__file__).resolve().parents[1]
out=root/'SanatKaynaklari/PBR61';out.mkdir(exist_ok=True)
N=512
y,x=np.mgrid[0:N,0:N]/N
rng=np.random.default_rng(6601)
def noise(scale):
 a=gaussian_filter(rng.normal(size=(N,N)),scale,mode='wrap')
 return a/(a.std()+1e-9)
def smooth(a,b,v):
 t=np.clip((v-a)/(b-a),0,1);return t*t*(3-2*t)
def edge(v,n):
 k=(v*n)%1;return np.minimum(k,1-k)
def rgb(base,mask,tint):
 return np.array(base)[None,None,:]+mask[...,None]*np.array(tint)
grain=noise(.7);macro=noise(13);micro=noise(2.4);streak=gaussian_filter(rng.normal(size=(N,N)),(30,.8),mode='wrap');streak/=streak.std()
tiles=[]
# Industrial midnight enamel with independent inset panel seams, exposed edges and bolts
seam=np.minimum(edge(x,2),edge(y,3));panel=smooth(.012,.035,seam);wear=(1-smooth(.025,.071,seam))*smooth(.1,1.5,micro+.35*macro)
bolt=np.exp(-((edge(x+.045,2)/.025)**2+(edge(y+.03,3)/.035)**2)*2)
al=rgb([71,98,108],macro,[8,9,11])+rgb([0,0,0],grain,[2.7,2.9,3.0])+wear[...,None]*[78,56,31]-((1-panel)*28)[...,None]+bolt[...,None]*[58,60,55]
tiles.append(('anodized',al,.08*panel+.024*bolt+.003*grain,.47+.11*macro-.19*wear))
# Carbonised composite / scored diamond deck, cut channels, high friction face
groove=smooth(.015,.06,np.minimum(edge(x+y,8),edge(x-y,8)))
al=rgb([55,63,70],macro,[9,9,10])+rgb([0,0,0],grain,[4,4,4])+groove[...,None]*[15,16,18]
tiles.append(('composite',al,.10*groove+.004*grain,.81+.04*micro-.07*groove))
# Worn brass / copper circuit traces beneath dark insulating substrate
h=(edge(x,8)<.035)&(edge(y,4)>.10);v=(edge(y,4)<.035)&(edge(x,8)>.10)
via=np.exp(-((edge(x,8)/.07)**2+(edge(y,4)/.07)**2)*2)
track=np.maximum(gaussian_filter((h|v).astype(float),.6,mode='wrap'),via)
al=rgb([36,59,62],macro,[7,8,8])+track[...,None]*(np.array([139,88,38])+streak[...,None]*8)+grain[...,None]*2.2
tiles.append(('circuit',al,.035*track+.002*grain,.71-.31*track+.025*micro))
# dark basalt / asphalt slabs with joints, grit and fine sealed microcracks
z=(y*4)%1;off=(np.floor(y*4)%2)*.5
joint=np.minimum(np.minimum(z,1-z),edge(x+off/4,4));slab=smooth(.016,.034,joint)
tiny=np.clip(1.2*grain+.3*micro,-2,2)
al=rgb([69,76,83],macro,[8,8,9])+rgb([0,0,0],tiny,[4,4,5])+slab[...,None]*[17,17,15]
tiles.append(('basalt',al,.078*slab+.008*micro+.003*grain,.77+.065*macro-.08*slab))
packed=[[],[]]
for name,al,height,rough in tiles:
 al=np.uint8(np.clip(al,0,255))
 nx=-(np.roll(height,-1,1)-np.roll(height,1,1))*5
 ny=(np.roll(height,-1,0)-np.roll(height,1,0))*5
 norm=np.sqrt(1+nx*nx+ny*ny)
 normal=np.uint8(np.clip(np.stack([nx/norm,ny/norm,1/norm],-1)*127.5+127.5,0,255))
 rough=np.uint8(np.clip(rough,.13,.96)*255)
 nr=np.stack([normal[:,:,0],normal[:,:,1],rough],-1)
 for label,a in [('BaseColor',al),('Normal',normal),('Roughness',rough),('Height',np.uint8(np.clip(height*4+.15,0,1)*255))]:
  Image.fromarray(a).save(out/f'{name}_{label}.png')
 packed[0].append(np.flipud(al).tobytes());packed[1].append(np.flipud(nr).tobytes())
for i,name in enumerate(('pbr19.rgb','pbr19-nr.rgb')):
 p=root/'data'/name;old=p.read_bytes();assert len(old) in (53*N*N*3,57*N*N*3)
 p.write_bytes(old[:53*N*N*3]+b''.join(packed[i]))
print('57 PBR layers, four new source material sets')
