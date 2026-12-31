"""Original periodic PBR source maps. All physically authored, no imported game asset."""
from pathlib import Path
import numpy as np
from PIL import Image
from scipy.ndimage import gaussian_filter
root=Path(__file__).resolve().parents[1]
N=512
rng=np.random.default_rng(310729)
v,u=np.mgrid[:N,:N].astype(np.float32)/N
def periodic_noise(sigma):
    a=gaussian_filter(rng.standard_normal((N,N)).astype('f4'),sigma,mode='wrap')
    return (a-a.mean())/(a.std()+1e-6)
def clamp(x): return np.clip(x,0,1)
def smoothstep(a,b,x):
    t=clamp((x-a)/(b-a)); return t*t*(3-2*t)
def wave(x,k):return np.sin(x*2*np.pi*k)
def rgb(c,f):return np.clip(np.array(c,dtype='f4')[None,None,:]*f[...,None],.008,.99)
def layer(name,c,h,r,rough,metal=False):
    # Encoded tangent space XY, blue=roughness. Height is also exported as source.
    dx=(np.roll(h,-1,1)-np.roll(h,1,1))*r
    dy=(np.roll(h,-1,0)-np.roll(h,1,0))*r
    lam=np.sqrt(1+dx*dx+dy*dy)
    nr=np.stack([.5-.5*dx/lam,.5-.5*dy/lam,clamp(rough)],-1)
    col=np.uint8(clamp(c)*255+.5);n=np.uint8(clamp(nr)*255+.5)
    Image.fromarray(np.flipud(col)).save(out/(name+'-basecolor.png'))
    Image.fromarray(np.flipud(n)).save(out/(name+'-normalrough.png'))
    Image.fromarray(np.uint8(clamp((h-h.min())/(h.max()-h.min()+1e-8))*255)).save(out/(name+'-height.png'))
    A.append(col.tobytes());B.append(n.tobytes());print(name,flush=True)
out=root/'SanatKaynaklari'/'PBR31';out.mkdir(exist_ok=True)
A=[];B=[]
macro=periodic_noise(34);mid=periodic_noise(5);fine=periodic_noise(.8);speck=periodic_noise(1.2)
# 25: patched woven industrial cotton, square warp/weft at 72 threads per UV.
weave=(wave(u,72)*wave(v,72)+.35*wave(u+v,72))*.20
wear=smoothstep(.65,2.4,mid)*.45
layer('25-dokuma',rgb([.54,.57,.58],.87+.075*macro+.04*mid+.026*fine+.10*weave+.13*wear),weave*.14+mid*.011+fine*.006,1.8,.76+.055*mid)
# 26: motorcycle-style leather, small cellular pores and stretch
pores=np.maximum(0,1-np.abs(wave(u+.012*wave(v,3),105)*wave(v+.011*wave(u,4),97)))**6
layer('26-deri',rgb([.55,.48,.40],.91+.11*macro+.052*mid-.12*pores+.025*fine),-.025*pores+.009*mid+.003*fine,2.6,.58+.06*mid-.05*pores)
# 27: technical twill, clean satin with nuanced relief
twill=wave(u+v,96)*.58+wave(u-v,48)*.27
layer('27-saten',rgb([.69,.70,.71],.88+.065*macro+.052*twill+.022*fine),.018*twill+.005*mid,1.7,.35+.04*mid+.035*twill)
# 28: slate ceramic, intentionally subtle homogeneous scuffs
scratches=smoothstep(1.18,2.8,gaussian_filter(rng.normal(size=(N,N)),(.6,8),mode='wrap')*5.5)
layer('28-seramik',rgb([.61,.66,.70],.94+.045*macro+.024*mid+.012*fine+.18*scratches),.004*mid-.014*scratches,2.2,.47+.027*mid+.09*scratches)
# 29: brushed titanium, anisotropic hairline grain
brush=gaussian_filter(rng.normal(size=(N,N)),(12,.58),mode='wrap');brush/=max(brush.std(),1e-6)
layer('29-titanyum',rgb([.72,.76,.80],.94+.042*macro+.022*mid+.035*brush),.008*brush+.005*mid,2.25,.31+.045*brush+.04*macro)
# 30: weathered alloy with paint loss patina islands, finely speckled not giant slabs
rust=smoothstep(.20,1.38,macro+.48*mid+.11*fine)
base=rgb([.49,.53,.52],.86+.10*macro+.045*mid+.018*fine)
col=base*(1-rust[...,None]*.82)+rgb([.55,.25,.13],.84+.09*mid+.024*fine)*rust[...,None]*.82
layer('30-hurda',col,.029*rust+.006*mid+.005*fine,2.3,.46+.33*rust+.04*mid)
# 31: luxurious porcelain, warm white pearlescent diffuse
layer('31-porselen',rgb([.89,.87,.80],.97+.016*macro+.009*mid+.006*fine),.002*mid+.001*fine,1.3,.235+.018*macro)
# 32: thin gold PVD, warm without orange bright pixels
layer('32-altin',rgb([.88,.71,.40],.90+.025*macro+.032*brush+.01*fine),.004*brush+.002*mid,1.3,.27+.042*brush)
# 33: skin micro surface: multiscale soft pigmentation, fine pore pits. Base neutral multiplier.
p=smoothstep(1,2.1,periodic_noise(.6)) 
layer('33-ten',rgb([.77,.70,.64],.95+.024*macro+.016*mid-.042*p+.008*fine),-.013*p+.002*mid,1.5,.56+.04*mid+.065*p)
# 34: fine hair longitudinal strands, roughness anisotropy approximation
strand=gaussian_filter(rng.normal(size=(N,N)),(16,.48),mode='wrap');strand/=strand.std()
layer('34-sac',rgb([.48,.42,.35],.9+.055*macro+.075*strand),.009*strand,2.5,.48+.05*strand)
# 35: asphalt with tiny aggregate, restrained patch/repair breakup
aggregate=periodic_noise(1.6);chip=smoothstep(.72,1.88,aggregate)
layer('35-asfalt',rgb([.40,.42,.43],.90+.10*macro+.045*mid+.11*chip+.028*fine),.022*chip+.007*mid+.008*fine,2.0,.79+.06*mid)
# 36: painted industrial facade and grout, no baked lighting
seam=np.minimum(np.abs((u*4)%1-.5),np.abs((v*3)%1-.5))
line=1-smoothstep(.006,.024,seam)
paint=rgb([.60,.64,.66],.97+.052*macro+.03*mid+.011*fine)
layer('36-cephe',paint*(1-line[...,None]*.26),-.027*line+.009*mid+.003*fine,2.3,.54+.13*line+.035*mid)
for name,data in [('pbr19.rgb',A),('pbr19-nr.rgb',B)]:
 p=root/'data'/name;old=p.read_bytes()
 assert len(old)>=25*N*N*3
 p.write_bytes(old[:25*N*N*3]+b''.join(data))
print('37 layers (12 new), 512x512, original old layers preserved')
