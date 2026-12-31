"""Original procedural surface sculpt + joint-loop quad retopology.
Each low-res UV is sampled on the dense source surface. Bake projects the
high surface normal into the low surface tangent basis, not noise pasted on UVs.
"""
import json, math, struct, pathlib
import numpy as np
from PIL import Image
root=pathlib.Path(__file__).resolve().parent.parent
out=root/'SanatKaynaklari'; out.mkdir(exist_ok=True)
bake_dir=out/'Bakes'; bake_dir.mkdir(exist_ok=True)
B=json.loads((out/'bind20.json').read_text())
P=np.array([b['p'] for b in B]); F=np.array([[b['x'],b['y'],b['z']] for b in B])
def unit(v): return v/np.maximum(np.linalg.norm(v,axis=-1,keepdims=True),1e-18)
def smooth(x): x=np.clip(x,0,1);return x*x*(3-2*x)
def bell(x,c,w):return np.exp(-((x-c)/w)**2)
def mix(a,b,t):return a*(1-t[...,None])+b*t[...,None]
def expand(a):return a[...,None]
def gauss(x,c,w):return np.exp(-((x-c)/w)**2)
def rowweights(v,nodes,ids):
    # Smooth two-neighbor partition of unity (normalized again after pruning).
    x=np.asarray(v); W=np.zeros(x.shape+(len(ids),))
    for i in range(len(nodes)-1):
        mask=(x>=nodes[i])&(x<=nodes[i+1] if i==len(nodes)-2 else x<nodes[i+1])
        t=smooth((x-nodes[i])/(nodes[i+1]-nodes[i]))
        W[...,i]+=mask*(1-t);W[...,i+1]+=mask*t
    W[...,0]+=x<nodes[0];W[...,-1]+=x>nodes[-1]
    return ids,W
def radial(a,x,z,rx,rz):return expand(np.cos(a)*rx)*x+expand(np.sin(a)*rz)*z
def drape(u,v,kind):
    # Sculpted stitched seam, lamellar folds, alternating knit ridges.
    a=2*np.pi*u
    seam=.0019*bell(np.sin(a*2),0,.045)
    if kind=='leg' or kind=='arm':
        fold=(.00035+.0026*bell(v,.5,.13)+.00125*bell(v,.83,.12))*np.sin(2*np.pi*(v*12+.26*np.sin(a*3)+.045*np.sin(a*11+v*8)))*(.47+.53*np.cos(a*.5)**2) 
        return (seam+fold+.00045*np.sin(a*46+v*106))*np.sin(np.pi*np.clip(v,0,1))
    if kind=='torso':
        return .0006*np.sin(a*20+v*22)*np.sin(np.pi*v)+.0021*bell(np.sin(a*4),0,.07)+.0018*np.sin(v*54+np.sin(a*4))*bell(v,.71,.15)+.0004*np.sin(v*160+a*32)
    if kind=='skirt':return .0010*np.sin(u*np.pi*24+v*10)*v+.0012*np.sin(v*180)*bell(v,.93,.07)
    if kind=='boot':return .0013*np.cos(a*30)*bell(v,.42,.19)+.0015*bell(np.sin(v*28),0,.13)*bell(np.sin(a),0,.45)
    if kind=='neck':return .00025*np.sin(a*35+v*50)*np.sin(np.pi*v)
    if kind=='palm':return .0015*bell(v,.78,.039)*np.sin(a*5)+.0005*np.sin(v*100+a*9)+.0011*bell(v,.73,.014)
    return .00032*np.sin(v*100)*bell(v,.52,.27)+.00034*bell(v,.55,.045)
class Surface:
    def __init__(self,name,kind,f,w,closed=True,sign=1,split=None,ratio=1):
        self.name,self.kind,self.f,self.w,self.closed,self.sign,self.split,self.ratio=name,kind,f,w,closed,sign,split,ratio
    def point(self,u,v,hi=False):return self.f(u,v,hi)
    def basis(self,u,v,hi=False):
        e=.00025
        du=self.point(u+e,v,hi)-self.point(u-e,v,hi)
        a=np.maximum(v-e,0);b=np.minimum(v+e,1)
        dv=self.point(u,b,hi)-self.point(u,a,hi)
        n=unit(np.cross(du,dv))*self.sign
        t=unit(du-expand(np.sum(du*n,axis=-1))*n)
        bt=unit(dv-expand(np.sum(dv*n,axis=-1))*n-expand(np.sum(dv*t,axis=-1))*t)
        return t,bt,n
    def mesh(self,level):
        if self.kind in ('arm','leg'):
            c,r=[(44,47),(23,23),(10,14),(192,208)][level]
        elif self.kind=='torso':c,r=[(64,56),(28,22),(16,10),(224,224)][level]
        elif self.kind=='skirt':c,r=[(36,28),(16,12),(10,8),(160,184)][level]
        elif self.kind=='boot':c,r=[(24,22),(16,16),(10,10),(144,144)][level]
        elif self.kind=='neck':c,r=[(24,16),(14,10),(10,7),(112,112)][level]
        elif self.kind=='palm':c,r=[(20,16),(12,10),(8,8),(96,96)][level]
        else:c,r=[(14,14),(8,8),(5,5),(64,80)][level]
        # Explicit edge loops straddle flex joints rather than a uniform decimator.
        vs=np.linspace(0,1,r+1)
        if level!=3 and self.kind in ('leg','arm'):
            fixed=np.array([0,.10,.28,.39,.44,.48,.5,.52,.56,.61,self.split,.76,.89,1])
            fixed=np.unique(np.clip(fixed,0,1))
            vs=np.unique(np.r_[fixed,np.linspace(0,1,max(3,r-len(fixed)+3))]) if level<2 else fixed
        if self.split is not None:vs=np.unique(np.r_[vs,self.split])
        u,v=np.meshgrid(np.linspace(0,1,c+1),vs)
        p=self.point(u,v,level==3);n=self.basis(u,v,level==3)[2]
        ids,ww=self.w(v)
        k=min(4,len(ids));order=np.argsort(ww,axis=-1)[...,-k:][...,::-1]
        weight=np.take_along_axis(ww,order,axis=-1);bi=np.asarray(ids)[order]
        if k<4:
            pad=[(0,0)]*(len(order.shape)-1)+[(0,4-k)]
            weight=np.pad(weight,pad);bi=np.pad(bi,pad)
        weight/=np.maximum(np.sum(weight,axis=-1,keepdims=True),1e-18)
        faces=[]
        for j in range(len(vs)-1):
            for i in range(c):
                a=j*(c+1)+i;b=a+1;d=a+c+1;e=d+1
                faces.append([a,b,e,d] if self.sign>0 else [a,d,e,b])
        return dict(p=p.reshape(-1,3).astype('f4'),n=n.reshape(-1,3).astype('f4'),uv=np.stack([u,v],-1).reshape(-1,2).astype('f4'),bi=bi.reshape(-1,4).astype('u1'),w=weight.reshape(-1,4).astype('f4'),q=np.array(faces,dtype='u4'),cols=c,rows=len(vs)-1)
S=[]
def limb(name,kind,a,tw,split):
    p0,p1,p2=P[a:a+3]
    d0=unit(p1-p0);d1=unit(p2-p1)
    xa=unit(np.array([1.,0,0])-d0*d0[0]);xb=unit(np.array([1.,0,0])-d1*d1[0])
    za=unit(np.cross(xa,d0));zb=unit(np.cross(xb,d1))
    def f(u,v,hi=False):
        t=np.clip(v,0,1);ang=u*2*np.pi;w=smooth((t-.36)/.28)
        center=mix(p0+expand(2*t)*(p1-p0),p1+expand(2*t-1)*(p2-p1),w)
        if kind=='arm':center+=expand(.36*(1-smooth(t/.16)))*(P[3]-p0)
        x=unit(mix(xa,xb,w));z=unit(mix(za,zb,w))
        if kind=='leg':
            th=bell(t,.16,.23);ca=bell(t,.68,.17)
            rx=.043+.047*th+.022*ca;rz=.047+.058*th+.035*ca
            cuff=smooth((t-.63)/.13);rx=rx*(1-cuff)+(.048+.027*ca)*cuff;rz=rz*(1-cuff)+(.053+.029*ca)*cuff
        else:
            rx=.027+.038*bell(t,.15,.27)+.019*bell(t,.63,.20)
            rz=.029+.040*bell(t,.15,.27)+.023*bell(t,.64,.19)
        fold=(.0013*np.sin(ang*3+t*12)+.0037*np.cos(ang*2-t*30)*bell(t,.49,.11))*np.sin(np.pi*t)
        if kind=='leg':
            rx+=.004*bell(t,.47,.057)-.005*bell(t,.58,.054)
            rz+=.009*bell(t,.481,.052)+.005*bell(t,.69,.12)
            fold+=.004*np.cos(ang)*bell(t,.18,.16)+.0032*np.sin(36*t+ang)*bell(t,.525,.07)
        else:
            rx+=.009*bell(t,.096,.091)-.0045*bell(t,.43,.084)
            rz+=.010*bell(t,.25,.087)+.005*bell(t,.625,.061)
            fold+=.0038*bell(t,.083,.11)*np.sin(3*ang)
        if hi:fold+=drape(u,t,kind)+.0017*np.cos(82*t+.96*np.sin(ang*3))*bell(t,.52,.095)
        return center+radial(ang,x,z,rx+fold,rz+fold)
    def weights(t):
        # 5 deformation regions across upper/lower segment, include corrective joint.
        ids=[a,tw,tw+2,a+1,tw+1,a+2]
        nodes=np.array([0,.25,.50,.60,.77,1])
        W=np.exp(-((t[...,None]-nodes)/np.array([.19,.20,.17,.17,.19,.15]))**2)
        W[np.abs(t[...,None]-nodes)>.40]=0
        return ids,W
    S.append(Surface(name,kind,f,weights,sign=-1,split=split))
limb('Trouser.L','leg',16,67,.64);limb('Trouser.R','leg',20,70,.64)
limb('Sleeve.L','arm',8,61,.62);limb('Sleeve.R','arm',12,64,.62)
def torso(u,v,hi):
    a=u*2*np.pi;t=np.clip(v,0,1);y=1.565-.733*t
    width=.164+.057*bell(t,.175,.156)-.023*bell(t,.68,.19)+.031*bell(t,.94,.16)
    depth=.098+.048*bell(t,.28,.25)-.008*bell(t,.72,.22)+.025*bell(t,.94,.22)
    neckBlend=smooth(t/.139);width=.071*(1-neckBlend)+width*neckBlend;depth=.058*(1-neckBlend)+depth*neckBlend
    shoulder=.029*np.sin(a)**2*bell(t,.04,.15)
    fold=.002*np.cos(a*5+t*8)*np.sin(np.pi*t)+.0015*np.sin(a*4-t*14)
    # Broad pectoral curve and subtle upper trapezius, narrow natural waist.
    front=np.maximum(0,np.sin(a)); chest=.012*bell(t,.27,.14)*bell(np.abs(np.cos(a)),.46,.24)*front
    back=.009*bell(t,.28,.18)*np.maximum(0,-np.sin(a))
    # Rib cage, shoulder blade pair and lumbar contour; asymmetrical front/back silhouette.
    back+=.008*bell(t,.33,.19)*bell(np.abs(np.cos(a)),.50,.26)*np.maximum(0,-np.sin(a))
    chest+=.007*bell(t,.50,.21)*front-.008*bell(t,.73,.18)*front
    fold+=.003*bell(t,.66,.084)*np.sin(43*t+3*a)
    fold+=.0025*bell(t,.90,.08)*np.sin(a*7+t*54)
    if hi:fold+=drape(u,t,'torso')*.85
    return np.stack([(width+fold)*np.cos(a),y-shoulder,-(depth+fold+chest+back)*np.sin(a)-.015*(1-t)],-1)
def torsoW(v):return rowweights(v,[0,.23,.57,.87,1],[3,3,2,1,1])
S.append(Surface('Anatomical fitted jacket','torso',torso,torsoW,sign=-1))
for side,base in [(-1,77),(1,80)]:
    def skirt(u,v,hi,s=side):
        t=np.clip(v,0,1);a=s*(.15+u*2.92+.08*t);fold=.008*np.cos(a*11+t*3)*t+.007*np.sin(a*5-t*7)*t
        fold+=.009*t*t*np.cos(4*a+1.1*s)
        if hi:fold+=drape(u,t,'skirt')
        return np.stack([( .190+.092*t+fold)*np.sin(a),.934-t*(.423+.027*np.sin(u*2*np.pi)+.042*s),-(.183+.082*t+fold)*np.cos(a)],-1)
    def skw(v,b=base):return rowweights(v,[0,.16,.45,.76,1],[1,b,b+1,b+2,b+2])
    S.append(Surface('Coat '+('L' if side<0 else 'R'),'skirt',skirt,skw,closed=False,sign=side,split=.89))
for side,foot,flex in [('L',73,75),('R',74,76)]:
    def boot(u,v,hi,b=foot):
        t=np.clip(v,0,1);a=2*np.pi*u;c=P[b];x,y,z=F[b]
        width=np.interp(t,[0,.035,.13,.36,.64,.82,.96,1],[.001,.04,.069,.074,.076,.07,.034,.001])
        height=np.interp(t,[0,.04,.17,.42,.68,.84,.96,1],[.001,.025,.061,.064,.046,.038,.021,.001])
        fold=drape(u,t,'boot') if hi else 0
        q=expand((t-.46)*.271)*z+c+expand(np.cos(a)*(width+fold))*x
        # Flat sole, curved padded boot upper, heel counter.
        yoff=np.where(np.sin(a)>0,np.sin(a)*(height+fold),np.sin(a)*.031*np.minimum(1,width/.045))
        return q+expand(yoff-.010)*y
    def bw(v,b=foot,f=flex):return rowweights(v,[0,.67,.90,1],[b,b,f,f])
    S.append(Surface('Boot.'+side,'boot',boot,bw,sign=1))
for side,palm,wr,first,tip in [('L',11,10,33,83),('R',15,14,47,88)]:
    def hand(u,v,hi,h=palm,w=wr):
        t=np.clip(v,0,1);a=u*2*np.pi;x,y,z=F[h]
        c=P[w]+expand(t*.105)*y
        width=np.interp(t,[0,.08,.30,.65,.88,1],[.019,.024,.032,.039,.033,.025])
        depth=np.interp(t,[0,.21,.61,.84,1],[.019,.019,.022,.014,.008])
        fold=drape(u,t,'palm') if hi else 0
        return c+radial(a,x,z,width+fold,depth+fold)
    def hw(v,h=palm,w=wr):return rowweights(v,[0,.38,.75,1],[w,h,h,h])
    S.append(Surface('Palm.'+side,'palm',hand,hw,sign=-1))
    for d in range(5):
        ids=list(range(first+(3*d if d<4 else 12),first+(3*d+3 if d<4 else 14)))+[tip+d]
        def finger(u,v,hi,ids=ids,d=d):
            t=np.clip(v,0,1);a=u*2*np.pi
            nodes=np.linspace(0,1,len(ids));idx=np.minimum(np.searchsorted(nodes,t,side='right')-1,len(ids)-2)
            idx=np.maximum(idx,0);f=(t-nodes[idx])/(nodes[idx+1]-nodes[idx])
            pp=P[ids];frames=F[ids]
            c=mix(pp[idx],pp[idx+1],f)
            x=unit(mix(frames[idx,0],frames[idx+1,0],smooth(f)));z=unit(mix(frames[idx,2],frames[idx+1,2],smooth(f)))
            radius=(.0118 if d in (1,2) else .0104 if d<4 else .0145)*(1-.37*t)*(1-.92*smooth((t-.84)/.16))
            if hi:radius+=drape(u,t,'digit')
            return c+radial(a,x,z,radius,radius*.85)
        def fw(v,ids=ids):return rowweights(v,np.linspace(0,1,len(ids)),ids)
        S.append(Surface('Digit%d.%s'%(d+1,side),'digit',finger,fw,sign=-1))
def neck(u,v,hi):
    t=np.clip(v,0,1);a=u*2*np.pi
    a0=P[3]+F[3,1]*.063;a1=P[5]-F[5,1]*.036
    center=mix(a0,a1,t);x=unit(mix(F[3,0],F[5,0],t));z=unit(mix(F[3,2],F[5,2],t))
    rx=.087*(1-t)+.056*t;rz=.077*(1-t)+.054*t
    fold=drape(u,t,'neck') if hi else 0
    return center+radial(a,x,z,rx+fold,rz+fold)
def nw(v):return rowweights(v,[0,.38,.75,1],[3,4,4,5])
S.append(Surface('Neck','neck',neck,nw,sign=1))
# One normal atlas layer per mesh island; keep UV orientation aligned to GL.
# Source detailed surface normals are projected into the low surface UV basis.
def bake(s,sz=512):
    a=(np.arange(sz)+.5)/sz;u,v=np.meshgrid(a,a)
    t,bt,n=s.basis(u,v)
    hn=s.basis(u,v,True)[2]
    rgb=np.stack([np.sum(hn*t,-1),np.sum(hn*bt,-1),np.sum(hn*n,-1)],-1)
    # GL encoded tangent-space normal, green follows +V. 
    return np.uint8(np.clip(rgb*.5+.5,0,1)*255+.5)
meta={'rig_bones':len(B),'parts':[],'lod_triangles':[0,0,0],'high_triangles':0,'bake_resolution':512}
arrays={}; raw=[]
with open(root/'data/mesh20.bin','wb') as file:
    file.write(struct.pack('<4sII',b'VX20',len(B),len(S)))
    file.write(np.concatenate([P[:,None,:],F],axis=1).astype('<f4').tobytes())
    for i,s in enumerate(S):
        entry={'index':i,'name':s.name,'kind':s.kind,'closed':s.closed,'split':s.split,'levels':[]}
        for l in range(4):
            m=s.mesh(l);q=m['q']; tri=q[:,[0,1,2,0,2,3]].reshape(-1).astype('<u4')
            entry['levels'].append({'verts':len(m['p']),'quads':len(q),'triangles':len(tri)//3,'cols':m['cols'],'rows':m['rows']})
            for k in ('p','n','uv','bi','w','q'):arrays[f'{i}_{l}_{k}']=m[k]
            if l==3:meta['high_triangles']+=len(tri)//3;continue
            meta['lod_triangles'][l]+=len(tri)//3
            dtype=np.dtype([('p','<f4',(3,)),('n','<f4',(3,)),('uv','<f4',(2,)),('bi','u1',(4,)),('w','<f4',(4,))])
            rec=np.empty(len(m['p']),dtype)
            for k in rec.dtype.names:rec[k]=m[k]
            file.write(struct.pack('<II',len(rec),len(tri)));file.write(rec.tobytes());file.write(tri.tobytes())
        rawimg=bake(s);raw.append(rawimg.tobytes())
        Image.fromarray(np.flipud(rawimg)).save(bake_dir/f'{i:02d}.png')
        meta['parts'].append(entry)
        print(i,s.name,entry['levels'][0]['quads'],entry['levels'][3]['quads'],flush=True)
(root/'data/bake20.rgb').write_bytes(b''.join(raw))
(out/'mesh20-metrics.json').write_text(json.dumps(meta,indent=2))
np.savez_compressed(out/'mesh20-source.npz',**arrays)
print(json.dumps({k:v for k,v in meta.items() if k!='parts'},indent=2))
