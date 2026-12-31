#!/usr/bin/env python3
"""Offline CMU BVH -> VERAXIS phase-matched position features (30 Hz)."""
from pathlib import Path
import argparse,json,re
import numpy as np
from scipy.spatial.transform import Rotation
ROOT=Path(__file__).resolve().parent.parent
SRC=ROOT/'SanatKaynaklari/Mocap36'
def parse(path):
    h,m=path.read_text().split('MOTION',1)
    tokens=re.findall(r'\{|\}|[^\s{}]+',h);i=1;joints=[];channels=0
    def joint(parent):
        nonlocal i,channels
        tag,name=tokens[i:i+2];i+=2
        if tag=='End':name='End'+str(len(joints))
        assert tokens[i]=='{';i+=1
        idx=len(joints);joints.append(dict(name=name,parent=parent,offset=None,begin=channels,ch=[]))
        while tokens[i]!='}':
            if tokens[i]=='OFFSET':
                joints[idx]['offset']=np.array([float(t) for t in tokens[i+1:i+4]]);i+=4
            elif tokens[i]=='CHANNELS':
                n=int(tokens[i+1]);joints[idx]['begin']=channels;channels+=n;joints[idx]['ch']=tokens[i+2:i+2+n];i+=2+n
            else:joint(idx)
        i+=1
    joint(-1)
    m=m.strip().splitlines();n=int(m[0].split(':')[1]);dt=float(m[1].split(':')[1])
    v=np.array([[float(t) for t in row.split()] for row in m[2:] if row.strip()])
    assert v.shape==(n,channels),(path,v.shape,n,channels)
    p=np.zeros((n,len(joints),3));r=np.zeros((n,len(joints),3,3));identity=np.eye(3)
    for j,a in enumerate(joints):
        offset=np.tile(a['offset'],(n,1));angles=[];seq=''
        for k,c in enumerate(a['ch']):
            if c.endswith('position'):offset[:,'XYZ'.index(c[0])]+=v[:,a['begin']+k]
            else:seq+=c[0];angles.append(v[:,a['begin']+k])
        rot=Rotation.from_euler(seq,np.stack(angles,axis=1),degrees=True).as_matrix() if angles else np.tile(identity,(n,1,1))
        parent=a['parent']
        if parent<0:p[:,j]=offset;r[:,j]=rot
        else:p[:,j]=p[:,parent]+np.einsum('nij,nj->ni',r[:,parent],offset);r[:,j]=r[:,parent]@rot
    names={a['name']:i for i,a in enumerate(joints)};get=lambda s:p[1:,names[s]]
    x=get('RightUpLeg')-get('LeftUpLeg');x[:,1]=0;x/=np.linalg.norm(x,axis=1,keepdims=True)
    y=np.broadcast_to([0,1,0],x.shape);z=np.cross(y,x);axes=np.stack((x,y,z),axis=1)
    leg=np.mean([np.linalg.norm(joints[names[s]]['offset']) for s in ('LeftLeg','LeftFoot','RightLeg','RightFoot')])*2
    scale=.86/leg
    local=lambda a:np.einsum('nij,nj->ni',axes,a)*scale
    root=get('Hips')*scale;speed=np.linalg.norm(np.diff(root[:,[0,2]],axis=0),axis=1)/dt
    out={'root':root,'speed':np.r_[speed,speed[-1]],'dt':dt,'scale':scale}
    for side in ('Right','Left'):
        hip=get(side+'UpLeg');foot=get(side+'Foot');toe=get(side+'ToeBase')
        ankle=local(foot-hip);toevec=local(toe-foot);roll=np.arctan2(toevec[:,1],np.linalg.norm(toevec[:,[0,2]],axis=1))
        wrist=local(get(side+'Hand')-get(side+'Arm'))
        armlen=sum(np.linalg.norm(joints[names[side+s]]['offset']) for s in ('ForeArm','Hand'))*scale;wrist*=.614/armlen
        bend=local(get(side+'ForeArm')-get(side+'Arm'))
        out[side]={'ankle':ankle,'roll':roll,'wrist':wrist,'bend':bend,'floor':np.minimum(foot[:,1],toe[:,1])*scale}
    spine=local(get('Neck1')-get('Hips'));shoulder=local(get('RightArm')-get('LeftArm'));hip=local(get('RightUpLeg')-get('LeftUpLeg'));head=local(get('Head')-get('Neck1'))
    out['torso']=np.stack([np.arctan2(spine[:,2],spine[:,1]),np.arctan2(spine[:,0],spine[:,1]),np.arctan2(shoulder[:,2],shoulder[:,0]),np.arctan2(hip[:,1],hip[:,0]),np.arctan2(head[:,2],head[:,1])],axis=1)
    return out
CLIPS=[('35_01',19,52,'walk',0.,.62),('35_02',30,65,'walk',0.,.62),('35_17',6,29,'run',.5,.39),('35_18',17,40,'run',0.,.39),('136_09',127,165,'crouch',0.,.69),('139_29',106,146,'sneak',0.,.69),('140_06',450,540,'idle',0.,.62),('69_16',60,105,'pivot',0.,.62)]
N=64
def periodic(a,phase):
    a=np.array(a,dtype=float);t=np.linspace(0,1,len(a)).reshape((-1,)+(1,)*(a.ndim-1));a=a-t*(a[-1]-a[0])
    z=np.mod(phase,1)*(len(a)-1);i=np.floor(z).astype(int);u=z-i;u=u.reshape(u.shape+(1,)*(a.ndim-1))
    return a[i]*(1-u)+a[i+1]*u
def bake():
    rows=[];stats=[];phase=np.arange(N)/N
    for key,a,b,kind,offset,duty in CLIPS:
        d=parse(SRC/(key+'-30hz.bvh'));s=slice(a,b+1);pp=(phase+offset)%1
        T=d['torso'][s];torso=periodic(T-np.mean(T,axis=0),pp);rooty=d['root'][s,1];pelvis=periodic(rooty-np.mean(rooty),pp);features=[pelvis[:,None],torso]
        for side in ('Left','Right'):
            x=d[side];wrist=periodic(x['wrist'][s],pp);elbow=periodic(x['bend'][s],pp);elbow/=np.maximum(.0001,np.linalg.norm(elbow,axis=1,keepdims=True))
            if kind=='idle':
                neutral=np.array([-.045 if side=='Left' else .045,-.57,.045]);wrist=neutral+periodic(x['wrist'][s]-x['wrist'][s].mean(0),pp)
            toephase=(phase+(0.5 if side=='Left' else 0))%1
            game_duty=.43 if kind=='run' else .62
            source_t=np.where(toephase<game_duty,toephase/game_duty*duty,duty+(toephase-game_duty)/(1-game_duty)*(1-duty))
            source_pp=source_t+(offset-(.5 if side=='Left' else 0));ankle=periodic(x['ankle'][s],source_pp)
            lateral=np.clip(ankle[:,0]-np.mean(x['ankle'][s,0]),-.075,.075);sw=np.clip((toephase-game_duty)/(1-game_duty),0,1)
            takeoff=periodic(x['ankle'][s],np.array(duty+offset-(.5 if side=='Left' else 0)));landing=periodic(x['ankle'][s],np.array(1+offset-(.5 if side=='Left' else 0)))
            travel=np.clip((ankle[:,2]-takeoff[2])/max(.08,landing[2]-takeoff[2]),0,1);travel=np.where(toephase<game_duty,0,travel);fade=sw*sw*(3-2*sw)
            residual=(travel-fade)*np.sin(np.pi*sw)**2
            lift=np.clip(ankle[:,1]-(takeoff[1]*(1-sw)+landing[1]*sw),0,.3)*np.sin(np.pi*sw)**.75;lift=np.where(toephase<game_duty,0,lift)
            roll=np.clip(periodic(x['roll'][s],source_pp)+.35,-.65,.38)
            if kind in ('idle','pivot'):residual*=0;lift*=0
            features += [wrist,elbow,np.stack((lateral,residual,lift,roll),axis=1)]
        out=np.concatenate(features,axis=1)
        # Periodic low-pass smoothing and anatomical reach limits.
        out=(np.roll(out,2,axis=0)+4*np.roll(out,1,axis=0)+6*out+4*np.roll(out,-1,axis=0)+np.roll(out,-2,axis=0))/16
        for sidei in range(2):
            j=6+sidei*10;w=out[:,j:j+3];w*=np.minimum(1,.612/np.maximum(.001,np.linalg.norm(w,axis=1)))[:,None];e=out[:,j+3:j+6];e/=np.maximum(.001,np.linalg.norm(e,axis=1))[:,None]
        out=out.astype(np.float32)
        assert out.shape==(N,26) and np.isfinite(out).all()
        stats.append(dict(id=key,kind=kind,first=a,last=b,seconds=(b-a)/30,source_speed=float(np.mean(d['speed'][a:b])),source_duty=duty,phase_offset=offset,frame_count=N,feature_count=26));rows.append(out)
    h=['// Generated by tools/mocap36.py from CMU Graphics Lab human recordings.','// 64 cyclic phase samples.','namespace Mocap36 {','constexpr int Clips=8, Frames=64, Features=26;','constexpr float sourceSpeed[Clips]={'+','.join(f'{m["source_speed"]:.6f}f' for m in stats)+'};','constexpr float lengthSeconds[Clips]={'+','.join(f'{m["seconds"]:.6f}f' for m in stats)+'};','constexpr float samples[Clips][Frames][Features]={']
    for arr in rows:h+=['{']+['{'+','.join(f'{float(v):.6f}f' for v in row)+'},' for row in arr]+['},']
    h+=['};','}'];(ROOT/'src/mocap36_data.hpp').write_text('\n'.join(h)+'\n');(SRC/'retarget-metrics.json').write_text(json.dumps(stats,indent=2));print('Baked',len(rows),'clips',N,'phase samples each')
if __name__=='__main__':bake()
