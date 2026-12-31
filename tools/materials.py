"""Prepare tiled height fields, pigment, roughness and tangent-space data for OpenGL.
Run from the project directory. No external texture inputs."""
import numpy as np
from scipy.ndimage import map_coordinates,gaussian_filter
from PIL import ImageFont
import zlib,os,struct
rng=np.random.default_rng(74102)
N=512
y,x=np.mgrid[:N,:N].astype('f')/N
def noise(n,m=0,nx=x,ny=y):
    a=rng.standard_normal((m or n,n)).astype('f')
    return map_coordinates(a,(ny*len(a),nx*n),order=3,mode='grid-wrap')
def clamp(a):return np.clip(a,0,1)
def detail(x=x,y=y):
    return sum(noise(2**i,nx=x,ny=y)*(.68**(i-2)) for i in range(2,10))
def rgb(a,b,c):return np.stack([x*0+j for j in (a,b,c)],-1)
def mix(a,b,t):return a+(b-a)*clamp(t)[...,None]
def mat(diff,h,strength,r):
    dy,dx=[(np.roll(h,1,i)-np.roll(h,-1,i))*strength for i in (0,1)]
    n=rgb(dx,dy,1)
    n=n/np.linalg.norm(n,axis=-1,keepdims=True)
    layer=np.concatenate((diff,clamp(.5+.5*n[:,:,0:2]),clamp(r)[...,None]),axis=-1)
    layers.append((clamp(layer)*255+.5).astype('u1'))
layers=[]
# Metamorphic slate. Domain-warped quartz seams, faults, mineral stains and chipped pores.
u=x+detail()*.018;v=y+detail()*.018
f=detail(u,v)
bands=noise(5,24,nx=u,ny=v+u)
fissures=np.abs(noise(5,nx=u,ny=v))
veins=np.exp(-fissures*36)*clamp(.32+noise(4))
pores=clamp((-noise(132)-1.0)*.7)*clamp(noise(12)+.45)
grain=noise(430);a=detail()
d=.96+f*.079+grain*.065+bands*.033-pores*.5+veins*.36+noise(106)*.049
s=mix(rgb(.445,.459,.464),rgb(.58,.50,.411),clamp(.16+a*.39))
s=mix(s,rgb(.234,.267,.165),clamp(noise(4)+noise(80)*.24-.97))
h=f*.28+noise(76)*.077+bands*.116+grain*.037-pores*.57+veins*.17+a*.14
mat(s*d[...,None],h,.64,.56+f*.055+grain*.044)
# Hammered bronze and oxidized metal.
f=detail()
pat=clamp((f+noise(36)*.27-1.51)*1.58)
scratch=clamp(noise(5,480)-1.65)
d=.94+grain*.054+f*.058+scratch*.16
mat(mix(rgb(.79,.576,.323),rgb(.182,.37,.355),pat)*d[...,None],f*.15+grain*.033+scratch*.12+pat*.21,.72,.32+pat*.55+grain*.047+f*.034)
# Bark.
g=y+.017*detail();r=noise(50,6,nx=u,ny=g)
a=abs(noise(36,4,nx=u,ny=g))
crack=np.exp(-a*5)
d=.79+.14*r-.45*crack+.097*f+.106*grain
mat(rgb(.36,.28,.215)*d[...,None],r*.27-crack*.75+f*.25+grain*.068,.76,.84+.03*f)
# Jade, internal clouds.
f=detail(u,v);b=detail()
a=clamp(.53+f*.21+np.exp(-abs(b)*12)*.84)
mat(mix(rgb(.027,.27,.263),rgb(.52,.952,.738),a),f*.09+b*.075+grain*.006,.26,.24+f*.047)
# Wind ripples, wavelets in two directions.
f=noise(9,25)+noise(21,46)*.48+noise(44,92)*.17+noise(120,140)*.043
mat(rgb(.1,.19,.2),f,.7,.11+f*.017)
# Woven fabric.
f=detail(); weave=np.cos(2*np.pi*x*175)*np.cos(2*np.pi*y*175)
mat(rgb(.68,.102,.071)*(.92+f*.073+grain*.04+weave*.11)[...,None],f*.14+weave*.18+grain*.023,.8,.69+.031*f)
# Fractured rock.
f=detail(u,v);strata=abs(noise(6,20,nx=u,ny=v))
faults=np.tanh(f*4)*.3+np.tanh((f-.65)*6)*.2
d=.86+.14*f+.07*grain+.12*strata+.17*faults
mat(mix(rgb(.38,.39,.404),rgb(.29,.305,.22),clamp(noise(5)-.31))*d[...,None],f*.62+strata*.35+faults+grain*.053,.9,.81+grain*.066)
# Low moss tufts.
f=detail();a=noise(149)+.65*grain
mat(mix(rgb(.136,.172,.072),rgb(.56,.57,.228),clamp(.42+f*.17+a*.168)),.58*f+a*.13,.8,.87+grain*.04)
L=np.stack(layers)
raw=L[:,:,:,:3].copy().tobytes()+L[:,:,:,3:].copy().tobytes()
open('data/terrain.kd','wb').write(zlib.compress(raw,6))
# Rasterized glyph coverage, 32x40 cells. Redistribution notice in data.
fonts=['BarlowCondensed_700Bold','Inter_400Regular','Inter_700Bold']
folders=['barlow-condensed','inter','inter']
chars=''.join(map(chr,range(32,127)))+'İıÇçĞğÖöŞşÜü'
atlas=np.zeros((3,112,40,32),dtype='u1')
metrics=np.zeros((3,112),dtype='f')
for j,(font,folder) in enumerate(zip(fonts,folders)):
    path='data/'+font+'.ttf'
    if not os.path.exists(path):path='/usr/share/fonts/truetype/artifacts/'+folder+'/'+font+'.ttf'
    face=ImageFont.truetype(path,30 if j==0 else 25)
    for i,ch in enumerate(chars):
        mask,(a,b)=face.getmask2(ch,mode='L',anchor='ls')
        w,h=mask.size
        metrics[j,i]=face.getlength(ch)
        b+=30;a+=2
        if h:atlas[j,i,b:b+h,a:a+w]=np.asarray(mask).reshape(h,w)
open('data/type.kd','wb').write(metrics.tobytes()+atlas.tobytes())
